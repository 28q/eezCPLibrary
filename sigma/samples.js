(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine'):null),O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize'):null),M=root.SigmaModular||(typeof require!=='undefined'?require('./modular'):null),q=E.q;
const trim=p=>{while(p.length>1&&p.at(-1).zero())p.pop();return p},add=(a,b)=>trim(Array.from({length:Math.max(a.length,b.length)},(_,i)=>(a[i]||q(0)).add(b[i]||q(0)))),mul=(a,b)=>{let c=Array.from({length:a.length+b.length-1},()=>q(0));a.forEach((x,i)=>b.forEach((y,j)=>c[i+j]=c[i+j].add(x.mul(y))));return trim(c)};
function value(text){if(text.length>600)throw Error('値は600文字以内で入力してください');if(/^[+-]?\d+\/[+-]?\d+$/.test(text)){const [a,b]=text.split('/');return new E.Q(BigInt(a),BigInt(b));}if(!/^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$/.test(text))throw Error('値は整数・小数・分数で入力してください: '+text.slice(0,40));let sign=text.startsWith('-')?-1n:1n,s=text.replace(/^[+-]/,''),parts=s.split('.');return new E.Q(sign*BigInt((parts[0]||'0')+(parts[1]||'')),10n**BigInt((parts[1]||'').length));}
function inputError(line,message,relatedLine){
 const err=Error(line+'行目: '+message);err.line=line;
 if(relatedLine!==undefined)err.relatedLine=relatedLine;
 return err;
}
const maxPoints=768;
// Do not materialize a pasted row or file just to reject its 769th point.
function* sampleLines(text){
 for(let i=0;;){
  const end=text.indexOf('\n',i);
  if(end<0){yield text.slice(i);return;}
  yield text.slice(i,end>i&&text[end-1]==='\r'?end-1:end);
  i=end+1;
 }
}
function visitValueRow(row,emit){
 // A comma takes precedence over tabs. Empty positional columns (including
 // both ends) survive; ordinary whitespace just separates nonempty tokens.
 if(!/[\s,]/.test(row)){emit(row);return;}
 const comma=row.includes(','),sep=comma?',':'\t',re=comma?/[^\s,]+|,/g:/\S+|\t/g;
 let match,filled=false;
 while((match=re.exec(row))){
  if(match[0]===sep){if(!filled)emit('');filled=false;}
  else{emit(match[0]);filled=true;}
 }
 if(!filled)emit('');
}
function splitValueRow(row){const out=[];visitValueRow(row,x=>out.push(x));return out;}
function parse(text,format='pairs',start=0){
 if(typeof text!=='string'||text.length>500000)throw Error('データが大きすぎます');
 if(format!=='pairs'&&format!=='values')throw Error('未知のデータ形式です');
 if(format==='values'&&(!Number.isInteger(start)||start<0||start>1000000))throw Error('開始添字は0〜1000000の整数です');
 const points=[],seen=new Map();
 function append(n,token,line){
  if(points.length>=maxPoints)throw inputError(line,'データは'+maxPoints+'件までです');
  if(!Number.isSafeInteger(n)||n>1000000)throw inputError(line,'添字は0〜1000000です');
  if(seen.has(n))throw inputError(line,'添字 '+n+' が重複しています',seen.get(n));
  let v;
  try{v=value(token);}catch(err){throw inputError(line,err.message);}
  seen.set(n,line);points.push({n,value:v});
 }
 let line=0;
 for(const row of sampleLines(text)){
  ++line;const body=row.trim();
  if(!body&&(format!=='values'||!row.includes('\t')))continue;
  if(format==='values'){
   // Tabs and commas are positional delimiters; trim only individual cells.
   visitValueRow(row,token=>{
    if(!token)throw inputError(line,'値の列に空欄があります。添字を飛ばすには「n と値の2列」を使ってください。');
    append(start+points.length,token,line);
   });
   continue;
  }
  if(!points.length&&/^n(?:[\s]*,[\s]*|\s+)(?:a\(n\)|value|output)$/i.test(body))continue;
  // Do not collapse missing columns when a pasted row contains commas.
  const cells=body.includes(',')?body.split(',',3).map(s=>s.trim()):body.split(/\s+/,3);
  if(cells.length!==2||cells.some(s=>!s))throw inputError(line,'n と値の2列を入力してください。空のCSV列は補いません。');
  if(!/^\d+$/.test(cells[0]))throw inputError(line,'n は非負整数です');
  append(Number(cells[0]),cells[1],line);
 }
 if(points.length<4)throw Error('4〜768件のデータを入力してください（末尾の2〜8件を検算に使います）');
 return points.sort((a,b)=>a.n-b.n);
}
function polynomial(points,train,degree){let coeff=[q(0)],basis=[q(1)];for(let i=0;i<Math.min(train,degree+1);i++){let {n,value}=points[i],den=E.polyEval(basis,n);let scale=value.sub(E.polyEval(coeff,n)).div(den);coeff=add(coeff,basis.map(x=>x.mul(scale)));if(points.slice(0,train).every(p=>E.polyEval(coeff,p.n).eq(p.value)))return points.slice(train).every(p=>E.polyEval(coeff,p.n).eq(p.value))?coeff:null;basis=mul(basis,[q(-n),q(1)]);}return null;}
// Select the period and each branch from training values only. Ordinary
// polynomials take precedence. Every residue needs at least two extra
// training samples beyond the fitted coefficients, not just interpolation.
const polyEqual=(a,b)=>a.length===b.length&&a.every((c,i)=>c.eq(b[i]));
function proposeQuasi(training,degreeCap,maxUnknowns,holdoutCount) {
 let best=null;
 for(let period=2;period<=Math.min(8,holdoutCount);++period){
  const groups=Array.from({length:period},()=>[]);
  for(const point of training)groups[point.n%period].push(point);
  const branches=[];
  for(const group of groups){
   if(group.length<3)break;
   const coeff=polynomial(group,group.length,Math.min(6,degreeCap,group.length-3));
   if(!coeff)break;
   branches.push(coeff);
  }
  if(branches.length!==period||branches.reduce((t,p)=>t+p.length,0)>maxUnknowns)continue;
  const plan={kind:'quasipolynomial',period,branches,start:0,proven:false,
   method:'剰余ごとの多項式を推測 → Horner 法（周期 '+period+'）'};
  if(!best){best=plan;continue;}
  // The two formulas agree on all nonnegative integers iff their branch
  // polynomials agree on each common residue class (infinitely many points).
  // A product of periods is a common period and is at most 56 here.
  for(let r=0;r<best.period*period;++r)
   if(!polyEqual(best.branches[r%best.period],plan.branches[r%period]))
    return {...best,alternatives:[best,plan]};
 }
 return best;
}
function quasiValue(plan,n){return E.polyEval(plan.branches[n%plan.period],n);}
function validateQuasi(plan,test) {
 const residues=new Set();
 for(const pt of test){
  residues.add(pt.n%plan.period);
  if(!quasiValue(plan,pt.n).eq(pt.value))return false;
 }
 return residues.size===plan.period;
}
function periodicValue(plan,n){
 return n<plan.begin?plan.seeds[n-plan.start]:plan.tail[(n-plan.begin)%plan.period];
}
function proposeEventual(training,holdoutCount,maxUnknowns){
 const start=training[0].n,limit=Math.min(32,Math.floor(training.length/4));
 let dense=1;while(dense<training.length&&training[dense].n===start+dense)dense++;
 const candidates=[];
 for(let period=1;period<=Math.min(8,holdoutCount);period++){
  const value=Array(period),support=Array(period).fill(0);let k=training.length-1;
  for(;k>=0;k--){
   const {n,value:x}=training[k],r=n%period;
   if(support[r]&&!value[r].eq(x))break;
   value[r]=x;support[r]++;
  }
  if(k<0||support.some(c=>c<3))continue; // pure periodicity is handled earlier
  const begin=training[k].n+1,len=begin-start;
  // A dense transient AND at least the first cycle remove undefined early
  // indices and anchor the fitted onset. Later training rows may be sparse.
  if(len>limit||len+period>dense||len+period>maxUnknowns)continue;
  const tail=Array.from({length:period},(_,j)=>value[(begin+j)%period]);
  candidates.push({kind:'eventual-periodic',start,begin,period,tail,
   seeds:training.slice(0,len).map(pt=>pt.value),proven:false,
   method:'前置列＋周期を推測 → 添字の剰余で直接参照'});
 }
 candidates.sort((a,b)=>(a.seeds.length+a.period)-(b.seeds.length+b.period)||a.period-b.period);
 const best=candidates[0];
 if(!best)return {plan:null,ambiguous:false};
 for(const a of candidates.slice(1)){
  // Compare up to the end of both transients, plus a full common cycle.
  const end=Math.max(best.begin,a.begin)+best.period*a.period;
  for(let n=start;n<end;n++)if(!periodicValue(best,n).eq(periodicValue(a,n)))
   return {plan:null,ambiguous:true,alternatives:[best,a]};
 }
 return {plan:best,ambiguous:false};
}
function validateEventual(plan,test){
 const covered=new Set();
 for(const pt of test){
  if(pt.n<plan.begin||!periodicValue(plan,pt.n).eq(pt.value))return false;
  covered.add((pt.n-plan.begin)%plan.period);
 }
 return covered.size===plan.period;
}
// Input columns for P(n)=y Q(n), cleared over Z rather than dividing by y.
function ratioRows(points,cap){
 return points.map(({n,value:y})=>{
  const powers=[1n];for(let j=1;j<=cap;j++)powers.push(powers.at(-1)*BigInt(n));
  return [powers.map(x=>x*y.b),powers.map(x=>-x*y.a)];
 });
}
function fullRankModulo(rows,columns){
 const prime=1000003n,p=Number(prime),a=rows.map(r=>r.map(x=>Number((x%prime+prime)%prime)));
 // Multiply by nonzero pivots rather than computing inverses. Full rank in
 // this field certifies full rank over Q; lower rank proves nothing over Q.
 for(let j=0;j<columns;j++){
  const k=a.findIndex((r,i)=>i>=j&&r[j]!==0);if(k<0)return false;
  [a[j],a[k]]=[a[k],a[j]];
  for(let i=j+1;i<a.length;i++)if(a[i][j]){
   const x=a[i][j],d=a[j][j];
   for(let z=j+1;z<columns;z++)a[i][z]=(a[i][z]*d-a[j][z]*x)%p;
  }
 }
 return true;
}
function polyDivide(a,b){
 const r=a.slice(),quotient=Array.from({length:Math.max(1,a.length-b.length+1)},()=>q(0));
 for(let i=r.length-b.length;i>=0;i--){
  const x=r[i+b.length-1].div(b.at(-1));quotient[i]=x;
  for(let j=0;j<b.length;j++)r[i+j]=r[i+j].sub(x.mul(b[j]));
 }
 return [trim(quotient),trim(r)];
}
const zeroPoly=p=>p.length===1&&p[0].zero();
function primitiveRatio(a,b){
 let g=a,h=b;
 while(!zeroPoly(h)){const r=polyDivide(g,h)[1];g=h;h=r;}
 a=polyDivide(a,g)[0];b=polyDivide(b,g)[0];
 const gcd=(x,y)=>{if(x<0n)x=-x;if(y<0n)y=-y;while(y)[x,y]=[y,x%y];return x;};
 const terms=[...a,...b],lcm=terms.reduce((d,x)=>d/gcd(d,x.b)*x.b,1n);
 const ints=terms.map(x=>x.a*(lcm/x.b)),unit=ints.reduce(gcd,0n)*(ints.at(-1)<0n?-1n:1n);
 return {A:ints.slice(0,a.length).map(x=>q(x/unit)),B:ints.slice(a.length).map(x=>q(x/unit))};
}
function ratioValue(plan,n){
 const d=E.polyEval(plan.B,n);return d.zero()?null:E.polyEval(plan.A,n).div(d);
}
function ratioFit(plan,points){return points.every(pt=>ratioValue(plan,pt.n)?.eq(pt.value)===true);}
// A directly certified cross-family alias, not a general search. If a
// nonconstant P predicts only ±v at every supplied coordinate, v²/P
// gives exactly the same predictions and is a supported rational shape.
// Only coordinates, never values, are read from the reserved rows.
function polynomialReciprocalAlias(p,points,degreeCap,maxUnknowns){
 const d=p.length-1;
 if(d<1||d>Math.min(6,degreeCap)||d+2>maxUnknowns||points.length>2*d)return null;
 const v=E.polyEval(p,points[0].n);
 if(v.zero())return null;
 const opposite=v.neg();
 if(!points.every(({n})=>{const x=E.polyEval(p,n);return x.eq(v)||x.eq(opposite);}))return null;
 const scale=v.mul(v),seen=new Set(points.map(({n})=>n)),length=points.length+3*d+1;
 // P(P-v)(P+v) is nonzero of degree 3d. In this window at least
 // one coordinate is novel, nonzero and gives different predictions.
 const start=Math.min(points[0].n,1000001-length);
 for(let n=start;n<start+length;n++){
  if(seen.has(n))continue;
  const value=E.polyEval(p,n);
  if(value.zero()||value.eq(v)||value.eq(opposite))continue;
  return {kind:'polynomial-rational',n,alternatives:[value,scale.div(value)],models:[
   {kind:'polynomial',p,formula:'a(n) = P(n)、P(n) = '+E.polyText(p)},
   {kind:'rational-values',A:[scale],B:p,formula:'a(n) = '+scale+' / P(n)'},
  ]};
 }
 return null;
}
function proposeRatio(training,degreeCap,maxUnknowns,maxAttempts,shortAsymmetric=false){
 const cap=Math.min(6,degreeCap),maxCols=Math.min(2*cap+2,maxUnknowns,training.length-1);
 if(cap<1||maxCols<3)return {plan:null,attempts:0};
 const eligible=(a,b)=>Math.abs(a-b)>=2&&training.length<2*(Math.max(a,b)+1)+2;
 let attempts=0,deadline=Date.now()+3000;
 const basis=ratioRows(training.slice(0,maxCols+1),cap);
 for(let cols=3;cols<=maxCols;cols++)for(let d=shortAsymmetric?0:1;d<=cap;d++){
  const aSize=cols-d-1;if(aSize<1||aSize>cap+1||shortAsymmetric&&!eligible(aSize-1,d))continue;
  if(attempts>=maxAttempts||Date.now()>deadline)return {plan:null,attempts};
  attempts++;
  // A true fit of these degrees is uniquely identified up to scale by its
  // first cols−1 defined points: cross multiplication has degree ≤ cols−2.
  // Two additional rows screen tentative fits, then we check ALL training.
  const equations=basis.slice(0,cols+1).map(([a,b])=>a.slice(0,aSize).concat(b.slice(0,d+1)));
  if(fullRankModulo(equations,cols))continue;
  const x=E.nullVector(equations,cols);if(!x)continue; // rank exactly cols−1
  const a=trim(x.slice(0,aSize)),b=trim(x.slice(aSize));if(zeroPoly(b))continue;
  const plan={kind:'rational-values',...primitiveRatio(a,b),start:0,proven:false,
   method:'データから有理関数を推測 → Horner 法で分子・分母を評価'};
  // Cross multiplication can accept bogus values at a shared zero. Recheck
  // using the reduced rational function so removable zeros do not mask data.
  const degreesOK=shortAsymmetric?eligible(plan.A.length-1,plan.B.length-1):plan.B.length>1;
  if(degreesOK&&ratioFit(plan,training))return {plan,attempts};
 }
 return {plan:null,attempts};
}
function fitShortHypergeometric(points,maxDegree,maxUnknowns,maxAttempts,holdout){
 if(maxAttempts<=0||maxDegree<2||points.some(pt=>pt.value.zero()))return {g:null,attempts:0};
 // Only consecutive training points occur here. The ordinary d-degree
 // order-one template uses 2(d+1) columns even when the two actual
 // degrees are quite different. Try exact A/B only for settings that
 // could not meet that template's sample count; reuse the same recurrence.
 const ratios=points.slice(0,-1).map((pt,i)=>({n:pt.n,value:points[i+1].value.div(pt.value)}));
 const {plan,attempts}=proposeRatio(ratios,maxDegree,maxUnknowns,maxAttempts,true);
 if(!plan)return {g:null,attempts};
 const ratioDegrees=[plan.A.length-1,plan.B.length-1];
 return {g:{family:'short-hypergeometric',order:1,degree:Math.max(...ratioDegrees),ratioDegrees,
  p:[plan.A.map(a=>a.neg()),plan.B],train:points.length,holdout,
  method:'連続2項の有理比を厳密に推定',proven:false},attempts};
}
// Fixed bases, not arbitrary exponential fitting. Index span and number of
// basis templates are bounded independently of any extrapolated index.
const expBases=[-10,-8,-5,-4,-3,-2,2,3,4,5,8,10];
const expSpanLimit=256,expTemplateCount=expBases.length*(expBases.length+1)/2;
function constantExponentialAlias(training,last,constant,maxAttempts){
 if(training.length<7||last-training[0].n>expSpanLimit||maxAttempts<expTemplateCount)return null;
 const start=training[0].n;
 if(training.some(({n})=>(n-start)%2))return null;
 // The (+2)^k and (−2)^k columns coincide on sampled even offsets.
 // Const and Const+(2^k−(−2)^k)/4 are indistinguishable on training,
 // but differ at unseen odd offsets. No held-out value is needed.
 const scale=new E.Q(1n,4n);
 return {plan:null,reason:'ambiguous',attempts:0,alternatives:[
  {start,constant,terms:[]},{start,constant,terms:[{base:-2,coefficient:scale.neg()},{base:2,coefficient:scale}]},
 ]};
}
function expValue(plan,n){
 const t=BigInt(n-plan.start);
 return plan.terms.reduce((x,{base,coefficient})=>x.add(coefficient.mul(BigInt(base)**t)),plan.constant);
}
function proposeExponential(training,last,maxAttempts){
 const start=training[0].n,span=last-start;
 if(training.length<7||span>expSpanLimit)return {plan:null,reason:'ineligible',attempts:0};
 if(maxAttempts<expTemplateCount)return {plan:null,reason:'budget',attempts:0};
 const powers=training.map(({n,value})=>{
  const t=BigInt(n-start);
  return [value.b,expBases.map(b=>value.b*BigInt(b)**t),-value.a];
 });
 let plan=null,key='',attempts=0,deadline=Date.now()+3000;
 for(let i=0;i<expBases.length;i++)for(let j=i;j<expBases.length;j++){
  if(Date.now()>deadline)return {plan:null,reason:'budget',attempts};
  attempts++;
  const indices=i===j?[i]:[i,j],cols=indices.length+2;
  const rows=powers.map(([a,p,v])=>[a,...indices.map(k=>p[k]),v]);
  if(fullRankModulo(rows,cols))continue;
  const kernel=E.nullVector(rows,cols);
  // Full rank of the basis and a nonzero projective divisor are required.
  // A rank-deficient ±b pair on same-parity samples is not tried partially;
  // each singleton is still tested, so such genuinely different aliases
  // are detected via the full template scan.
  if(!kernel||kernel.at(-1).zero())continue;
  const terms=indices.flatMap((k,j)=>kernel[j+1].zero()?[]:[{
   base:expBases[k],coefficient:kernel[j+1].div(kernel.at(-1)),
  }]);
  if(!terms.length)continue;
  const constant=kernel[0].div(kernel.at(-1));
  const proposed={kind:'sparse-exponential-values',start,constant,terms,proven:false,
   method:'固定整数底の指数和を推測 → 繰り返し二乗法または累乗の逐次更新'};
  if(!training.every(pt=>expValue(proposed,pt.n).eq(pt.value)))continue;
  const signature=constant+';'+terms.map(t=>t.base+':'+t.coefficient).join(',');
  if(plan&&key!==signature)return {plan:null,reason:'ambiguous',attempts,alternatives:[plan,proposed]};
  plan=proposed;key=signature;
 }
 return {plan,reason:plan?'training-match':'no-match',attempts};
}
function exponentialGF(plan){
 const terms=plan.constant.zero()?plan.terms:[{base:1,coefficient:plan.constant},...plan.terms];
 const factors=terms.map(({base})=>[q(1),q(-base)]);
 const den=factors.reduce(mul,[q(1)]);
 const num=terms.map((t,i)=>factors.reduce((p,f,j)=>i===j?p:mul(p,f),[t.coefficient])).reduce(add,[q(0)]);
 return {kind:'通常母関数（推測）',formula:'('+E.polyText(num,'x')+') / ('+E.polyText(den,'x')+')',proven:false};
}
// Diagnostics may use coordinates of all input rows, but NEVER their
// held-out values. Candidate pairs were found entirely on the training set.
function nextDistinguishingPoint(kind,models,points){
 if(!models)return null;
 const [a,b]=models,seen=new Set(points.map(pt=>pt.n)),coordinateLimit=1000000;
 const valueAt=kind==='periodic'?periodicValue:kind==='quasipolynomial'?quasiValue:expValue;
 function answer(n,values=[valueAt(a,n),valueAt(b,n)]){
  return {kind,n,alternatives:values};
 }
 if(kind==='exponential'){
  // Asking for a point outside this interval would disqualify the whole
  // fixed-base inference on the next run. Bound the exact work as well.
  const end=Math.min(coordinateLimit,a.start+expSpanLimit);
  for(let n=a.start;n<=end;n++)if(!seen.has(n)){
   const values=[valueAt(a,n),valueAt(b,n)];
   if(!values[0].eq(values[1]))return answer(n,values);
  }
  return null;
 }
 if(kind==='quasipolynomial'){
  // Within a differing residue class, a nonzero difference polynomial
  // can vanish at only finitely many integers. Search genuinely new points.
  const cycle=a.period*b.period,start=points[0].n;
  let first=Infinity;
  for(let off=0;off<cycle;++off){
   let n=start+off;
   if(polyEqual(a.branches[n%a.period],b.branches[n%b.period]))continue;
   for(;n<=coordinateLimit&&n<first;n+=cycle){
    if(!seen.has(n)&&!quasiValue(a,n).eq(quasiValue(b,n))){first=n;break;}
   }
  }
  return first===Infinity?null:answer(first);
 }
 const begin=Math.max(a.begin,b.begin);
 for(let n=a.start;n<begin&&n<=coordinateLimit;n++)if(!seen.has(n)){
  const values=[valueAt(a,n),valueAt(b,n)];
  if(!values[0].eq(values[1]))return answer(n,values);
 }
 // The disagreement is periodic after both onsets. Find the first unseen
 // index in each differing residue of a common cycle, then take the least.
 const cycle=a.period*b.period;
 let first=Infinity;
 for(let n=begin;n<begin+cycle&&n<=coordinateLimit;n++)if(!valueAt(a,n).eq(valueAt(b,n))){
  let novel=n;while(seen.has(novel))novel+=cycle;
  if(novel<=coordinateLimit)first=Math.min(first,novel);
 }
 return first===Infinity?null:answer(first);
}
function piecewiseValue(plan,n){
 return E.polyEval(n<plan.threshold?plan.left:plan.right,n);
}
function tryPiecewise(points,holdout,degreeCap,maxUnknowns,maxAttempts){
 const d=Math.min(4,Math.floor(degreeCap)),need=d+3,cut=points.length-holdout;
 if(d<1||points.length>256||cut<2*need+2)return null;
 // These four or more rows are fixed by sorted index positions. Neither
 // endpoint interpolation, priority checks, nor threshold selection sees
 // y at these positions. Indices 1 and 3 are necessarily on the left of
 // any candidate with enough left training observations.
 const holdoutRows=[1,3,...Array.from({length:holdout},(_,i)=>cut+i)];
 const train=points.slice(0,cut).filter((_,i)=>i!==1&&i!==3);
 const a=train.slice(0,d+1),b=train.slice(-d-1);
 const left=polynomial(a,a.length,d),right=polynomial(b,b.length,d);
 if(!left||!right||left.length+right.length+1>maxUnknowns||(left.length===1&&right.length===1))return null;
 // With a(n)=L(n) for n<t and a(n)=R(n) for n>=t, each left mismatch
 // imposes t<=n and each right mismatch imposes t>n. Intersect all
 // constraints; do not use sample-count restrictions to fake uniqueness.
 let lo=-Infinity,hi=Infinity;
 for(const pt of train){
  if(!E.polyEval(left,pt.n).eq(pt.value))hi=Math.min(hi,pt.n);
  if(!E.polyEval(right,pt.n).eq(pt.value))lo=Math.max(lo,pt.n+1);
 }
 if(!Number.isFinite(lo)||!Number.isFinite(hi)||lo>hi||lo<=train[need-1].n||hi>train.at(-need).n)return null;
 // If an older model is already supported, leave its pipeline unchanged.
 // This check also uses only the (smaller) piecewise training set.
 const ordinary=polynomial(train,train.length,Math.min(32,degreeCap));
 if((ordinary&&train.length>=ordinary.length+2)||
    proposeQuasi(train,degreeCap,maxUnknowns,holdout))return null;
 const periodic=proposeEventual(train,holdout,maxUnknowns);
 if(periodic.plan||periodic.ambiguous||proposeRatio(train,degreeCap,maxUnknowns,maxAttempts).plan)return null;
 const interval=[lo,hi],base={interval,holdoutRows,train:train.length};
 // Distinct adjacent choices can only differ on [lo,hi). If a nonzero
 // degree-d difference vanishes at d+1 points it would be identically 0.
 for(let n=lo;n<hi&&n<=lo+d;++n){
  if(!E.polyEval(left,n).eq(E.polyEval(right,n)))
   return {...base,plan:null,reason:'piecewise-ambiguous',witness:n};
 }
 const plan={kind:'piecewise-polynomial',start:points[0].n,threshold:lo,interval,left,right,proven:false,
  method:'切替前後の多項式を推測 → 2つの Horner 法から選択',
  nthComplexity:'O(d+1)（d は両側の次数の最大）',prefixComplexity:'O((N−START+1)(d+1))',modulus:998244353};
 if(!holdoutRows.every(i=>piecewiseValue(plan,points[i].n).eq(points[i].value)))
  return {...base,plan:null,reason:'piecewise-holdout'};
 return {...base,plan,reason:'holdout-match'};
}
// Training must be consecutive in the compressed index k. The grid
// is fixed by training coordinates; only reserved indices may have gaps.
const strideCheckSlots=128,strideCheckMagnitude=1n<<4096n;
function proposeStride(training,test,holdout,orderCap,maxUnknowns,remaining){
 if(training.length<5||remaining<=0)return null;
 const start=training[0].n,h=training[1].n-start;
 if(h<2||!training.every((pt,i)=>pt.n===start+h*i)||
  !test.every(pt=>(pt.n-start)%h===0))return null;
 const last=(test.at(-1).n-start)/h;
 if(last-training.length+1>strideCheckSlots)return null;
 const seq=training.map(pt=>pt.value).concat(Array(holdout).fill(null));
 const deadline=Date.now()+3000;
 for(let r=1;r<=Math.min(4,orderCap,maxUnknowns-1,remaining,Math.floor((training.length-3)/2));++r){
  // The modular rank certificate and exact training check used here
  // identify a one-dimensional solution in the selected order.
  const g=M.fit(seq,0,r,0,{holdout,deadline,trainOnly:true});
  if(!g)continue;
  const Q=g.p.map(x=>x[0]).reverse(),seeds=seq.slice(0,r);
  const P=trim(mul(seeds,Q).slice(0,r));
  return {kind:'stride-recurrence',start,stride:h,g,P,Q,seeds,proven:false,
   method:'等間隔の部分列で定数係数漸化式を推測 → Bostan–Mori 法'};
 }
 return null;
}
function strideStep(g,tail){
 const {p,order}=g,t=tail.length-order;
 return p.slice(0,order).reduce((s,row,j)=>s.add(row[0].mul(tail[t+j])),q(0)).neg().div(p[order][0]);
}
function validateStride(plan,training,test,seq){
 const {g,start,stride}=plan;
 const last=(test.at(-1).n-start)/stride,gaps=last+1-seq.length;
 if(gaps===0)return M.verify(g,seq,0,true)?{tail:seq.slice(-g.order),gaps}:{reason:'stride-holdout'};
 const within=x=>x.a>-strideCheckMagnitude&&x.a<strideCheckMagnitude&&x.b<strideCheckMagnitude;
 const deadline=Date.now()+1000,tail=seq.slice(training.length-g.order,training.length);
 if(!g.p.every(row=>row.every(within))||!tail.every(within))return {reason:'stride-holdout-budget'};
 // Never feed a held-out value back into the recurrence. Its true
 // coordinate is compared against the value predicted from training.
 let k=training.length-1;
 try{
  for(const pt of test){
   const index=(pt.n-start)/stride;
   for(;k<index;k++){
    if(Date.now()>deadline)return {reason:'stride-holdout-budget'};
    const value=strideStep(g,tail);
    if(!within(value))return {reason:'stride-holdout-budget'};
    tail.shift();tail.push(value);
   }
   if(!tail.at(-1).eq(pt.value))return {reason:'stride-holdout'};
  }
 }catch(err){
  if(!(err instanceof RangeError)&&!err.message.includes('大きすぎます'))throw err;
  return {reason:'stride-holdout-budget'};
 }
 return Date.now()>deadline?{reason:'stride-holdout-budget'}:{tail,gaps};
}
// Inspect only the same five extrapolation slots as the exact preview.
// This is a discovered obstruction in a runnable modular recurrence,
// not a claim that all inputs before it are mathematically correct.
function fieldForecastPole(plan,last){
 if(plan?.kind!=='p-recursive')return null;
 const mod=BigInt(O.MOD),unit=x=>x.b%mod!==0n;
 if(!plan.seeds.every(unit)||!plan.p.every(p=>p.every(unit)))return null;
 const lead=plan.p[plan.order].map(O.residue);
 for(let i=1;i<=5;++i){
  const n=last+i,x=BigInt(n-plan.order)%mod;
  if(lead.reduceRight((v,a)=>(v*x+a)%mod,0n)===0n)return n;
 }
 return null;
}
function ast(p){let a={type:'num',value:p.at(-1)};for(let i=p.length-2;i>=0;i--)a={type:'bin',op:'+',left:{type:'bin',op:'*',left:a,right:{type:'var',name:'n'}},right:{type:'num',value:p[i]}};return a;}
function analyzeModular(points,options,limits){
 const modulus=M.parsePrime(options.sampleMod),P=BigInt(modulus);
 const {maxOrder,maxDegree,maxUnknowns,maxAttempts,train,holdout}=limits;
 const start=points[0].n,count=points.length;
 const reduce=x=>(x%P+P)%P;
 const seq=points.map(({n,value},i)=>{
  if(n!==start+i)throw Error('mod で漸化式を推測するには連続した添字が必要です。');
  if(value.b!==1n)throw Error('mod 指定時は整数の剰余を入力してください（n = '+n+'）。');
  return q(reduce(value.a));
 });
 const training=seq.slice(0,train).map(v=>Number(v.a));
 const deadline=Date.now()+60000;
 // Check each training equation directly with BigInt. At a genuine singular
 // row the equation can constrain earlier terms without determining the next
 // one; only an observed training value can serve as a seed there.
 const terms=training.map(BigInt);
 function row(g,i){
  let lower=0n,active=false;
  const index=BigInt(start+i);
  for(let j=0;j<=g.order;j++){
   let c=0n;
   for(let k=g.p[j].length-1;k>=0;k--)c=reduce(c*index+g.p[j][k].a);
   if(j===g.order)return {lead:c,lower,active};
   active||=c!==0n;
   lower=(lower+c*terms[i+j])%P;
  }
 }
 function next(g,i){
  let {lead,lower}=row(g,i);
  if(!lead)return null;
  let v=reduce(-lower);
  for(let e=P-2n;e;e>>=1n,lead=lead*lead%P)if(e&1n)v=v*lead%P;
  return v;
 }
 let attempts=0,g=null;
 function validate(candidate){
  if(!candidate)return null;
  const r=candidate.order;
  let seedCount=r;
  for(let t=r;t<train;t++){
   const {lead,lower,active}=row(candidate,t-r);
   if(reduce(lower+lead*terms[t])!==0n)return null;
   if(!lead){
    // Never explain an outlier by multiplying every coefficient by (n-n0):
    // such a row says 0 = 0 regardless of *any* of the observations.
    if(!active)return null;
    seedCount=t+1;
   }
  }
  // A root at the very end of training is not evidence for the new branch.
  if(seedCount>r&&train-seedCount<Math.max(r,2))return null;
  candidate.seedCount=seedCount;
  return candidate;
 }
 function fit(r,d){
  attempts++;
  // The all-zero matrix cannot identify a unique coefficient vector. In
  // automatic mode only, try the constant-zero sequence as a named prior,
  // without claiming uniqueness. It must pass the same untouched holdout.
  const zero=!options.exactSearch&&r===1&&d===0&&training.every(x=>x===0);
  const candidate=zero?{order:1,degree:0,p:[[q(-1)],[q(1)]],unknowns:2,proven:false,
   method:'推定用の値がすべて 0 のため、定数列 0 を候補とします。漸化式の係数は一意には決まりません。'}:
   M.fieldRecurrence(training,start,r,d,modulus,deadline);
  return validate(candidate);
 }
 if(options.exactSearch){
  const cols=(maxOrder+1)*(maxDegree+1);
  if(cols>maxUnknowns)throw Error('指定した階数・次数が未知係数上限を超えています。');
  if(maxDegree>=modulus)throw Error('係数の次数は mod 未満にしてください。');
  if(train<cols+maxOrder+2)throw Error('指定した階数・次数には検算分を除いて '+(cols+maxOrder+2)+' 項以上必要です。');
  g=fit(maxOrder,maxDegree);
 }else{
  search:for(let cost=2;cost<=Math.min(maxUnknowns,train-3);cost++){
   for(let d=0;d<=Math.min(maxDegree,modulus-1);d++){
    const r=cost/(d+1)-1;
    if(!Number.isInteger(r)||r<1||r>maxOrder||train-r<cost+2)continue;
    if(attempts>=maxAttempts||Date.now()>deadline)break search;
    g=fit(r,d);
    if(g)break search;
   }
  }
 }
 // When the dense rectangle needs more coefficients than the training
 // budget, search only A(n)y[n]+B(n)y[n+r]=0. Pick using training ONLY
 // and require the reserved suffix to cover every residue class modulo r.
 if(!g&&!options.exactSearch){
  const shapes=[],cap=Math.min(6,maxDegree,modulus-1);
  for(let r=1;r<=Math.min(maxOrder,holdout);r++)for(let a=0;a<=cap;a++)for(let b=0;b<=cap;b++){
   const cols=a+b+2,d=Math.max(a,b),dense=(r+1)*(d+1);
   if(cols>=dense||cols>maxUnknowns||train-r<cols+2)continue;
   if(dense<=maxUnknowns&&train-r>=dense+2)continue; // dense model already eligible
   shapes.push([r,a,b,cols]);
  }
  shapes.sort((x,y)=>(x[0]+x[3])-(y[0]+y[3])||x[3]-y[3]||x[1]-y[1]);
  for(const [r,a,b] of shapes){
   if(attempts>=maxAttempts||Date.now()>deadline)break;
   attempts++;
   g=validate(M.fieldTwoLag(training,start,r,a,b,modulus,deadline));
   if(g)break;
  }
 }
 // Freeze the candidate before reading the held-out suffix. Never retry on failure.
 let reason=attempts?'探索範囲内に一意に予測できる漸化式が見つかりませんでした。':'推定用の項が不足しています。連続する項を追加してください。';
 if(g){
  for(let t=train;t<count;t++){
   const x=next(g,t-g.order);
   if(x===null||x!==seq[t].a){
    reason='n = '+(start+t)+(x===null?' で最高次の項の係数が 0 になり検算できません。':' で検算に失敗しました。');
    g=null;break;
   }
   terms.push(x);
  }
 }
 const predictions=[];
 let fast=null;
 if(g){
  Object.assign(g,{train,holdout,modulus});
  reason=(g.family==='field-two-lag'?'間隔 '+g.order+' の二項漸化式（係数の次数 '+g.lagDegrees.join(', ')+'）を推定。末尾の検算は全 '+g.order+' 剰余類を含みます。':'')+'指定した法で一致した未証明の候補です。整数上での一致は保証しません。';
  const seeds=g.seedCount??g.order;
  if(seeds>g.order){
   const note='n = '+(start+seeds-1)+' までは特異点を含むため実測の初期値を使用。末尾の検算項は初期値に含みません。';
   g.method+=' '+note;reason+=' '+note;
  }
  for(let t=count;t<count+5;t++){
   const x=next(g,t-g.order);
   if(x===null){reason+=' n = '+(start+t)+' で係数が 0 になるため、以降の予測を停止しました。';break;}
   terms.push(x);predictions.push({n:start+t,value:q(x)});
  }
  const linear='O(Nr(d+1) + ⌈N/4096⌉ log p)';
  const constant=g.p.every(row=>row.length===1),bsgs=modulus===998244353&&g.order<=4;
  fast={kind:'p-recursive',...g,start,seeds:seq.slice(0,seeds),
   method:'mod '+modulus+' の P-recursive 推定',prefixComplexity:constant?'O(Lr)（L は出力項数）':linear,
   nthComplexity:constant?'O(r² log(N−START+2))（定数係数漸化式）':bsgs?'Õ(r³ √((d+1)N))（多項式行列BSGS）':linear};
 }
 return {mode:'samples',source:'Sequence modulo '+modulus,modulus,seq,count,start,
  samplePoints:points.map(({n},i)=>({n,value:seq[i]})),g,fast,predictions,
  simple:null,steps:[],gf:null,differential:null,polynomial:null,
  structure:{type:'mod '+modulus,reason:train+' 項で推定し、末尾 '+holdout+' 項を検算用に確保。'},
  search:{...limits,attempts},sampleNotice:'mod '+modulus+' ／ '+reason};
}
function analyze(text,options={}){
 if(options.sampleFormat==='table'){
  const N=root.SigmaSampleND||(typeof require!=='undefined'?require('./sigma-samples-nd.js'):null);
  if(!N)throw Error('多変数データ用の解析モジュールが読み込まれていません');
  return N.analyze(text,options);
 }
 const points=parse(text,options.sampleFormat||'pairs',Number(options.sampleStart)||0),seq=points.map(p=>p.value),start=points[0].n,count=seq.length,holdout=Math.min(8,Math.max(2,Math.floor(count/4))),train=count-holdout,consecutive=points.every((p,i)=>p.n===start+i);
 const orderCap=Math.max(1,Math.min(32,Number(options.maxOrder)||8)),degreeCap=Math.max(0,Math.min(255,options.maxDegree===undefined?4:Number(options.maxDegree))),maxUnknowns=Math.max(4,Math.min(512,Number(options.maxUnknowns)||128)),maxAttempts=Math.max(1,Math.min(256,Number(options.maxAttempts)||96));
 if(String(options.sampleMod??'').trim())return analyzeModular(points,options,{
  maxOrder:orderCap,maxDegree:degreeCap,maxUnknowns,maxAttempts,train,holdout
 });
 const piece=options.exactSearch?null:tryPiecewise(points,holdout,degreeCap,maxUnknowns,maxAttempts);
 if(piece){
  const {plan,interval:[lo,hi]}=piece;
  const notice=plan?(lo===hi?'切替添字 n = '+lo+' の候補。':'切替添字 '+lo+'〜'+hi+' は予測が同じで、位置は一意ではありません。')+
    '両側の未使用の検算点で一致しました。未証明の候補です。':
   piece.reason==='piecewise-ambiguous'?'訓練点に合う切替添字 '+lo+'〜'+hi+' で予測が分かれます。n = '+piece.witness+' の実測値を追加してください。C++ は生成しません。':
   '訓練点から選んだ区分多項式が、独立した検算点で一致しませんでした。切替位置や手法を変えて再試行しません。';
  const predictions=plan?Array.from({length:5},(_,i)=>{
   const n=points.at(-1).n+i+1;return {n,value:piecewiseValue(plan,n)};
  }):[];
  return {mode:'samples',source:'User supplied input/output data ('+count+' samples)',samplePoints:points,seq,start,count,
   simple:null,steps:[],g:null,gf:null,fast:plan,polynomial:null,predictions,differential:null,
   structure:{type:'切替1回の区分多項式の推測',reason:piece.train+'件の推定点と、左2件・右'+holdout+'件の独立した検算用データ。'},
   search:{maxOrder:orderCap,maxDegree:degreeCap,maxUnknowns,maxAttempts,attempts:0,train:piece.train,holdout:piece.holdoutRows.length,
    holdoutRows:piece.holdoutRows,changeInterval:piece.interval,sampleReason:piece.reason,
    sampleRequirement:(orderCap+1)*(degreeCap+1)+orderCap+holdout+2},sampleNotice:notice};
 }
 const training=points.slice(0,train),test=points.slice(train);
 const polynomialFit=options.exactSearch?null:polynomial(training,train,Math.min(32,degreeCap));
 // Do not prioritize an exact-fit interpolant without redundant evidence
 // over a quasipolynomial/rational model with extra training checks.
 const supportedPolynomial=polynomialFit&&train>=polynomialFit.length+2?polynomialFit:null;
 const proposed=options.exactSearch||supportedPolynomial?null:proposeQuasi(training,degreeCap,maxUnknowns,holdout);
 const periodSearch=options.exactSearch||supportedPolynomial||proposed?{plan:null,ambiguous:false}:proposeEventual(training,holdout,maxUnknowns);
 const ratioSearch=options.exactSearch||supportedPolynomial||proposed||periodSearch.plan||periodSearch.ambiguous?{plan:null,attempts:0}:proposeRatio(training,degreeCap,maxUnknowns,maxAttempts);
 const constantAlias=supportedPolynomial?.length===1&&!consecutive?
  constantExponentialAlias(training,points.at(-1).n,supportedPolynomial[0],maxAttempts):null;
 const expSearch=constantAlias||(options.exactSearch||consecutive||supportedPolynomial||proposed||periodSearch.plan||periodSearch.ambiguous||ratioSearch.plan?
  {plan:null,reason:'skipped',attempts:0}:proposeExponential(training,points.at(-1).n,maxAttempts));
 const ordinary=constantAlias?null:supportedPolynomial||
  (!proposed&&!periodSearch.plan&&!periodSearch.ambiguous&&!ratioSearch.plan&&!expSearch.plan&&expSearch.reason!=='ambiguous'?polynomialFit:null);
 // Fix the model without looking at the held-out values. A failed test does
 // not promote another period, degree, or family (nor an uncovered class).
 const strided=options.exactSearch||consecutive||ordinary||proposed||periodSearch.plan||periodSearch.ambiguous||
  ratioSearch.plan||expSearch.plan||['ambiguous','budget'].includes(expSearch.reason)?null:
  proposeStride(training,test,holdout,orderCap,maxUnknowns,maxAttempts-ratioSearch.attempts-expSearch.attempts);
 const strideCheck=strided?validateStride(strided,training,test,seq):null;
 const stride=strideCheck?.tail?strided:null;
 const reciprocalAlias=ordinary&&supportedPolynomial?polynomialReciprocalAlias(ordinary,points,degreeCap,maxUnknowns):null;
 const p=ordinary&&!reciprocalAlias&&test.every(pt=>E.polyEval(ordinary,pt.n).eq(pt.value))?ordinary:null;
 const quasiAmbiguous=!!proposed?.alternatives;
 const quasi=proposed&&!quasiAmbiguous&&validateQuasi(proposed,test)?proposed:null;
 const periodic=periodSearch.plan&&validateEventual(periodSearch.plan,test)?periodSearch.plan:null;
 const ratio=ratioSearch.plan&&ratioFit(ratioSearch.plan,test)?ratioSearch.plan:null;
 const exponential=expSearch.plan&&test.every(pt=>expValue(expSearch.plan,pt.n).eq(pt.value))?expSearch.plan:null;
 let g=null,attempts=0,deadline=Date.now()+60000;
 if(!ordinary&&!proposed&&!periodSearch.plan&&!periodSearch.ambiguous&&!ratioSearch.plan&&consecutive){if(options.exactSearch){if((orderCap+1)*(degreeCap+1)>maxUnknowns)throw Error('指定した階数・次数が未知係数上限を超えています');g=M.fit(seq,start,orderCap,degreeCap,{holdout,deadline,trainOnly:true});attempts++;}else{outer:for(let cost=2;cost<=Math.min(maxUnknowns,train-3);cost++)for(let d=0;d<=degreeCap;d++)for(let r=1;r<=orderCap;r++){if((r+1)*(d+1)!==cost||train-r<cost+2)continue;if(attempts>=maxAttempts||Date.now()>deadline)break outer;attempts++;g=M.fit(seq,start,r,d,{holdout,deadline,trainOnly:true});if(g)break outer;}}}
 let hypergeometricAttempts=0;
 if(!g&&attempts>0&&!options.exactSearch&&consecutive){
  const extra=fitShortHypergeometric(training,degreeCap,maxUnknowns,maxAttempts-attempts,holdout);
  g=extra.g;hypergeometricAttempts=extra.attempts;
 }
 const hypergeometric=g?.family==='short-hypergeometric';
 // A recurrence must determine the next value at every tested step, not
 // just give a vanishing relation. No more shapes are tried after validation.
 // Ratio fitting needs nonzero training values, but verification uses
 // the original recurrence, not division by a previous sample. A zero
 // predicted by a nonzero leading coefficient is a valid exact match.
 const recurrenceRejected=!!g&&!M.verify(g,seq,start,true);
 if(recurrenceRejected)g=null;
 let fast=null,gf=null;if(p){fast={kind:'polynomial',p,start:0,proven:false,method:'データから多項式を推測 → Horner 法'};let rat=O.rationalGF(ast(p));gf={kind:'通常母関数（推測）',formula:'('+E.polyText(rat.a,'x')+') / ('+E.polyText(rat.b,'x')+')',proven:false};}
 else if(periodic){
  fast=periodic;
  const den=[q(1),...Array(periodic.period-1).fill(q(0)),q(-1)];
  const num=add(mul(periodic.seeds,den),[...Array(periodic.seeds.length).fill(q(0)),...periodic.tail]);
  gf={kind:'通常母関数（推測）',formula:'('+E.polyText(num,'x')+') / ('+E.polyText(den,'x')+')',proven:false};
 }
 else if(quasi||ratio)fast=quasi||ratio;
 else if(exponential){fast=exponential;gf=exponentialGF(exponential);}
 else if(stride)fast=stride;
 else if(g){g.proven=false;if(g.degree===0){let Q=g.p.map(x=>x[0]).reverse(),P=trim(mul(seq.slice(0,g.order),Q).slice(0,g.order));fast={kind:'rational',P,Q,start,proven:false,method:'データから定数係数漸化式を推測 → Bostan–Mori / FPS inverse'};gf={kind:'通常母関数（推測）',formula:'('+E.polyText(P,'x')+') / ('+E.polyText(Q,'x')+')',proven:false};}else fast={kind:'p-recursive',p:g.p,order:g.order,degree:g.degree,seeds:seq,start,proven:false,method:hypergeometric?'有理比から階数1の漸化式を推測 → 専用漸化式':'データからP-recursiveを推測 → 専用漸化式'};}
 if(fast){
  fast.nthComplexity=stride?'O(r² log(k+2))、r は漸化式の階数':exponential?'O(k log(N−START+2))、k は底の個数':periodic?'O(1)':ratio?'O(d + log MOD)、d は分子と分母の次数の和':quasi?'O(d+1)、d は剰余別の最大次数':O.complexity(fast,'nth');
  fast.prefixComplexity=stride?'未対応（等間隔の添字のみ）':exponential?'O(k(N−START+1))':periodic?'O(N−START+1)':ratio?'O((N+1)d + log MOD)':quasi?'O((N+1)(d+1))':O.complexity(fast,'prefix');
  fast.modulus=998244353;
 }
 const predictions=[];let extended=stride?strideCheck.tail.slice():seq.slice(),exactForecastPole=null;for(let i=1;fast&&i<=5;i++){
  const n=points.at(-1).n+i*(stride?.stride||1);try{let v;
   if(p)v=E.polyEval(p,n);else if(quasi)v=quasiValue(quasi,n);else if(periodic)v=periodicValue(periodic,n);else if(ratio)v=ratioValue(ratio,n);else if(exponential)v=expValue(exponential,n);
   else if(stride){
    v=strideStep(stride.g,extended);extended.push(v);
   }
   else{
    const t=n-g.order,den=E.polyEval(g.p[g.order],t);
    if(den.zero()){exactForecastPole=n;break;}
    let s=q(0);for(let j=0;j<g.order;j++)s=s.add(E.polyEval(g.p[j],t).mul(extended[t+j-start]));
    v=s.neg().div(den);extended.push(v);
   }
   predictions.push({n,value:v});
  }catch{break;}
 }
 const sampleReason=fast?'holdout-match':
  quasiAmbiguous?'quasipolynomial-ambiguous':
  proposed?'quasipolynomial-holdout':
  periodSearch.plan?'periodic-holdout':
  ratioSearch.plan?'ratio-holdout':
  strided?strideCheck.reason:
  recurrenceRejected?'recurrence-holdout':
  reciprocalAlias?'polynomial-rational-ambiguous':
  ordinary?'polynomial-holdout':
  periodSearch.ambiguous?'periodic-ambiguous':
  options.exactSearch&&!consecutive?'nonconsecutive':'no-fit';
 const disambiguation=reciprocalAlias||(quasiAmbiguous?nextDistinguishingPoint('quasipolynomial',proposed.alternatives,points):
  periodSearch.ambiguous?nextDistinguishingPoint('periodic',periodSearch.alternatives,points):
  expSearch.reason==='ambiguous'?nextDistinguishingPoint('exponential',expSearch.alternatives,points):null);
 const hint=disambiguation?' n = '+disambiguation.n+' の値を追加すると、少なくとも2候補を区別できます。':'';
 const sampleNotice=quasi?'周期 '+quasi.period+' の準多項式候補（未証明）。未使用の検算点が全剰余を覆い、全点で一致しました。未入力の添字での一致は保証しません。':
  quasiAmbiguous?'周期 '+proposed.period+' と '+proposed.alternatives[1].period+' の準多項式が訓練点に合いますが、未入力の添字で予測が異なります。C++ は生成しません。'+hint:
  proposed?'訓練点に合う準多項式は、末尾の検算点で全剰余を確認できないか、一致しませんでした。別の周期での再試行はしていません。':
  periodic?'前置列のあと n = '+periodic.begin+' から周期 '+periodic.period+' の候補（未証明）。検算点が全剰余を覆い、全点で一致しました。周期の開始位置も推測です。':
  periodSearch.plan?'訓練点に合う周期の候補は、検算点が全剰余を覆わないか、一致しませんでした。周期・開始位置を変えた再試行はしていません。':
  ratio?'既約化した有理関数の候補（未証明）。検算点で一致しました。新しい添字で分母が 0 なら未定義です。':
  ratioSearch.plan?'訓練点に合う有理関数は、末尾の検算点で一致しないか、分母が 0 でした。検算結果を使った再試行はしていません。':
  exponential?'固定した整数底から求めた指数和の候補（未証明）。未使用の検算点で一致しました。':
  expSearch.plan?'訓練点に合う指数和は、末尾の検算点で一致しませんでした。底を変えた再試行はしていません。':
  constantAlias?'推定用の添字が同じ偶奇だけなので、定数と、未入力の添字で定数から外れる指数和を区別できません。C++ は生成しません。'+hint:
  expSearch.reason==='ambiguous'?'訓練点に一致する指数和が複数あり、絞り込めません。同じ偶奇の添字だけでは底の符号を区別できません。'+hint:
  expSearch.reason==='budget'?'指数和の候補をすべて確認する前に探索上限に達しました。候補数の上限を上げてください。':
  stride?'n = '+stride.start+' + '+stride.stride+'k（k ≥ 0）の部分列だけの候補（未証明）。未使用の検算点で一致しました。'+
   (strideCheck.gaps?'入力されていない格子点 '+strideCheck.gaps+' 件は漸化式の予測値だけで進めました。':'')+'格子外の添字の値は推測しません。':
  strideCheck?.reason==='stride-holdout-budget'?'等間隔の部分列の独立検算が計算上限に達したため、候補は採用しません。':
  strided?'等間隔の部分列に対する候補が、末尾の独立検算点で一致しませんでした。間隔・階数などを変えて再試行しません。':
  reciprocalAlias?'多項式と有理関数の未証明の候補が、入力済みのすべての添字で同じ値を予測します。候補を区別できないため、C++ は生成しません。'+hint:
  recurrenceRejected?'訓練点から選んだ漸化式は、検算点に一致しないか、その値を一意に定められませんでした。別の漸化式は再試行していません。':
  g&&hypergeometric?'連続2項の有理比から求めた階数1の漸化式候補（分子次数 '+g.ratioDegrees[0]+'、分母次数 '+g.ratioDegrees[1]+'）。未使用の検算点で一致した未証明の候補です。':
  fast?'入力データに一致する未証明の候補です。未入力の点での一致は保証しません。':
  periodSearch.ambiguous?'訓練点に一致するが異なる前置列・周期候補があり、絞り込めません。'+(hint||'別の添字のデータを追加してください。'):
  options.exactSearch&&!consecutive?'指定次数の漸化式探索には連続した添字が必要です。':'検算を通る候補がありません。データの追加や探索設定の変更を試してください。';
 // All result paths reserve the holdout, but ambiguity or no training fit
 // never uses its values. The UI must not claim otherwise.
 const ambiguous=!!reciprocalAlias||quasiAmbiguous||periodSearch.ambiguous||expSearch.reason==='ambiguous';
 const checked=ordinary||proposed||periodSearch.plan||ratioSearch.plan||expSearch.plan||strided||g||recurrenceRejected;
 const splitInfo=ambiguous?train+'件の推定点だけでは候補を絞れないため、残り'+holdout+'件での検算には進んでいません。':
  count+'件中、'+train+'件を推定用に、残り'+holdout+'件を検算用に分けました。'+
  (checked?'':'推定できる候補がなかったため、検算には進んでいません。');
 return {mode:'samples',source:'User supplied input/output data ('+count+' samples)',samplePoints:points,seq,start,count,
  simple:p?E.simplify(ast(p)):null,steps:[],g,gf,fast,polynomial:p,predictions,
  structure:{type:'データからの推測',reason:splitInfo+(ambiguous?'':consecutive?'連続添字のため漸化式も探索できます。':'飛び飛びの添字でも多項式・準多項式・有理関数を探索できます。最初の連続区間が十分なら、途中からの周期も探索できます。範囲が256以内の飛び飛びの添字では固定整数底の指数和も探索します。')},
  differential:O.differentialEquation(g,seq,start),search:{sampleReason,maxOrder:orderCap,maxDegree:degreeCap,maxUnknowns,maxAttempts,attempts,ratioAttempts:ratioSearch.attempts,exponentialAttempts:expSearch.attempts,exponentialReason:expSearch.plan?(exponential?'holdout-match':'holdout-mismatch'):expSearch.reason,recurrenceReason:recurrenceRejected?'holdout-mismatch':g?'holdout-match':attempts||hypergeometricAttempts?'no-fit':'skipped',hypergeometricAttempts,disambiguation,recurrenceForecastPoles:{exact:exactForecastPole,modular:fieldForecastPole(fast,points.at(-1).n)},strideDomain:strided?{start:strided.start,step:strided.stride,order:strided.g.order}:null,train,holdout,sampleRequirement:(orderCap+1)*(degreeCap+1)+orderCap+holdout+2},sampleNotice};
}
const evaluationMod=998244353n,evaluationMax=(1n<<63n)-1n;
function evaluationError(code,message){return Object.assign(Error(message),{code});}
function evaluationIndex(input,start){
 let n;
 if(typeof input==='bigint')n=input;
 else if(typeof input==='number'&&Number.isSafeInteger(input))n=BigInt(input);
 else if(typeof input==='string'&&input.length<=24&&/^[+-]?\d{1,19}$/.test(input.trim()))n=BigInt(input.trim());
 else throw evaluationError('invalid-index','添字は正確な整数で指定してください。大きい数は10進文字列が必要です。');
 if(n<start||n>evaluationMax)throw evaluationError('index-out-of-range','添字は START = '+start+' 以上、符号付き64 bit整数の範囲で指定してください。');
 return n;
}
// Pure point evaluation for independent-value sample models. The returned
// function reuses modular coefficients. In prime-field data mode, bounded
// forward evaluation also supports validated P-recursive candidates; it
// does not infer exact integer values from observed residues.
function candidateEvaluator(result,arithmetic='exact'){
 if(arithmetic!=='exact'&&arithmetic!=='modular')throw evaluationError('bad-arithmetic','exact または modular を指定してください。');
 if(result?.mode!=='samples')throw evaluationError('not-sample-result','1変数のデータ推測の結果を指定してください。');
 const plan=result.fast;
 if(!plan){
  const search=result.search;
  if(search?.disambiguation||search?.exponentialReason==='ambiguous'||['quasipolynomial-ambiguous','periodic-ambiguous','piecewise-ambiguous'].includes(search?.sampleReason))
   throw evaluationError('ambiguous','独立検算に進める候補を一つに絞れません。');
  throw evaluationError('no-candidate','独立検算に一致した候補がありません。');
 }
 if(result.modulus&&plan.kind==='p-recursive'){
  if(arithmetic!=='modular')throw evaluationError('field-only','剰余データから整数・有理数の厳密値は決まりません。');
  return M.preparePoint(plan,result.modulus,n=>evaluationIndex(n,BigInt(plan.start||0)));
 }
 if(!['polynomial','quasipolynomial','eventual-periodic','rational-values','piecewise-polynomial'].includes(plan.kind))
  throw evaluationError('unsupported-model','この候補は、ブラウザーでの任意添字の直接評価に対応していません。');
 const start=BigInt(plan.start||0),field=arithmetic==='modular',mod=evaluationMod;
 function coefficient(x){
  if(!field)return x;
  try{return O.residue(x);}catch(e){throw evaluationError('field-coefficients','係数の分母が法 998244353 で 0 です。');}
 }
 const horner=field?(p,n)=>{const x=n%mod;return p.reduceRight((r,a)=>(r*x+a)%mod,0n);}:E.polyEval;
 let point;
 if(plan.kind==='polynomial'){
  const p=plan.p.map(coefficient);point=n=>horner(p,n);
 }else if(plan.kind==='quasipolynomial'){
  const p=plan.branches.map(row=>row.map(coefficient)),period=BigInt(plan.period);
  point=n=>horner(p[Number(n%period)],n);
 }else if(plan.kind==='piecewise-polynomial'){
  const left=plan.left.map(coefficient),right=plan.right.map(coefficient),threshold=BigInt(plan.threshold);
  point=n=>horner(n<threshold?left:right,n);
 }else if(plan.kind==='eventual-periodic'){
  const seeds=plan.seeds.map(coefficient),tail=plan.tail.map(coefficient),begin=BigInt(plan.begin),period=BigInt(plan.period);
  point=n=>n<begin?seeds[Number(n-start)]:tail[Number((n-begin)%period)];
 }else{
  const a=plan.A.map(coefficient),b=plan.B.map(coefficient);
  if(field&&b.every(x=>x===0n))throw evaluationError('field-zero-denominator','法 998244353 で分母が零多項式です。');
  point=n=>{
   const den=horner(b,n);
   if(field){
    // Do not cancel using exact integer evaluations. Generated C++ requires
    // the reduced symbolic denominator itself to be a unit at this n.
    if(!den)throw evaluationError('field-pole','この添字では分母が法 998244353 で 0 です。');
    return horner(a,n)*O.residue(new E.Q(1n,den))%mod;
   }
   if(den.zero())throw evaluationError('exact-pole','この添字では分母が 0 のため、厳密値は未定義です。');
   return horner(a,n).div(den);
  };
 }
 return input=>point(evaluationIndex(input,start));
}
root.SigmaSamples={parse,analyze,parseValue:value,maxPoints,candidateEvaluator,splitValueRow,visitValueRow,sampleLines};if(typeof module!=='undefined')module.exports=root.SigmaSamples;
})(typeof globalThis!=='undefined'?globalThis:this);

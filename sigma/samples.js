(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine'):null),O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize'):null),M=root.SigmaModular||(typeof require!=='undefined'?require('./modular'):null),q=E.q;
const trim=p=>{while(p.length>1&&p.at(-1).zero())p.pop();return p},add=(a,b)=>trim(Array.from({length:Math.max(a.length,b.length)},(_,i)=>(a[i]||q(0)).add(b[i]||q(0)))),mul=(a,b)=>{let c=Array.from({length:a.length+b.length-1},()=>q(0));a.forEach((x,i)=>b.forEach((y,j)=>c[i+j]=c[i+j].add(x.mul(y))));return trim(c)};
function value(text){if(text.length>600)throw Error('値は600文字以内で入力してください');if(/^[+-]?\d+\/[+-]?\d+$/.test(text)){const [a,b]=text.split('/');return new E.Q(BigInt(a),BigInt(b));}if(!/^[+-]?(?:\d+(?:\.\d*)?|\.\d+)$/.test(text))throw Error('値は整数・小数・分数で入力してください: '+text.slice(0,40));let sign=text.startsWith('-')?-1n:1n,s=text.replace(/^[+-]/,''),parts=s.split('.');return new E.Q(sign*BigInt((parts[0]||'0')+(parts[1]||'')),10n**BigInt((parts[1]||'').length));}
function parse(text,format='pairs',start=0){
 if(typeof text!=='string'||text.length>500000)throw Error('データが大きすぎます');let points=[];
 if(format==='values'){if(!Number.isInteger(start)||start<0||start>1000000)throw Error('開始添字は0〜1000000の整数です');let cells=text.trim().split(/[\s,]+/).filter(Boolean);if(cells.length>768)throw Error('データは768件までです');points=cells.map((s,i)=>({n:start+i,value:value(s)}));}
 else if(format==='pairs'){for(const [i,row]of text.split(/\r?\n/).entries()){if(!row.trim())continue;if(!points.length&&/^\s*n[\s,]+(?:a\(n\)|value|output)\s*$/i.test(row))continue;let cells=row.trim().split(/[\s,]+/);if(cells.length!==2)throw Error((i+1)+'行目: n と値の2列を入力してください');if(!/^\d+$/.test(cells[0]))throw Error((i+1)+'行目: n は非負整数です');if(points.length>=768)throw Error('データは768件までです');points.push({n:Number(cells[0]),value:value(cells[1])});}}
 else throw Error('未知のデータ形式です');
 if(points.length<4||points.length>768)throw Error('4〜768件のデータを入力してください（末尾の2〜8件を検算に使います）');points.sort((a,b)=>a.n-b.n);for(let i=0;i<points.length;i++){if(!Number.isSafeInteger(points[i].n)||points[i].n>1000000)throw Error('添字は0〜1000000です');if(i&&points[i].n===points[i-1].n)throw Error('添字 '+points[i].n+' が重複しています');}return points;
}
function polynomial(points,train,degree){let coeff=[q(0)],basis=[q(1)];for(let i=0;i<Math.min(train,degree+1);i++){let {n,value}=points[i],den=E.polyEval(basis,n);let scale=value.sub(E.polyEval(coeff,n)).div(den);coeff=add(coeff,basis.map(x=>x.mul(scale)));if(points.slice(0,train).every(p=>E.polyEval(coeff,p.n).eq(p.value)))return points.slice(train).every(p=>E.polyEval(coeff,p.n).eq(p.value))?coeff:null;basis=mul(basis,[q(-n),q(1)]);}return null;}
// Select the period and each branch from training values only. Ordinary
// polynomials take precedence. Every residue needs at least two extra
// training samples beyond the fitted coefficients, not just interpolation.
function proposeQuasi(training,degreeCap,maxUnknowns,holdoutCount) {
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
  if(branches.length===period && branches.reduce((t,p)=>t+p.length,0)<=maxUnknowns)
   return {kind:'quasipolynomial',period,branches,start:0,proven:false,
    method:'剰余ごとの多項式を推測 → Horner 法（周期 '+period+'）'};
 }
 return null;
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
function proposeRatio(training,degreeCap,maxUnknowns,maxAttempts){
 const cap=Math.min(6,degreeCap),maxCols=Math.min(2*cap+2,maxUnknowns,training.length-1);
 if(cap<1||maxCols<3)return {plan:null,attempts:0};
 let attempts=0,deadline=Date.now()+3000;
 const basis=ratioRows(training.slice(0,maxCols+1),cap);
 for(let cols=3;cols<=maxCols;cols++)for(let d=1;d<=cap;d++){
  const aSize=cols-d-1;if(aSize<1||aSize>cap+1)continue;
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
  if(plan.B.length>1&&ratioFit(plan,training))return {plan,attempts};
 }
 return {plan:null,attempts};
}
function ast(p){let a={type:'num',value:p.at(-1)};for(let i=p.length-2;i>=0;i--)a={type:'bin',op:'+',left:{type:'bin',op:'*',left:a,right:{type:'var',name:'n'}},right:{type:'num',value:p[i]}};return a;}
function analyze(text,options={}){
 if(options.sampleFormat==='table'){
  const N=root.SigmaSampleND||(typeof require!=='undefined'?require('./sigma-samples-nd.js'):null);
  if(!N)throw Error('多変数データ用の解析モジュールが読み込まれていません');
  return N.analyze(text,options);
 }
 const points=parse(text,options.sampleFormat||'pairs',Number(options.sampleStart)||0),seq=points.map(p=>p.value),start=points[0].n,count=seq.length,holdout=Math.min(8,Math.max(2,Math.floor(count/4))),train=count-holdout,consecutive=points.every((p,i)=>p.n===start+i);
 const orderCap=Math.max(1,Math.min(32,Number(options.maxOrder)||8)),degreeCap=Math.max(0,Math.min(255,options.maxDegree===undefined?4:Number(options.maxDegree))),maxUnknowns=Math.max(4,Math.min(512,Number(options.maxUnknowns)||128)),maxAttempts=Math.max(1,Math.min(256,Number(options.maxAttempts)||96));
 const training=points.slice(0,train),test=points.slice(train);
 const polynomialFit=options.exactSearch?null:polynomial(training,train,Math.min(32,degreeCap));
 // Do not prioritize an exact-fit interpolant without redundant evidence
 // over a quasipolynomial/rational model with extra training checks.
 const supportedPolynomial=polynomialFit&&train>=polynomialFit.length+2?polynomialFit:null;
 const proposed=options.exactSearch||supportedPolynomial?null:proposeQuasi(training,degreeCap,maxUnknowns,holdout);
 const ratioSearch=options.exactSearch||supportedPolynomial||proposed?{plan:null,attempts:0}:proposeRatio(training,degreeCap,maxUnknowns,maxAttempts);
 const ordinary=supportedPolynomial||(!proposed&&!ratioSearch.plan?polynomialFit:null);
 // Fix the model without looking at the held-out values. A failed test does
 // not promote another period, degree, or family (nor an uncovered class).
 const p=ordinary&&test.every(pt=>E.polyEval(ordinary,pt.n).eq(pt.value))?ordinary:null;
 const quasi=proposed&&validateQuasi(proposed,test)?proposed:null;
 const ratio=ratioSearch.plan&&ratioFit(ratioSearch.plan,test)?ratioSearch.plan:null;
 let g=null,attempts=0,deadline=Date.now()+60000;
 if(!ordinary&&!proposed&&!ratioSearch.plan&&consecutive){if(options.exactSearch){if((orderCap+1)*(degreeCap+1)>maxUnknowns)throw Error('指定した階数・次数が未知係数上限を超えています');g=M.fit(seq,start,orderCap,degreeCap,{holdout,deadline});attempts++;}else{outer:for(let cost=2;cost<=Math.min(maxUnknowns,train-3);cost++)for(let d=0;d<=degreeCap;d++)for(let r=1;r<=orderCap;r++){if((r+1)*(d+1)!==cost||train-r<cost+2)continue;if(attempts>=maxAttempts||Date.now()>deadline)break outer;attempts++;g=M.fit(seq,start,r,d,{holdout,deadline});if(g)break outer;}}}
 let fast=null,gf=null;if(p){fast={kind:'polynomial',p,start:0,proven:false,method:'データから多項式を推測 → Horner 法'};let rat=O.rationalGF(ast(p));gf={kind:'通常母関数（推測）',formula:'('+E.polyText(rat.a,'x')+') / ('+E.polyText(rat.b,'x')+')',proven:false};}
 else if(quasi||ratio)fast=quasi||ratio;
 else if(g){g.proven=false;if(g.degree===0){let Q=g.p.map(x=>x[0]).reverse(),P=trim(mul(seq.slice(0,g.order),Q).slice(0,g.order));fast={kind:'rational',P,Q,start,proven:false,method:'データから定数係数漸化式を推測 → Bostan–Mori / FPS inverse'};gf={kind:'通常母関数（推測）',formula:'('+E.polyText(P,'x')+') / ('+E.polyText(Q,'x')+')',proven:false};}else fast={kind:'p-recursive',p:g.p,order:g.order,degree:g.degree,seeds:seq,start,proven:false,method:'データからP-recursiveを推測 → 専用漸化式'};}
 if(fast){
  fast.nthComplexity=ratio?'O(d + log MOD)、d は分子と分母の次数の和':quasi?'O(d+1)、d は剰余別の最大次数':O.complexity(fast,'nth');
  fast.prefixComplexity=ratio?'O((N+1)d + log MOD)':quasi?'O((N+1)(d+1))':O.complexity(fast,'prefix');
  fast.modulus=998244353;
 }
 const predictions=[];let extended=seq.slice();for(let i=1;fast&&i<=5;i++){
  const n=points.at(-1).n+i;try{let v;
   if(p)v=E.polyEval(p,n);else if(quasi)v=quasiValue(quasi,n);else if(ratio)v=ratioValue(ratio,n);
   else{let t=n-g.order,s=q(0);for(let j=0;j<g.order;j++)s=s.add(E.polyEval(g.p[j],t).mul(extended[t+j-start]));v=s.neg().div(E.polyEval(g.p[g.order],t));extended.push(v);}
   predictions.push({n,value:v});
  }catch{break;}
 }
 const sampleNotice=quasi?'周期 '+quasi.period+' の準多項式候補（未証明）。未使用の検算点が全剰余を覆い、全点で一致しました。未入力の添字での一致は保証しません。':
  proposed?'訓練点に合う準多項式は、末尾の検算点で全剰余を確認できないか、一致しませんでした。別の周期での再試行はしていません。':
  ratio?'既約化した有理関数の候補（未証明）。検算点で一致しました。新しい添字で分母が 0 なら未定義です。':
  ratioSearch.plan?'訓練点に合う有理関数は、末尾の検算点で一致しないか、分母が 0 でした。検算結果を使った再試行はしていません。':
  fast?'入力データに一致する未証明の候補です。未入力の点での一致は保証しません。':
  options.exactSearch&&!consecutive?'指定次数の漸化式探索には連続した添字が必要です。':'検算を通る候補がありません。データの追加や探索設定の変更を試してください。';
 return {mode:'samples',source:'User supplied input/output data ('+count+' samples)',samplePoints:points,seq,start,count,
  simple:p?E.simplify(ast(p)):null,steps:[],g,gf,fast,polynomial:p,predictions,
  structure:{type:'データからの推測',reason:count+'件中、'+train+'件を候補の決定に、残り'+holdout+'件を検算に使用。'+(consecutive?'連続添字のため漸化式も探索できます。':'飛び飛びの添字でも多項式・準多項式・有理関数を探索できます。')},
  differential:O.differentialEquation(g,seq,start),search:{maxOrder:orderCap,maxDegree:degreeCap,maxUnknowns,maxAttempts,attempts,ratioAttempts:ratioSearch.attempts,train,holdout,sampleRequirement:(orderCap+1)*(degreeCap+1)+orderCap+holdout+2},sampleNotice};
}
root.SigmaSamples={parse,analyze,parseValue:value};if(typeof module!=='undefined')module.exports=root.SigmaSamples;
})(typeof globalThis!=='undefined'?globalThis:this);

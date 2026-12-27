(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null),q=E.q;
const dimensions=[2,3], coordLimit=1000000, pointLimit=768, degreeLimit=6, unknownLimit=96;
const sizeLimit=1n<<16000n, integer=/^[+-]?\d+$/;
const label=/^(?:value|output|result|値|f|f\([^]*\)|a\([^]*\))$/i;
const variable=/^[A-Za-z][\w]{0,31}$/;
const reserved=new Set(['constructor','prototype','__proto__']);

// CSV and TSV can both have quoted cells. Find the delimiter before a
// comma inside a TSV output label such as f(x, y).
function columnSeparator(line){
 let quoted=false;
 for(let i=0;i<line.length;i++){
  const c=line[i];
  if(c==='"')quoted=!quoted;
  else if(!quoted&&c===',')return ',';
  else if(!quoted&&c==='\t'){
   let next=i+1;
   while(next<line.length&&/\s/.test(line[next]))next++;
   return line[next]===','?',':'\t'; // keep tolerating CSV padding
  }
 }
 return ',';
}
function split(line){
 const text=line.trim();
 if(!text.includes(',')&&!text.includes('"')){
  // Keep spreadsheet blanks positional; ordinary whitespace still separates numbers.
  const tsv=line.includes('\t')?line.split('\t').map(cell=>cell.trim()):null;
  return tsv?.some(cell=>!cell)?tsv:text.split(/\s+/);
 }
 const separator=columnSeparator(text),kind=separator===','?'CSV':'TSV',cells=[];
 if(separator===',')line=text;
 for(let i=0;i<=line.length;){
  if(i===line.length){cells.push('');break;}
  while(i<line.length&&line[i]!==separator&&/\s/.test(line[i]))i++;
  let value='';
  if(line[i]==='"'){
   ++i;let closed=false;
   while(i<line.length){
    if(line[i]!=='"')value+=line[i++];
    else if(line[i+1]==='"'){value+='"';i+=2;}
    else{++i;closed=true;break;}
   }
   if(!closed)throw Error(kind+' の引用符が閉じていません');
   while(i<line.length&&line[i]!==separator&&/\s/.test(line[i]))++i;
   if(i<line.length&&line[i]!==separator)throw Error(kind+' の列の区切りは'+(separator===','?'カンマ':'タブ')+'です');
  }else{
   const j=line.indexOf(separator,i),end=j<0?line.length:j;
   value=line.slice(i,end);i=end;
   if(value.includes('"'))throw Error(kind+' の引用符は列全体を囲んでください');
  }
  cells.push(value.trim());
  if(i===line.length)break;
  ++i;
 }
 return cells;
}

function parse(text,options={}){
 const dimension=Number(options.sampleDimensions??3);
 if(!dimensions.includes(dimension))throw Error('座標の次元は2または3を選んでください');
 if(typeof text!=='string'||text.length>500000)throw Error('データは50万文字までです');
 const S=root.SigmaSamples||(typeof require==='function'?require('./samples.js'):null);
 const points=[],seen=new Map(),sets=Array.from({length:dimension},()=>new Set());
 let variables=['x','y','z'].slice(0,dimension),first=true;
 for(const [i,line] of text.split(/\r?\n/).entries()){
  if(!line.trim())continue;
  try{
   const cells=split(line),expected=dimension+'個の座標と値の'+(dimension+1)+'列を入力してください';
   if(cells.some(x=>!x.length))throw Error('空欄があります。'+expected);
   if(cells.length!==dimension+1)throw Error(expected);
   const input=cells.slice(0,-1), value=cells.at(-1);
   const names=input.map(x=>x.toLowerCase());
   if(first&&input.every(x=>variable.test(x))&&label.test(value)){
    if(names.some(x=>reserved.has(x))||new Set(names).size!==dimension)throw Error('見出しの変数名は重複や予約名を避けてください');
    variables=names;first=false;continue;
   }
   first=false;
   if(points.length>=pointLimit)throw Error('データは768件までです');
   if(!input.every(x=>integer.test(x)))throw Error('座標は符号付き整数です。見出しを使う場合は最後の列を value にしてください');
   const coords=input.map(Number),key=coords.join(',');
   if(coords.some(x=>!Number.isInteger(x)||Math.abs(x)>coordLimit))throw Error('座標は−10^6〜10^6です');
   if(seen.has(key))throw Object.assign(Error('座標の組 ('+key+') が重複しています'),{relatedLine:seen.get(key)});
   let f;
   try{f=S.parseValue(value);}catch(err){throw Error(err.message.replace(/: [\s\S]*$/,''));}
   seen.set(key,i+1);
   for(let j=0;j<dimension;j++)sets[j].add(coords[j]);
   points.push({coords,value:f});
  }catch(err){throw Object.assign(Error((i+1)+'行目: '+err.message),{line:i+1,relatedLine:err.relatedLine});}
 }
 if(!points.length)throw Error('座標と値を1行以上入力してください');
 const axes=sets.map(s=>[...s].sort((a,b)=>a-b)),combinations=axes.reduce((n,a)=>n*a.length,1);
 return {variables,dimension,points,grid:{complete:points.length===combinations,axes,combinations}};
}

function monomials(D,caps){
 const out=[];
 function visit(left,axis,exponents){
  if(axis===caps.length){
   if(!left)out.push(exponents);
   return;
  }
  for(let i=Math.min(left,caps[axis]);i>=0;i--)visit(left-i,axis+1,[...exponents,i]);
 }
 for(let d=0;d<=D;d++)visit(d,0,[]);
 return out;
}
function rowsFor(points,exponents,D){
 return points.map(({coords})=>{
  const p=coords.map(x=>{
   const values=[1n],y=BigInt(x);
   for(let i=1;i<=D;i++)values.push(values[i-1]*y);
   return values;
  });
  return exponents.map(e=>e.reduce((z,i,j)=>z*p[j][i],1n));
 });
}
// Certify independence with a nonzero determinant in a small prime field.
// Failure in all three primes is not proof of dependence over Q; skip safely.
const primes=[1000003,1000033,999983];
function inverse(x,p){
 let pow=p-2,v=1;
 for(;pow;pow=Math.floor(pow/2)){
  if(pow%2)v=v*x%p;
  x=x*x%p;
 }
 return v;
}
function chooseRows(rows,indices,columns){
 for(const p of primes){
  const mod=BigInt(p), basis=Array(columns), pivots=[];
  for(const index of indices){
   const a=rows[index].slice(0,columns).map(x=>(Number(x%mod)+p)%p);
   for(let j=0;j<columns;j++){
    const x=a[j];
    if(!x)continue;
    const b=basis[j];
    if(!b){
     const inv=inverse(x,p);
     for(let k=j;k<columns;k++)a[k]=a[k]*inv%p;
     basis[j]=a;pivots.push(index);
     break;
    }
    for(let k=j;k<columns;k++)a[k]=(a[k]-(x*b[k])%p+p)%p;
   }
   if(pivots.length===columns)return pivots;
  }
 }
 return null;
}
// A small exact certificate for scattered samples. A nonzero polynomial
// H vanishing at all supplied coordinates makes F and F+H indistinguishable
// there, regardless of the reserved values. Modular rank is only a screen.
function coordinateAlias(rows,ordered,exponents,axes,first,limit){
 for(let m=first;m<=limit;++m){
  if(chooseRows(rows,ordered,m))continue;
  const coeffs=E.nullVector(rows.map(row=>row.slice(0,m)),m);
  if(!coeffs)continue;
  // E.nullVector returns a primitive integral vector. Check its entire
  // residual exactly so a modular rank deficiency alone proves nothing.
  const ints=coeffs.map(c=>c.a);
  if(!ints.some(Boolean)||coeffs.some(c=>c.b!==1n)||
   !rows.every(row=>ints.reduce((v,c,j)=>v+c*row[j],0n)===0n))continue;
  const degree=Math.max(...exponents.slice(0,m).map((e,i)=>ints[i]?e.reduce((a,b)=>a+b,0):0));
  const searchAxes=axes.map(xs=>{
   const values=xs.slice(0,degree+1),x=xs[0];
   for(let j=1;values.length<=degree&&j<=degree;++j)
    for(const n of [x-j,x+j])if(values.length<=degree&&Math.abs(n)<=coordLimit&&!values.includes(n))values.push(n);
   return values;
  });
  // A nonzero polynomial of total degree at most two cannot vanish on
  // a Cartesian product with degree+1 distinct points on every axis.
  function pick(axis,coords){
   if(axis<searchAxes.length){
    for(const x of searchAxes[axis]){
     const result=pick(axis+1,[...coords,x]);if(result)return result;
    }
    return null;
   }
   const value=ints.reduce((a,c,j)=>c?a+c*exponents[j].reduce((v,k,i)=>v*BigInt(coords[i])**BigInt(k),1n):a,0n);
   return value!==0n?coords:null;
  }
  const coords=pick(0,[]);
  if(coords)return {degree,coords};
 }
 return null;
}
function bounded(x){
 if(x>=sizeLimit||x<=-sizeLimit)throw RangeError('有理数計算が大きすぎます');
 return x;
}
// Bareiss elimination in Z on rank-certified sample rows, then back
// substitution over Q. Clearing row denominators is exact, as are the divisions.
function solve(rows,points,indices,m){
 const a=indices.map(i=>{
  const v=points[i].value;
  return [...rows[i].slice(0,m).map(x=>x*v.b),v.a];
 });
 let prev=1n;
 for(let j=0;j+1<m;j++){
  const i=a.findIndex((r,k)=>k>=j&&r[j]!==0n);
  if(i<0)throw Error('ランクの検算に失敗しました');
  if(i!==j)[a[j],a[i]]=[a[i],a[j]];
  const p=a[j][j];
  for(let r=j+1;r<m;r++){
   const x=a[r][j];
   for(let k=j+1;k<=m;k++)a[r][k]=bounded((p*a[r][k]-x*a[j][k])/prev);
   a[r][j]=0n;
  }
  prev=p;
 }
 const c=Array(m);
 for(let j=m-1;j>=0;j--){
  let s=q(a[j][m]);
  for(let k=j+1;k<m;k++)if(a[j][k])s=s.sub(c[k].mul(a[j][k]));
  c[j]=s.div(a[j][j]);bounded(c[j].a);bounded(c[j].b);
 }
 return c;
}
function agrees(rows,points,indices,c){
 for(const i of indices){
  let calc=q(0);
  for(let j=0;j<c.length;j++){
   if(rows[i][j]&&!c[j].zero())calc=calc.add(c[j].mul(rows[i][j]));
   bounded(calc.a);bounded(calc.b);
  }
  if(!calc.eq(points[i].value))return false;
 }
 return true;
}
const num=value=>({type:'num',value:q(value)}),bin=(op,left,right)=>({type:'bin',op,left,right});
function expr(terms){
 return terms.reduce((sum,t)=>{
  let item=null;
  for(const [name,k] of Object.entries(t.powers)){
   const x={type:'var',name}, factor=k===1?x:bin('^',x,num(k));
   item=item?bin('*',item,factor):factor;
  }
  const sign=t.coefficient.a<0n, magnitude=sign?t.coefficient.neg():t.coefficient;
  if(!item)item=num(magnitude);
  else if(!magnitude.eq(1))item=bin('*',num(magnitude),item);
  return sum?bin(sign?'-':'+',sum,item):sign?{type:'neg',x:item}:item;
 },null)||num(0);
}
function intOption(x,def,min,max){
 x=Number(x??def);
 return Number.isFinite(x)?Math.max(min,Math.min(max,Math.trunc(x))):def;
}
function searchLimits({maxDegree,maxUnknowns}={}){
 return {degreeMin:0,degreeMax:degreeLimit,unknownMin:1,unknownMax:unknownLimit,
  maxDegree:intOption(maxDegree,4,0,degreeLimit),maxUnknowns:intOption(maxUnknowns,unknownLimit,1,unknownLimit)};
}
function checked(v){bounded(v.a);bounded(v.b);return v;}
function primitiveFactor(coeffs){
 const gcd=(x,y)=>{if(x<0n)x=-x;if(y<0n)y=-y;while(y)[x,y]=[y,x%y];return x;};
 const den=coeffs.reduce((d,x)=>bounded(d/gcd(d,x.b)*x.b),1n);
 const ints=coeffs.map(x=>bounded(x.a*(den/x.b)));
 const unit=ints.reduce(gcd,0n)*(ints.at(-1)<0n?-1n:1n);
 return {factor:ints.map(x=>q(x/unit)),scale:new E.Q(unit,den)};
}
function factorValue(c,coords){
 return c.factors.reduce((v,p,i)=>checked(v.mul(checked(E.polyEval(p,coords[i])))),c.scale);
}
function checkFixedAxes(result,coords){
 for(const {axis,value} of result.fixedAxes??[]){
  if(BigInt(coords[axis])!==BigInt(value))
   throw Error('固定軸 '+result.variables[axis]+' は '+value+' の点だけ評価できます。');
 }
}
function evaluateCandidate(result,coords){
 const c=result.candidate;
 if(!c||!Array.isArray(coords)||coords.length!==result.variables.length)throw Error('候補と座標の列数を確認してください。');
 checkFixedAxes(result,coords);
 if(c.kind==='separable')return factorValue(c,coords);
 if(c.kind==='low-rank')return c.products.reduce((a,p)=>checked(a.add(factorValue(p,coords))),q(0));
 const env=Object.fromEntries(result.variables.map((v,i)=>[v,q(coords[i])]));
 return E.evaluate(result.simple,0,{steps:0},env);
}
function fitFactor(xs,values,maxDegree){
 const d=Math.min(maxDegree,xs.length-2),D=d+1;
 if(d<0)return null;
 const slice=values.map(value=>({value}));
 const rows=xs.map(x=>Array.from({length:D},(_,j)=>BigInt(x)**BigInt(j)));
 // The first d+1 distinct abscissae form an invertible Vandermonde matrix.
 const coeffs=solve(rows,slice,Array.from({length:D},(_,i)=>i),D);
 while(coeffs.length>1&&coeffs.at(-1).zero())coeffs.pop();
 return agrees(rows,slice,Array.from({length:xs.length},(_,i)=>i),coeffs)?primitiveFactor(coeffs):null;
}
// A point split can leave holes in the training grid. Index the observed
// arms of each cross using training coordinates only, then choose one pivot.
// A nonzero pivot gives the normalized factors by ratios on those arms.
function trainingCross(points,train,axes,maxDegree){
 const lineKey=(coords,axis)=>coords.filter((_,i)=>i!==axis).join(',');
 const lines=axes.map((xs,axis)=>{
  if(xs.length===1)return null;
  const map=new Map();
  for(const i of train){
   const {coords}=points[i],key=lineKey(coords,axis);
   if(!map.has(key))map.set(key,[]);
   map.get(key).push(coords[axis]);
  }
  // train is in lexicographic coordinate order, hence each arm is sorted.
  return map;
 });
 let best=null,score=0;
 for(const i of train){
  const pt=points[i];
  const arms=lines.map((map,axis)=>map?map.get(lineKey(pt.coords,axis)):axes[axis]);
  // Two polynomial coefficients require at least three samples: fitting
  // keeps one redundant on-axis point even before the independent holdout.
  if(arms.some((xs,axis)=>lines[axis]&&xs.length<3))continue;
  const size=arms.reduce((p,xs)=>p*Math.min(xs.length,maxDegree+2),1);
  if(size>score&&!pt.value.zero()){best={pt,arms};score=size;}
 }
 return best;
}
function fitSeparable(points,train,trainAxes,maxDegree,maxUnknowns,allowCross=false){
 const cross=allowCross?trainingCross(points,train,trainAxes,maxDegree):null;
 const pivot=allowCross?cross?.pt:train.map(i=>points[i]).find(pt=>!pt.value.zero());
 if(!pivot)return null;
 if(cross)trainAxes=cross.arms;
 const byCoords=new Map(train.map(i=>[points[i].coords.join(','),points[i].value]));
 const factors=[],degrees=[];
 let scale=pivot.value,unknowns=1;
 for(let axis=0;axis<trainAxes.length;axis++){
  const xs=trainAxes[axis],offset=pivot.coords.slice();
  // A fixed axis contributes a known factor of one, not a fitted
  // polynomial. The public evaluator still enforces the fixed coordinate.
  if(xs.length===1){degrees.push(0);factors.push([q(1)]);continue;}
  const slice=xs.map(x=>{offset[axis]=x;return checked(byCoords.get(offset.join(',')).div(pivot.value));});
  const v=fitFactor(xs,slice,maxDegree);if(!v)return null;
  degrees.push(v.factor.length-1);factors.push(v.factor);
  scale=checked(scale.mul(v.scale));
  unknowns+=v.factor.length;
  if(unknowns>maxUnknowns)return null;
 }
 if(degrees.filter(d=>d>0).length<2)return null;
 const candidate={kind:'separable',degree:degrees.reduce((a,b)=>a+b,0),degrees,factors,scale,proven:false};
 return train.every(i=>factorValue(candidate,points[i].coords).eq(points[i].value))?candidate:null;
}
// The residual rank decreases by exactly one per nonzero pivot: after
// subtracting column * row / pivot, the pivot row and column are zero and
// the remaining rectangle is the Schur complement. Rank <= 3 is certified
// by an exact zero residual. Row/column order is fixed by the input axes.
const lowRankCap=3, outputPrime=998244353n;
function pValuation(x){
 let a=x.a,b=x.b,v=0;
 while(a%outputPrime===0n){a/=outputPrime;v++;}
 while(b%outputPrime===0n){b/=outputPrime;v--;}
 return v;
}
function fitLowRank2(points,train,axes,maxDegree,maxUnknowns){
 const [xs,ys]=axes;
 const values=new Map(train.map(i=>[points[i].coords.join(','),points[i].value]));
 const residual=xs.map(x=>ys.map(y=>values.get(x+','+y))),products=[];
 let unknowns=0;
 for(;;){
  let row=-1,col=-1,best=Infinity;
  // Minimum p-adic valuation avoids introducing artificial divisions by
  // MOD into individually representable factors. Ties are lexicographic.
  for(let i=0;i<xs.length;i++)for(let j=0;j<ys.length;j++)if(!residual[i][j].zero()){
   const v=pValuation(residual[i][j]);if(v<best){row=i;col=j;best=v;}
  }
  if(row<0)break;
  if(products.length===lowRankCap)return null;
  const pivot=residual[row][col],left=residual.map(r=>r[col]);
  const right=residual[row].map(v=>checked(v.div(pivot)));
  const a=fitFactor(xs,left,maxDegree),b=fitFactor(ys,right,maxDegree);
  if(!a||!b)return null;
  unknowns+=a.factor.length+b.factor.length+1;if(unknowns>maxUnknowns)return null;
  products.push({scale:checked(a.scale.mul(b.scale)),factors:[a.factor,b.factor],degrees:[a.factor.length-1,b.factor.length-1]});
  for(let i=0;i<xs.length;i++)for(let j=0;j<ys.length;j++)
   residual[i][j]=checked(residual[i][j].sub(checked(left[i].mul(right[j]))));
 }
 if(products.length<2)return null;
 const rank=products.length,degrees=[0,1].map(axis=>Math.max(...products.map(p=>p.degrees[axis])));
 // Degree is an upper bound here: the leading terms of different products
 // can cancel even though the factor representation remains compact.
 const degree=Math.max(...products.map(p=>p.degrees[0]+p.degrees[1]));
 const candidate={kind:'low-rank',rank,products,degrees,degree,proven:false};
 const agreesAt=pt=>products.reduce((a,p)=>checked(a.add(factorValue(p,pt.coords))),q(0)).eq(pt.value);
 return train.every(i=>agreesAt(points[i]))?{candidate,agreesAt}:null;
}
function factorExpr(c,variables){
 const parts=c.factors.flatMap((p,i)=>p.length===1&&p[0].eq(1)?[]:[expr(p.flatMap((coefficient,k)=>coefficient.zero()?[]:[{
  coefficient,powers:k?{[variables[i]]:k}:{},
 }]))]);
 // A unit product is still a term in a low-rank sum.
 return parts.reduce((a,b)=>a?bin('*',a,b):b,c.scale.eq(1)?null:num(c.scale))??num(1);
}
function analyze(text,options={}){
 const {variables,dimension,points,grid}=parse(text,options),count=points.length;
 if(count<4)throw Error('候補の決定と独立検算には4件以上のデータが必要です');
 const {maxDegree,maxUnknowns}=searchLimits(options);
 let holdoutCount=Math.min(8,Math.max(2,Math.floor(count/4))),trainCount=count-holdoutCount;
 const caps=grid.complete?grid.axes.map(a=>Math.min(maxDegree,a.length-1)):variables.map(()=>maxDegree);
 const ordered=points.map((_,i)=>i).sort((i,j)=>{
  for(let k=0;k<dimension;k++)if(points[i].coords[k]!==points[j].coords[k])return points[i].coords[k]-points[j].coords[k];
  return 0;
 });
 // For a sufficiently large complete grid, freeze entire coordinate slices
 // BEFORE inspecting values. Both factored and dense fit use the same split,
 // so a failed factored holdout cannot be recycled into a dense fit.
 const varying=grid.axes.filter(xs=>xs.length>1),hasFixedAxis=varying.length<dimension;
 const sliceMode=grid.complete&&maxDegree>=1&&varying.length>=2&&varying.every(xs=>xs.length>=Math.max(4,maxDegree+2));
 let holdout=null,train=null;
 if(sliceMode){
  // The outer slice of a fixed axis would be the entire dataset.
  const extremes=grid.axes.map(xs=>xs.length>1?xs.at(-1):null);
  holdout=ordered.filter(i=>points[i].coords.some((x,k)=>x===extremes[k]));
  const check=new Set(holdout);
  train=ordered.filter(i=>!check.has(i));trainCount=train.length;holdoutCount=holdout.length;
 }
 let lowRankStatus='skipped';
 const scope=sliceMode?(hasFixedAxis?'変化する軸で最大の座標をもつ点をすべて検算専用にします。':'各軸で最大の座標をもつ面をすべて検算専用にします。'):
  grid.complete?'完全格子では各変数の次数を、その座標の異なる値の個数−1以下に制限します。':'格子の欠損や散在点を補わず、入力点だけを使います。';
 function result(candidate,reason,attempts,rankDegree,ambiguity=null,checkingHoldout=false){
  const holdoutStatus=reason==='holdout-match'?'matched':reason==='holdout-mismatch'?'mismatch':checkingHoldout?'interrupted':'not-run';
  const factored=candidate?.kind==='separable', lowRank=candidate?.kind==='low-rank',terms=candidate?.terms??null;
  const simple=factored?factorExpr(candidate,variables):lowRank?
   candidate.products.map(p=>factorExpr(p,variables)).reduce((a,b)=>bin('+',a,b)):terms?expr(terms):null;
  const separableHoldout=sliceMode?(hasFixedAxis?'変化する軸で取った未使用の検算点':'各軸の未使用の検算面'):'推定に使わなかった独立検算点';
  const notice=factored?'軸ごとの多項式の積が、'+separableHoldout+'を含む全点に一致しました。未証明の候補です。':
   lowRank?'ランク '+candidate.rank+' の積の和が、両軸の未使用の検算線を含む全点に一致しました。未証明の候補です。':
   candidate?'入力の全点に一致した未証明の候補です。未入力の座標での一致は保証しません。':
   ambiguity?'設定した次数上限の範囲で、推定点に合う次数 '+ambiguity.maxCandidateDegree+' 以下の異なる候補を、入力済みの座標では区別できません。C++ は生成しません。'+
    ' ('+ambiguity.coords.map((x,i)=>variables[i]+' = '+x).join(', ')+') の実測値を追加すると、一部の候補を区別できます。':
   reason==='holdout-mismatch'?'学習データに一致した候補は独立検算に不一致でした。候補は表示しません。':
   reason==='arithmetic-budget'?(holdoutStatus==='interrupted'?
    '厳密な有理数計算の上限に達し、独立検算を途中で中止しました。':
    '推定中に厳密な有理数計算の上限に達したため、独立検算には進んでいません。'):
   '推定用の点に一致し、係数を一意に決められる候補が見つからなかったため、独立検算には進んでいません。別の座標を追加するか、次数の設定を変更してください。';
  const split=trainCount+'件を推定用、別の'+holdoutCount+'件を検算用に分けました。';
  const checked=holdoutStatus==='matched'?'すべての検算点に厳密に一致しました。':
   holdoutStatus==='mismatch'?'独立検算で一致しない点がありました。':
   holdoutStatus==='interrupted'?'独立検算は計算上限に達して完了していません。':
   ambiguity?'候補を絞れないため、検算用の値は検算に使っていません。':
   '独立検算には進んでいません。';
  // A singleton axis was eliminated by the complete-grid degree cap.
  // The held-out values cannot distinguish F from F+(x-fixed) away from
  // this slice. Retain the inferred function only on observed fixed axes.
  const fixedAxes=candidate&&grid.complete?grid.axes.flatMap((xs,axis)=>xs.length===1?[{axis,value:xs[0]}]:[]):[];
  const fixedNote=fixedAxes.length?' 座標が1種類の軸（'+fixedAxes.map(({axis,value})=>variables[axis]+' = '+value).join('、')+'）は固定し、その外を推定しません。':'';
  return {mode:'samples-nd',source:'User supplied '+dimension+'D data ('+count+' samples)',variables,dimension,grid,fixedAxes,
   samplePoints:points,count,seq:points.map(p=>p.value),candidate,polynomialTerms:terms,simple,fast:null,g:null,gf:null,steps:[],predictions:[],
   structure:{type:factored?'変数ごとの積の推定':lowRank?'低ランクの積の和の推定':'多変数多項式の推定',reason:split+checked+scope},
   search:{train:trainCount,holdout:holdoutCount,holdoutRows:holdout.slice(),holdoutMode:sliceMode?'coordinate-slices':'point',holdoutStatus,lowRankStatus,maxDegree,maxUnknowns,attempts,rankDegree,reason,...(ambiguity?{coordinateAmbiguity:ambiguity}:{})},
   sampleNotice:notice+fixedNote};
 }
 if(sliceMode){
  let candidate,checkingHoldout=false;
  try{
   const trainingAxes=grid.axes.map(xs=>xs.length>1?xs.slice(0,-1):xs);
   candidate=fitSeparable(points,train,trainingAxes,maxDegree,maxUnknowns);
   if(candidate){
    checkingHoldout=true;
    if(!holdout.every(i=>factorValue(candidate,points[i].coords).eq(points[i].value)))return result(null,'holdout-mismatch',1,null);
    return result(candidate,'holdout-match',1,null);
   }
   if(dimension===2){
    lowRankStatus='arithmetic-budget'; // overwritten after exact work resolves
    const model=fitLowRank2(points,train,trainingAxes,maxDegree,maxUnknowns);
    lowRankStatus='no-match';
    if(model){
     checkingHoldout=true;
     lowRankStatus='arithmetic-budget';
     lowRankStatus=holdout.every(i=>model.agreesAt(points[i]))?'holdout-match':'holdout-mismatch';
     return result(lowRankStatus==='holdout-match'?model.candidate:null,lowRankStatus,1,null);
    }
   }
  }catch(err){
   if(!(err instanceof RangeError)&&!err.message.includes('大きすぎます'))throw err;
   if(checkingHoldout)return result(null,'arithmetic-budget',1,null,null,true);
   // A training-stage budget failure exposes no holdout values; the dense
   // representation may still be feasible under the same fixed split.
  }
 }
 const exps=monomials(maxDegree,caps).slice(0,Math.min(trainCount,maxUnknowns));
 const rows=rowsFor(points,exps,maxDegree),lengths=[];
 for(let d=0,last=0;d<=maxDegree;d++){
  const cols=monomials(d,caps).length;
  if(cols>exps.length)break;
  if(cols!==last)lengths.push({degree:d,cols});
  last=cols;
 }
 // Choose holdout using only coordinates, leaving rank-certified rows for
 // the largest supported model. No held-out values aid fit or degree choice.
 let largest=null, certified=null;
 const allowed=train||ordered;
 for(let i=lengths.length-1;i>=0;i--){
  largest=lengths[i];certified=chooseRows(rows,allowed,largest.cols);
  if(certified)break;
 }
 if(!sliceMode){
  const keep=new Set(certified),spare=ordered.filter(i=>!keep.has(i));
  holdout=Array.from({length:holdoutCount},(_,i)=>spare[Math.floor((i+0.5)*spare.length/holdoutCount)]);
  const check=new Set(holdout);
  train=ordered.filter(i=>!check.has(i));
 }
 // The model fit is capped by the training count, but a coordinate-only
 // ambiguity check can use every supplied coordinate, including holdout.
 // Only check whole degree spaces with at least as many rows as columns.
 let aliasExps=null;
 if(!grid.complete)for(let d=Math.min(maxDegree,2);d>=1;--d){
  const basis=monomials(d,caps);
  if(basis.length<=largest.cols)break;
  if(basis.length<=Math.min(count,maxUnknowns)){aliasExps=basis;break;}
 }
 let candidate=null,attempts=0,reason='fit-unavailable',checkingHoldout=false;
 try{
  for(const {degree,cols} of lengths){
   if(cols>largest.cols)break;
   const keys=chooseRows(rows,train,cols);
   if(!keys)continue;
   ++attempts;
   const c=solve(rows,points,keys,cols);
   if(!agrees(rows,points,train,c))continue;
   if(aliasExps){
    const aliasRows=aliasExps.length<=exps.length?rows:rowsFor(points,aliasExps,Math.min(maxDegree,2));
    const alias=coordinateAlias(aliasRows,ordered,aliasExps,grid.axes,largest.cols+1,aliasExps.length);
    if(alias)return result(null,'coordinate-ambiguous',attempts,largest.degree,{...alias,maxCandidateDegree:Math.max(degree,alias.degree)});
   }
   checkingHoldout=true;
   if(!agrees(rows,points,holdout,c)){reason='holdout-mismatch';break;}
   checkingHoldout=false;
   const terms=c.flatMap((coefficient,j)=>coefficient.zero()?[]:[{
    coefficient,powers:Object.fromEntries(exps[j].flatMap((k,i)=>k?[[variables[i],k]]:[]))
   }]);
   candidate={kind:'polynomial',degree,terms,proven:false};reason='holdout-match';
   break;
  }
  // Narrow complete rectangles/fixed-axis planes may not qualify for
  // slice holdout. Keep their existing point split and try the same
  // separable family only if no dense candidate fit the training rows.
  if(reason==='fit-unavailable'&&!sliceMode&&grid.complete&&maxDegree>=1&&
   varying.length===2&&varying.every(xs=>xs.length>=3)){
   ++attempts;
   const separable=fitSeparable(points,train,grid.axes,maxDegree,maxUnknowns,true);
   if(separable){
    checkingHoldout=true;
    if(holdout.every(i=>factorValue(separable,points[i].coords).eq(points[i].value))){
     candidate=separable;reason='holdout-match';
    }else reason='holdout-mismatch';
    checkingHoldout=false;
   }
  }
 }catch(err){
  if(!(err instanceof RangeError)&&!err.message.includes('大きすぎます'))throw err;
  reason='arithmetic-budget';
 }
 return result(candidate,reason,attempts,largest.degree,null,checkingHoldout);
}

root.SigmaSampleND={parse,analyze,evaluateCandidate,checkFixedAxes,searchLimits};
if(typeof module!=='undefined')module.exports=root.SigmaSampleND;
})(typeof globalThis!=='undefined'?globalThis:this);

(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null),q=E.q;
const dimensions=[2,3], coordLimit=1000000, pointLimit=768, degreeLimit=6;
const sizeLimit=1n<<16000n, integer=/^[+-]?\d+$/;
const label=/^(?:value|output|result|値|f|f\([^]*\)|a\([^]*\))$/i;
const variable=/^[A-Za-z][\w]{0,31}$/;
const reserved=new Set(['constructor','prototype','__proto__']);

// Line-based CSV (including quoted cells) or whitespace-separated fields.
// Do not coalesce comma separators: an empty column must be reported.
function split(line){
 if(!line.includes(',')&&!line.includes('"'))return line.trim().split(/\s+/);
 const cells=[];
 for(let i=0;i<=line.length;){
  if(i===line.length){cells.push('');break;}
  while(i<line.length&&/\s/.test(line[i]))i++;
  let value='';
  if(line[i]==='"'){
   ++i;let closed=false;
   while(i<line.length){
    if(line[i]!=='"')value+=line[i++];
    else if(line[i+1]==='"'){value+='"';i+=2;}
    else{++i;closed=true;break;}
   }
   if(!closed)throw Error('CSV の引用符が閉じていません');
   while(i<line.length&&/\s/.test(line[i]))++i;
   if(i<line.length&&line[i]!==',')throw Error('CSV の列の区切りはカンマです');
  }else{
   const j=line.indexOf(',',i),end=j<0?line.length:j;
   value=line.slice(i,end);i=end;
   if(value.includes('"'))throw Error('CSV の引用符は列全体を囲んでください');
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
 const points=[],seen=new Set(),sets=Array.from({length:dimension},()=>new Set());
 let variables=['x','y','z'].slice(0,dimension),first=true;
 for(const [i,line] of text.split(/\r?\n/).entries()){
  if(!line.trim())continue;
  try{
   const cells=split(line.trim());
   if(cells.length!==dimension+1||cells.some(x=>!x.length))throw Error(dimension+'個の座標と値の'+(dimension+1)+'列を入力してください');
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
   if(seen.has(key))throw Error('座標の組 ('+key+') が重複しています');
   let f;
   try{f=S.parseValue(value);}catch(err){throw Error(err.message.replace(/: [\s\S]*$/,''));}
   seen.add(key);
   for(let j=0;j<dimension;j++)sets[j].add(coords[j]);
   points.push({coords,value:f});
  }catch(err){throw Error((i+1)+'行目: '+err.message);}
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
function analyze(text,options={}){
 const {variables,dimension,points,grid}=parse(text,options),count=points.length;
 if(count<4)throw Error('候補の決定と独立検算には4件以上のデータが必要です');
 const maxDegree=intOption(options.maxDegree,4,0,degreeLimit);
 const maxUnknowns=intOption(options.maxUnknowns,96,1,96);
 const holdoutCount=Math.min(8,Math.max(2,Math.floor(count/4))),trainCount=count-holdoutCount;
 const caps=grid.complete?grid.axes.map(a=>Math.min(maxDegree,a.length-1)):variables.map(()=>maxDegree);
 const ordered=points.map((_,i)=>i).sort((i,j)=>{
  for(let k=0;k<dimension;k++)if(points[i].coords[k]!==points[j].coords[k])return points[i].coords[k]-points[j].coords[k];
  return 0;
 });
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
 for(let i=lengths.length-1;i>=0;i--){
  largest=lengths[i];certified=chooseRows(rows,ordered,largest.cols);
  if(certified)break;
 }
 const keep=new Set(certified),spare=ordered.filter(i=>!keep.has(i));
 const holdout=Array.from({length:holdoutCount},(_,i)=>spare[Math.floor((i+0.5)*spare.length/holdoutCount)]),check=new Set(holdout);
 const train=ordered.filter(i=>!check.has(i));
 let candidate=null,attempts=0,reason='fit-unavailable';
 try{
  for(const {degree,cols} of lengths){
   if(cols>largest.cols)break;
   const keys=chooseRows(rows,train,cols);
   if(!keys)continue;
   ++attempts;
   const c=solve(rows,points,keys,cols);
   if(!agrees(rows,points,train,c))continue;
   if(!agrees(rows,points,holdout,c)){reason='holdout-mismatch';break;}
   const terms=c.flatMap((coefficient,j)=>coefficient.zero()?[]:[{
    coefficient,powers:Object.fromEntries(exps[j].flatMap((k,i)=>k?[[variables[i],k]]:[]))
   }]);
   candidate={kind:'polynomial',degree,terms,proven:false};reason='holdout-match';
   break;
  }
 }catch(err){
  if(!(err instanceof RangeError)&&!err.message.includes('大きすぎます'))throw err;
  reason='arithmetic-budget';
 }
 const polynomialTerms=candidate?.terms??null, simple=candidate?expr(polynomialTerms):null;
 const scope=grid.complete?'完全格子では各変数の次数を、その座標の異なる値の個数−1以下に制限します。':'格子の欠損や散在点を補わず、入力点だけを使います。';
 const notice=candidate?'入力の全点に一致した未証明の候補です。未入力の座標での一致は保証しません。':
  reason==='holdout-mismatch'?'学習データに一致した最小次数の候補は独立検算に不一致でした。候補は表示しません。':
  reason==='arithmetic-budget'?'厳密な有理数計算の上限を超えたため、推定を中止しました。':
  '学習点に一致し、係数を一意に決められる候補がありません。独立な座標の追加や次数設定を試してください。';
 return {mode:'samples-nd',source:'User supplied '+dimension+'D data ('+count+' samples)',variables,dimension,grid,
  samplePoints:points,count,seq:points.map(p=>p.value),candidate,polynomialTerms,simple,fast:null,g:null,gf:null,steps:[],predictions:[],
  structure:{type:'多変数多項式の推定',reason:trainCount+'件で候補を決め、別の'+holdoutCount+'件で厳密検算。'+scope},
  search:{train:trainCount,holdout:holdoutCount,holdoutRows:holdout,maxDegree,maxUnknowns,attempts,rankDegree:largest.degree,reason},
  sampleNotice:notice};
}

root.SigmaSampleND={parse,analyze};
if(typeof module!=='undefined')module.exports=root.SigmaSampleND;
})(typeof globalThis!=='undefined'?globalThis:this);

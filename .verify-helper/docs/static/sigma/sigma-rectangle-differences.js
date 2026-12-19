(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const q=E.q,ID='rectangle-difference-kernel',LIMIT=1000000000000n,COEFF=1000000000n,MOD=998244353n,MAX=6;
const abs=x=>x<0n?-x:x;
const min=(a,b)=>a<b?a:b,max=(a,b)=>a>b?a:b;
const isSum=a=>a.type==='call'&&a.name==='sum';
const isNumber=a=>a.type==='num'?a.value:a.type==='neg'&&a.x.type==='num'?a.x.value.neg():null;
function endpoint(a){
 if(a.type==='num')return a.value.b===1n&&abs(a.value.a)<=LIMIT;
 if(a.type==='var')return true;
 if(a.type==='neg')return endpoint(a.x);
 if(a.type==='bin')return ['+','-','*'].includes(a.op)&&endpoint(a.left)&&endpoint(a.right);
 return a.type==='call'&&['min','max'].includes(a.name)&&a.args.length===2&&a.args.every(endpoint);
}
function endValue(a,env){
 if(a.type==='num')return a.value.a;
 if(a.type==='var')return BigInt(env[a.name]);
 if(a.type==='neg')return -endValue(a.x,env);
 if(a.type==='call')return (a.name==='min'?min:max)(...a.args.map(x=>endValue(x,env)));
 const l=endValue(a.left,env),r=endValue(a.right,env),z=a.op==='+'?l+r:a.op==='-'?l-r:l*r;
 if(abs(z)>LIMIT)throw Error('端点式の途中値と最終値の絶対値は10^12以下が必要です');
 return z;
}
const floorDiv=(a,b)=>a/b-(a%b!==0n&&((a<0n)!==(b<0n))?1n:0n);
function fixedCuts(lines,pairs){
 if(lines.some(row=>row.slice(3).some(x=>x!==0n)))return null;
 const cuts=new Set([-2n*LIMIT]);
 for(const [i,j] of pairs){
  const [x,a]=lines[i],[y,b]=lines[j];
  const t=floorDiv(y-x,a-b)+1n;
  if(t > -2n*LIMIT&&t<=2n*LIMIT)cuts.add(t);
 }
 // Keep the generated coefficient table small; larger cases retain the
 // general splitter even when the score happens to be fixed.
 return cuts.size<=16?[...cuts].sort((a,b)=>a<b?-1:a>b?1:0):null;
}
// Translation covariance certificate: score(i+t,j+t)=score(i,j)+shift*t.
// A selector may choose between integer-affine piece candidates only if
// both arguments have equal shift, so comparing at j=0 is exact.
function match(ast){
 if(!isSum(ast)||!isSum(ast.args[0]))return null;
 const [inner,i,A,B]=ast.args,[body,j,C,D]=inner.args;
 const vars=E.freeVariables(ast);
 if(vars.length>8||i.name===j.name||vars.includes(i.name)||vars.includes(j.name)||![A,B,C,D].every(a=>endpoint(a)&&E.freeVariables(a).every(x=>vars.includes(x))))return null;
 const lines=[],byLine=new Map(),pairs=new Map();
 const basis=[i.name,j.name,...vars];
 let budget=128,selected=false;
 const stop=()=>{throw RangeError('outside certified difference kernel');};
 function intern(v){
  if(v.some(x=>abs(x)>COEFF))stop();
  const key=v.join(',');
  if(byLine.has(key))return byLine.get(key);
  if(lines.length>=64)stop();
  byLine.set(key,lines.length);lines.push(v);return lines.length-1;
 }
 function info(node,shift,degree,candidates=null){
  if(degree>MAX)stop();
  return {node,shift,degree,candidates};
 }
 const atom=c=>{
  const vector=Array(3+vars.length).fill(0n);
  vector[0]=c;return vector;
 };
 function plain(v){const at=intern(v);return info({op:'line',at},v[1]+v[2],v[1]?1:0,[at]);}
 function constant(v){return v.b===1n?plain(atom(v.a)):info({op:'const',value:v},0n,0);}
 function unique(values){const result=[...new Set(values)];if(result.length>24)stop();return result;}
 function lineConstant(x){
  if(x.node.op!=='line')return null;
  const row=lines[x.node.at];
  return row.slice(1).some(v=>v!==0n)?null:row[0];
 }
 function multiply(x,scalar){
  if(scalar===0n)return plain(atom(0n));
  if(scalar===1n)return x;
  if(x.node.op==='line')return plain(lines[x.node.at].map(v=>v*scalar));
  const candidates=x.candidates?.map(i=>intern(lines[i].map(v=>v*scalar)));
  const node=scalar===-1n?{op:'neg',x:x.node}:{op:'*',x:plain(atom(scalar)).node,y:x.node};
  return info(node,x.shift*scalar,x.degree,candidates?unique(candidates):null);
 }
 function cross(ix,iy){
  let a=Math.min(ix,iy),b=Math.max(ix,iy);
  if(a===b||lines[a][1]===lines[b][1])return;
  pairs.set(a+':'+b,[a,b]);if(pairs.size>96)stop();
 }
 function go(a){
  if(--budget<0)stop();
  if(a.type==='num'){
   if(a.value.b%MOD===0n)stop();
   return constant(a.value);
  }
  if(a.type==='var'){
   const pos=basis.indexOf(a.name);
   if(pos<0)stop();
   const v=atom(0n);v[pos+1]=1n;return plain(v);
  }
  if(a.type==='neg')return multiply(go(a.x),-1n);
  if(a.type==='call'){
   if(!['min','max','abs'].includes(a.name)||a.args.length!==(a.name==='abs'?1:2))stop();
   const x=go(a.args[0]);
   if(!x.candidates)stop();
   selected=true;
   if(a.name==='abs'&&a.args.length===1){
    if(x.shift)stop();
    const z=intern(atom(0n));
    for(const i of x.candidates)cross(i,z);
    return info({op:'abs',x:x.node},0n,x.degree,unique([...x.candidates,...x.candidates.map(i=>intern(lines[i].map(v=>-v)))]));
   }
   if(!['min','max'].includes(a.name)||a.args.length!==2)stop();
   const y=go(a.args[1]);
   if(!y.candidates||x.shift!==y.shift)stop();
   for(const i of x.candidates)for(const j of y.candidates)cross(i,j);
   return info({op:a.name,x:x.node,y:y.node},x.shift,Math.max(x.degree,y.degree),unique([...x.candidates,...y.candidates]));
  }
  if(a.type!=='bin')stop();
  const x=go(a.left);
  if(a.op==='^'){
   const power=isNumber(a.right);
   if(!power||power.b!==1n||power.a<0n||power.a>BigInt(MAX))stop();
   const n=Number(power.a);
   if(!n)return plain(atom(1n));
   if(n===1)return x;
   if(x.shift)stop();
   return info({op:'pow',x:x.node,n},0n,x.degree*n);
  }
  if(a.op==='/'){
   const divisor=isNumber(a.right);
   if(!divisor||divisor.a%MOD===0n||divisor.b%MOD===0n||x.shift)stop();
   return info({op:'*',x:x.node,y:{op:'const',value:q(1).div(divisor)}},0n,x.degree);
  }
  const y=go(a.right);
  if(a.op==='*'){
   const ax=lineConstant(x),ay=lineConstant(y);
   if(ax!==null)return multiply(y,ax);
   if(ay!==null)return multiply(x,ay);
   if(x.shift||y.shift)stop();
   return info({op:'*',x:x.node,y:y.node},0n,x.degree+y.degree);
  }
  if(!['+','-'].includes(a.op))stop();
  const sign=a.op==='+'?1n:-1n;
  const add=(u,v)=>u.map((a,k)=>a+sign*v[k]);
  if(x.node.op==='line'&&y.node.op==='line')return plain(add(lines[x.node.at],lines[y.node.at]));
  const candidates=x.candidates&&y.candidates?unique(x.candidates.flatMap(i=>y.candidates.map(j=>intern(add(lines[i],lines[j]))))):null;
  return info({op:a.op,x:x.node,y:y.node},x.shift+sign*y.shift,Math.max(x.degree,y.degree),candidates);
 }
 try{
  const result=go(body);
  if(!selected||result.shift!==0n)return null;
  const crossings=[...pairs.values()],fixed=fixedCuts(lines,crossings);
  return {id:ID,name:fixed?'区間どうしの二重和 → 固定得点の二階累積':'区間どうしの二重和 → 差ごとの組数',
   cost:fixed?'生成 C++ は1クエリ O(d+log(B+2))。d は得点の次数、B は固定の区分境界数。差が W≤8 種類なら O(WS) の直接計算（S は式の長さ）。':'1クエリ O(B log(B+2) + (B+1)(d+2)(S+d))。B は交点対の数、S は式の長さ、d は区分ごとの得点の次数。区間幅には依存しない。',
   condition:'独立な整数閉区間 [Lᵢ,Rᵢ]×[Lⱼ,Rⱼ]。得点は i,j を同時に平行移動しても不変。min・max・abs の各枝は区分的な整数一次式（係数の絶対値≤10⁹）、得点の差に関する次数≤6、8座標まで。端点式の途中値の絶対値≤10¹²。空区間は0。C++ は法998244353。',
   derivation:'d=i−j ごとに、j が [Lⱼ,Rⱼ] と [Lᵢ−d,Rᵢ−d] の共通部分にある組を数える。'+(fixed?'固定得点の C++ は二階差分が得点になる累積関数を先に構成し、四隅の値を足し引きする。':'共通部分の長さと得点はどちらも区分的な多項式になるので、分岐境界だけで切って差分を足す。'),
   definition:'組数は min(Rⱼ,Rᵢ−d)−max(Lⱼ,Lᵢ−d)+1。d の範囲は [Lᵢ−Rⱼ,Rᵢ−Lⱼ]。',
   endpoints:[A,B,C,D],degree:result.degree+1,expr:result.node,vars,lines,pairs:crossings,proven:true};
 }catch(e){if(e instanceof RangeError)return null;throw e;}
}
function piece(a,lines,k){
 if(a.op==='line')return lines[a.at][0]+lines[a.at][1]*k;
 const x=piece(a.x,lines,k);
 if(a.op==='neg')return -x;
 if(a.op==='abs')return abs(x);
 const y=piece(a.y,lines,k);
 return a.op==='min'?min(x,y):a.op==='max'?max(x,y):a.op==='+'?x+y:a.op==='-'?x-y:x*y;
}
function value(a,lines,k){
 if(a.op==='const')return a.value;
 if(['line','min','max','abs'].includes(a.op))return q(piece(a,lines,k));
 const x=value(a.x,lines,k);
 if(a.op==='neg')return x.neg();
 if(a.op==='pow'){let z=q(1);for(let i=0;i<a.n;++i)z=z.mul(x);return z;}
 const y=value(a.y,lines,k);
 return a.op==='+'?x.add(y):a.op==='-'?x.sub(y):x.mul(y);
}
function evaluate(p,env){
 const [A,B,C,D]=p.endpoints.map(x=>endValue(x,env));
 if(A>B||C>D)return q(0);
 const lines=p.lines.map(row=>[p.vars.reduce((s,x,i)=>s+row[i+3]*BigInt(env[x]),row[0]),row[1]]);
 const lo=A-D,hi=B-C+1n,cuts=[lo,hi];
 const insert=t=>{if(lo<t&&t<hi)cuts.push(t);};
 insert(A-C+1n);insert(B-D+1n);
 if(hi-lo>BigInt(p.degree+1))for(const [i,j] of p.pairs){
  const [x,a]=lines[i],[y,b]=lines[j];
  insert(floorDiv(y-x,a-b)+1n);
 }
 cuts.sort((a,b)=>a<b?-1:a>b?1:0);
 const cell=d=>value(p.expr,lines,d).mul(min(D,B-d)-max(C,A-d)+1n);
 let answer=q(0);
 for(let i=1;i<cuts.length;++i){
  const l=cuts[i-1],w=cuts[i]-l;
  if(w<=BigInt(p.degree+1)){
   for(let j=0n;j<w;++j)answer=answer.add(cell(l+j));
   continue;
  }
  const delta=Array.from({length:p.degree+1},(_,j)=>cell(l+BigInt(j)));
  let choose=1n;
  for(let j=0;j<=p.degree;++j){
   choose=choose*(w-BigInt(j))/BigInt(j+1);answer=answer.add(delta[0].mul(choose));
   for(let k=0;k<p.degree-j;++k)delta[k]=delta[k+1].sub(delta[k]);
  }
 }
 return answer;
}
function primitiveRows(p,cuts,lit){
 const degree=p.degree-1,rows=[];
 const mod=x=>(x%MOD+MOD)%MOD;
 let prefix=0n,slope=0n;
 for(const [i,l] of cuts.entries()){
  const width=i+1<cuts.length?cuts[i+1]-l:null;
  const count=width!==null&&width<BigInt(degree+1)?Number(width):degree+1;
  const delta=Array.from({length:count},(_,j)=>BigInt(lit(value(p.expr,p.lines,l+BigInt(j)))));
  const coefs=Array(degree+1).fill(0n);
  for(let j=0;j<count;++j){
   coefs[j]=delta[0];
   for(let k=0;k+1<count-j;++k)delta[k]=mod(delta[k+1]-delta[k]);
  }
  rows.push([prefix,slope,...coefs]);
  if(width===null)break;
  // Match H and ΔH at the next piece. Δ C(x,k)=C(x,k-1).
  let one=1n,nextPrefix=prefix+slope*width,nextSlope=slope;
  for(let j=0;j<count;++j){
   one=one*(width-BigInt(j))/BigInt(j+1);
   nextSlope+=coefs[j]*one;
   nextPrefix+=coefs[j]*(one*(width-BigInt(j+1))/BigInt(j+2));
  }
  prefix=mod(nextPrefix);slope=mod(nextSlope);
 }
 return rows;
}
function cpp(p,{field,integer,bindings,lit}){
 const d=p.degree;
 function emitPiece(a){
  if(a.op==='line')return 'rd_line('+a.at+',k)';
  const x=emitPiece(a.x);
  if(a.op==='neg')return '(-'+x+')';
  if(a.op==='abs')return 'rd_abs('+x+')';
  const y=emitPiece(a.y);
  return ['min','max'].includes(a.op)?a.op+'('+x+','+y+')':'('+x+a.op+y+')';
 }
 function emitValue(a){
  if(a.op==='const')return 'mint('+lit(a.value)+')';
  if(['line','min','max','abs'].includes(a.op))return 'mint(static_cast<long long>('+emitPiece(a)+'%MOD))';
  const x=emitValue(a.x);
  if(a.op==='neg')return '(-'+x+')';
  if(a.op==='pow')return '('+x+').pow('+a.n+')';
  return '('+x+a.op+emitValue(a.y)+')';
 }
 const row=v=>'__int128('+v[0]+'LL)'+p.vars.map((x,i)=>v[i+3]===0n?'':'+__int128('+v[i+3]+'LL)*'+field(x)).join('');
 const defs='__int128 rd_abs(__int128 x){return x<0?-x:x;}\n';
 const bound=p.endpoints.map((x,i)=>['A','B','C','D'][i]+'=checked_signed('+integer(x)+')').join(',');
 const fixed=fixedCuts(p.lines,p.pairs);
 if(fixed){
  const rows=primitiveRows(p,fixed,lit);
  const primitive=String.raw`
// H(x+2)-2*H(x+1)+H(x) is the fixed score at difference x.
mint rd_fixed_primitive(long long t){
 constexpr long long cuts[]={${fixed.map(x=>x+'LL').join(',')}};
 constexpr int coefficients[][${d+2}]={${rows.map(x=>'{'+x.join(',')+'}').join(',')}};
 constexpr int inverse[]={${Array.from({length:d},(_,i)=>lit(q(1).div(i+2))).join(',')}};
 const int i=int(upper_bound(cuts,cuts+${fixed.length},t)-cuts)-1;
 const long long n=t-cuts[i];const auto& coef=coefficients[i];
 mint choose=n,answer=mint(coef[0])+mint(coef[1])*choose;
 for(int j=0;j<${d};++j){
  choose*=mint(n-j-1)*mint(inverse[j]);
  answer+=choose*mint(coef[j+2]);
 }
 return answer;
}
`;
  const body=String.raw`
for(const auto& q:qs){
 ${bindings}
 const long long ${bound};
 if(A>B||C>D)continue;
 const long long lo=A-D,hi=B-C+1;
 if(hi-lo<=8){
  constexpr long long slopes[]={${p.lines.map(v=>v[1]+'LL').join(',')}};
  constexpr long long offsets[]={${p.lines.map(v=>v[0]+'LL').join(',')}};
  const auto rd_line=[&](int i,long long k){return __int128(offsets[i])+__int128(slopes[i])*k;};
  mint val=0;
  for(long long k=lo;k<hi;++k)val+=(${emitValue(p.expr)})*mint(min(D,B-k)-max(C,A-k)+1);
  answer[q.id]=val;
 }else{
  answer[q.id]=rd_fixed_primitive(hi+1)-rd_fixed_primitive(A-C+1)
                 -rd_fixed_primitive(B-D+1)+rd_fixed_primitive(lo);
 }
}
`;
  return {defs:defs+primitive,body};
 }
 const body=String.raw`
for(const auto& q:qs){
 ${bindings}
 const long long ${bound};
 if(A>B||C>D)continue;
 constexpr long long slopes[]={${p.lines.map(v=>v[1]+'LL').join(',')}};
 const __int128 intercepts[]={${p.lines.map(row).join(',')}};
 const auto rd_line=[&](int i,long long k){return intercepts[i]+__int128(slopes[i])*k;};
 const long long lo=A-D,hi=B-C+1;
 const auto cell=[&](long long k){return ${emitValue(p.expr)}*mint(min(D,B-k)-max(C,A-k)+1);};
 mint answer_sum=0;
 if(hi-lo<=${d+1}){
  for(long long k=lo;k<hi;++k)answer_sum+=cell(k);
  answer[q.id]=answer_sum;
  continue;
 }
 long long cuts[${4+p.pairs.length}]={lo,hi};
 int used=2;
 const auto insert=[&](__int128 x){if(lo<x&&x<hi)cuts[used++]=static_cast<long long>(x);};
 insert(A-C+1);insert(B-D+1);
 ${p.pairs.length?String.raw`constexpr int pairs[][2]={${p.pairs.map(([a,b])=>'{'+a+','+b+'}').join(',')}};
 for(const auto& pair:pairs){
  const __int128 x=intercepts[pair[1]]-intercepts[pair[0]],y=slopes[pair[0]]-slopes[pair[1]];
  insert(x/y-(x%y!=0&&((x<0)!=(y<0)))+1);
 }`:''}
 sort(cuts,cuts+used);
 constexpr int inverse[]={${Array.from({length:d+1},(_,i)=>lit(new E.Q(1,i+1))).join(',')}};
 for(int i=1;i<used;++i){
  const long long l=cuts[i-1],w=cuts[i]-l;
  if(w<=${d+1}){for(long long k=l;k<cuts[i];++k)answer_sum+=cell(k);continue;}
  mint delta[${d+1}];
  for(int j=0;j<=${d};++j)delta[j]=cell(l+j);
  mint c=1;
  for(int j=0;j<=${d};++j){
   c*=mint(w-j)*mint(inverse[j]);answer_sum+=delta[0]*c;
   for(int k=0;k<${d}-j;++k)delta[k]=delta[k+1]-delta[k];
  }
 }
 answer[q.id]=answer_sum;
}
`;
 return {defs,body};
}
root.SigmaRectangleDifferences={match,evaluate,cpp};
if(typeof module!=='undefined')module.exports=root.SigmaRectangleDifferences;
})(typeof globalThis!=='undefined'?globalThis:this);

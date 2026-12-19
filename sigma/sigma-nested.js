(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const O=root.SigmaOptimize||(typeof require==='function'?require('./optimize.js'):null);
const q=E.q,MOD=998244353n,LIMIT=1000000000000n,MAX_VARS=4,MAX_WEIGHT_DEGREE=12;
const num=x=>({type:'num',value:q(x)}),v=name=>({type:'var',name});
const bin=(op,left,right)=>({type:'bin',op,left,right});
const sum=(body,index,lo,hi)=>({type:'call',name:'sum',args:[body,v(index),lo,hi]});
const isSum=a=>a.type==='call'&&a.name==='sum';
const abs=x=>x<0n?-x:x;
function endpointShape(a){
 return a.type==='var'||a.type==='num'&&a.value.b===1n||a.type==='neg'&&endpointShape(a.x)||
 a.type==='bin'&&['+','-','*'].includes(a.op)&&endpointShape(a.left)&&endpointShape(a.right);
}
function weightShape(a){
 if(a.type==='var'||a.type==='num')return true;
 if(a.type==='neg')return weightShape(a.x);
 if(a.type!=='bin'||!weightShape(a.left))return false;
 if(a.op==='/')return weightShape(a.right)&&E.freeVariables(a.right).length===0;
 if(a.op==='^')return a.right.type==='num'&&a.right.value.b===1n&&a.right.value.a>=0n&&a.right.value.a<=12n;
 return ['+','-','*'].includes(a.op)&&weightShape(a.right);
}
function affine(a,vars,outer){
 if(!endpointShape(a))return null;
 const terms=O.multivariate(a,outer===null?vars:[...vars,outer]);if(!terms)return null;
 let c=0n,s=0n,coeff=[];
 for(const {powers,coefficient} of terms){
  if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
  const names=Object.keys(powers);if(!names.length){c=coefficient.a;continue;}
  const [name]=names;if(names.length!==1||powers[name]!==1)return null;
  if(name===outer)s=coefficient.a;
  else if(vars.includes(name))coeff.push([name,coefficient.a]);
  else return null;
 }
 return {c,s,coeff};
}
function balanced(a,l=0,r=a.length){
 if(l===r)return num(0);if(l+1===r)return a[l];const mid=l+Math.floor((r-l)/2);
 return bin('+',balanced(a,l,mid),balanced(a,mid,r));
}
function termsExpr(terms,index,value){
 return balanced(terms.map(({powers,coefficient})=>{
  let a=num(coefficient);
  for(const [name,k] of Object.entries(powers)){
   const factor=name===index?value:v(name);a=bin('*',a,k===1?factor:bin('^',factor,num(k)));
  }
  return a;
 }));
}
// If F(t+1)-F(t)=P(t), the polynomial identity holds also for negative
// integer t. Only the closed signed interval must be clipped before F is used.
function match(ast){
 if(!isSum(ast)||!isSum(ast.args[0]))return null;
 const [inside,i,lo,hi]=ast.args,[body,j,L,H]=inside.args;
 const vars=E.freeVariables(ast);if(vars.length>MAX_VARS||i.name===j.name||vars.includes(i.name)||vars.includes(j.name))return null;
 if(!weightShape(body))return null;
 const endpoints=[affine(lo,vars,null),affine(hi,vars,null),affine(L,vars,i.name),affine(H,vars,i.name)];
 if(endpoints.some(x=>!x))return null;
 const domain=[...vars,i.name,j.name],weight=O.multivariate(body,domain);
 if(!weight||weight.some(t=>Object.values(t.powers).reduce((a,b)=>a+b,0)>MAX_WEIGHT_DEGREE))return null;
 let pivot='_nested_limit';while(domain.includes(pivot))pivot+='_';
 // Use a fresh nonnegative symbolic number of terms to construct each
 // antidifference with the existing exact polynomial engine. Use the already
 // expanded weight so portable C++ never executes the original syntax.
 const inner=O.multivariate(sum(termsExpr(weight),j.name,num(0),bin('-',v(pivot),num(1))),[...vars,i.name,pivot]);
 if(!inner)return null;
 const difference=bin('-',termsExpr(inner,pivot,bin('+',H,num(1))),termsExpr(inner,pivot,L));
 const terms=O.multivariate(sum(difference,i.name,num(0),bin('-',v(pivot),num(1))),[...vars,pivot]);
 if(!terms||terms.some(t=>t.coefficient.b%MOD===0n))return null;
 return {
  id:'nested-affine-clip',name:'二重和の空区間を除く → 多項式の原始差分',
  cost:'1 クエリ O(D + TD log(d+2)) 回の算術演算。T は変換後の単項式数、D は座標数＋1、d は最大指数。端点の大きさ・項数には依存しない。',
  condition:'二重の閉区間和。添字が異なり、端点は整数アフィン式、内側は有理係数多項式（次数 ≤12、展開上限あり）。座標は 0〜10¹²、端点係数の絶対値は 10¹² 以下。負の添字も可。C++ は法 998244353。',
  derivation:'内側の上端 H(i) と下端 L(i) に対し、H(i)−L(i)=s·i+t。H(i)≥L(i) を満たす外側の区間だけを残し、内外の原始差分を順に適用する。'+
   (terms.filter(t=>t.powers[pivot]).length>=8?' 生成 C++ は外側の両端で係数を共有し、Horner 法で評価する。':''),
  definition:'ΔF(j)=P(i,j)、ΔG(i)=F(H(i)+1)−F(L(i))。切り詰め後の外側区間を [a,b] とすると G(b+1)−G(a)。空なら 0。',
  proven:true,endpoints,terms,pivot,vars
 };
}
function floorDiv(x,y){return x/y-(x%y<0n?1n:0n);}
function evalAffine(p,env){return p.coeff.reduce((a,[x,c])=>a+c*BigInt(env[x]),p.c);}
function power(x,t){let a=q(1);while(t){if(t&1)a=a.mul(x);t>>=1;if(t)x=x.mul(x);}return a;}
function evaluate(p,env){
 let [a,b,l,h]=p.endpoints.map(x=>evalAffine(x,env));
 const t=h-l,s=p.endpoints[3].s-p.endpoints[2].s;
 if(s>0n){const low=-floorDiv(t,s);if(a<low)a=low;}
 else if(s<0n){const high=floorDiv(t,-s);if(b>high)b=high;}
 else if(t<0n)return q(0);
 if(a>b)return q(0);
 const value=y=>p.terms.reduce((z,term)=>{
  let x=term.coefficient;
  for(const [k,d] of Object.entries(term.powers))x=x.mul(power(q(k===p.pivot?y:env[k]),d));
  return z.add(x);
 },q(0));
 return value(b+1n).sub(value(a));
}
// Group the two endpoint evaluations by degree. Unlike their endpoints,
// the query-variable coefficients and powers are identical.
function groupedCpp(p,field,lit){
 const terms=p.terms.filter(t=>t.powers[p.pivot]);
 if(terms.length<8)return null;
 const degree=Math.max(...terms.map(t=>t.powers[p.pivot]));
 const groups=Array.from({length:degree},()=>[]),powers=new Map(),locals=[];
 function coordinate(k,e){
  if(!powers.has(k))powers.set(k,new Map());
  const byExponent=powers.get(k);
  if(byExponent.has(e))return byExponent.get(e);
  const name='nested_x_'+p.vars.indexOf(k)+'_'+e;
  const a=e>>1,b=e-a;
  const rhs=e===1?'mint(query.'+field(k)+')':coordinate(k,a)+'*'+coordinate(k,b);
  byExponent.set(e,name);locals.push(' const mint '+name+'='+rhs+';');return name;
 }
 for(const t of terms){
  const factors=Object.entries(t.powers).filter(([k])=>k!==p.pivot).map(([k,d])=>coordinate(k,d));
  const c=lit(t.coefficient);
  if(c!=='1'||!factors.length)factors.unshift('mint('+c+')');
  groups[t.powers[p.pivot]-1].push(factors.join('*'));
 }
 return String.raw`
mint nested_difference(clip_int lo,clip_int hi,const Query& query){
 const mint a=static_cast<long long>(lo%MOD),b=static_cast<long long>(hi%MOD);
 if(a.v==b.v)return 0;
${locals.join('\n')}
 const mint coefficient[]={${groups.map(ts=>ts.join('+')||'mint(0)').join(',')}};
 mint left=coefficient[${degree-1}],right=left;
 for(int i=${degree-2};i>=0;--i){left=left*a+coefficient[i];right=right*b+coefficient[i];}
 // The endpoint-independent constant cancels. Remaining degrees start at one.
 return right*b-left*a;
}
`;
}
function cpp(p,{field,lit}){
 const affineCpp=t=>'clip_int('+t.c+'LL)'+t.coeff.map(([name,c])=>'+clip_int('+c+'LL)*query.'+field(name)).join('');
 const grouped=groupedCpp(p,field,lit);
 const defs=String.raw`
using clip_int=__int128;
clip_int nested_floor_div(clip_int a,clip_int positive_b){return a/positive_b-(a%positive_b<0);}
`+(grouped??String.raw`
mint nested_antidifference(clip_int end,const Query& query){
 const mint end_mod=static_cast<long long>(end%MOD);
 return ${p.terms.map(t=>'mint('+lit(t.coefficient)+')'+Object.entries(t.powers).map(([k,d])=>'*'+(k===p.pivot?'end_mod':'mint(query.'+field(k)+')')+'.pow('+d+')').join('')).join('+')||'mint(0)'};
}
`);
 const [lo,hi,l,h]=p.endpoints.map(affineCpp),s=p.endpoints[3].s-p.endpoints[2].s;
 const body=String.raw`
for(const auto& query:qs){
 clip_int a=${lo},b=${hi};
 if(a>b)continue;
 const clip_int t=(${h})-(${l});
 ${s>0n?'a=max(a,-nested_floor_div(t,'+s+'LL));':s<0n?'b=min(b,nested_floor_div(t,'+(-s)+'LL));':'if(t<0)continue;'}
 if(a<=b)answer[query.id]=${grouped?'nested_difference(a,b+1,query)':'nested_antidifference(b+1,query)-nested_antidifference(a,query)'};
}
`;
 return {defs,body};
}
// Shift every coordinate by its lower endpoint. For a nonnegative sum cap t,
// add one slack coordinate and use inclusion-exclusion on each upper cap.
const BOX_ID='heterogeneous-box-total';
function boxLinearShape(a){
 if(a.type==='num')return a.value.b===1n;
 if(a.type==='var')return true;
 if(a.type==='neg')return boxLinearShape(a.x);
 return a.type==='bin'&&
  (['+','-'].includes(a.op)||a.op==='*'&&(!E.freeVariables(a.left).length||!E.freeVariables(a.right).length))&&
  boxLinearShape(a.left)&&boxLinearShape(a.right);
}
function boxMatch(ast){
 const levels=[];
 let cell=ast;
 while(isSum(cell)&&cell.args.length===4){
  const [body,k,L,U]=cell.args;
  if(k.type!=='var'||levels.length>=6)return null;
  levels.push({k:k.name,L,U});cell=body;
 }
 if(levels.length<3||cell.type!=='num'||!cell.value.eq(1))return null;
 const vars=E.freeVariables(ast),ids=levels.map(x=>x.k),prior=ids.slice(0,-1);
 if(vars.length>8||new Set(ids).size!==ids.length||ids.some(k=>vars.includes(k))||
    [...vars,...ids].some(k=>Object.hasOwn(Object.prototype,k)||k==='prototype'))return null;
 function form(a,cut=false){
  const allowed=cut?[...vars,...prior]:vars;
  if(!boxLinearShape(a)||E.freeVariables(a).some(k=>!allowed.includes(k)))return null;
  const ts=O.multivariate(a,allowed);
  if(!ts)return null;
  const coeff=[],seen=new Set();let c=0n;
  for(const {coefficient,powers} of ts){
   if(coefficient.b!==1n||abs(coefficient.a)>LIMIT)return null;
   const v=Object.entries(powers);
   if(!v.length){c=coefficient.a;continue;}
   if(v.length!==1||v[0][1]!==1)return null;
   const [[k]]=v;
   if(prior.includes(k)){
    if(!cut||coefficient.a!==-1n)return null;
    seen.add(k);
   }else coeff.push([k,coefficient.a]);
  }
  return cut&&seen.size!==prior.length?null:{c,coeff};
 }
 function split(a,op){
  if(a.type!=='call'||a.name!==op||a.args.length!==2)return null;
  for(const i of [0,1]){
   const edge=form(a.args[i]),requested=form(a.args[1-i],true);
   if(edge&&requested)return [edge,requested];
  }
  return null;
 }
 const box=levels.slice(0,-1).map(({L,U})=>[form(L),form(U)]);
 if(box.some(pair=>pair.some(x=>!x)))return null;
 const last=levels.at(-1),top=split(last.U,'min');
 if(!top)return null;
 const bottom=split(last.L,'max'),floor=bottom?.[0]??form(last.L);
 if(!floor)return null;
 box.push([floor,top[0]]);
 return {id:BOX_ID,box,high:top[1],low:bottom?.[1]??null,proven:true,
  name:'整数箱と総和の範囲の格子点数 → 仕切りの数え上げと包除',
  cost:'1クエリ O(T + D·2^D) 回の整数算術、追加メモリ O(D)。D は次元、T は全端点の一次式の項数。各区間の幅は実行時間に影響しない。',
  condition:'3≤D≤6、各 xᵢ∈[Lᵢ,Uᵢ]。総和の上限 H、または両端を含む範囲 [G,H]。Lᵢ,Uᵢ,G,H は絶対値10¹²以下の入力の整数一次式。空区間の場合は0。C++ は法998244353。',
  definition:'各座標が指定区間に収まり、座標の総和が指定区間（または上限以下）となる整数点の個数を求める。',
  derivation:'下端を引いて各座標を非負にし、未使用分を表す変数を1個追加する。上端を超えた座標の集合ごとに個数 C(t+D,D) を足し引きする。総和の下限があれば、上限までの個数から下限の直前までを引く。生成 C++ では総和を必要に応じて反転し、上端を超えられない座標を包除の集合候補から外す。'};
}
function boxEval(p,env){
 const bound=f=>{
  const v=evalAffine(f,env);
  if(abs(v)>LIMIT)throw Error('整数箱と総和の端点の絶対値は10¹²以下です');
  return v;
 };
 let base=0n,maximum=0n,volume=1n;
 const gaps=[];
 for(const [a,b] of p.box){
  const L=bound(a),U=bound(b);
  if(L>U)return q(0);
  const w=U-L;gaps.push(w+1n);base+=L;maximum+=w;volume*=w+1n;
 }
 const H=bound(p.high),G=p.low===null?null:bound(p.low);
 if(G!==null&&G>H)return q(0);
 const d=gaps.length,D=BigInt(d);
 let factorial=1n;for(let i=2n;i<=D;i++)factorial*=i;
 function prefix(t){
  if(t<0n)return 0n;
  if(t>=maximum)return volume;
  let result=0n,omitted=0n,gray=0;
  for(let i=0;i<1<<d;i++){
   if(i){
    const bit=i&-i;gray^=bit;
    const k=31-Math.clz32(bit);omitted+=(gray&bit)?gaps[k]:-gaps[k];
   }
   const r=t-omitted;
   if(r>=0n){
    let v=1n;for(let j=1n;j<=D;j++)v*=r+j;
    const ways=v/factorial;result+=(i&1)?-ways:ways;
   }
  }
  return result;
 }
 return q(prefix(H-base)-(G===null?0n:prefix(G-base-1n)));
}
function boxCpp(p,{field,bindings}){
 const d=p.box.length,form=f=>'checked_signed(__int128('+f.c+'LL)'+f.coeff.map(([k,c])=>'+__int128('+c+'LL)*'+field(k)).join('')+')';
 const blocks=p.box.map(([l,u],i)=>`{const long long l=${form(l)},u=${form(u)};if(l>u)continue;
   gap[${i}]=u-l+1;largest_gap=max(largest_gap,gap[${i}]);base+=l;maximum+=u-l;volume*=mint(gap[${i}]);}`).join('\n');
 const low=p.low?`const long long G=${form(p.low)};if(G>H)continue;`:'';
 const result=p.low?'prefix(H-base)-prefix(G-base-1)':'prefix(H-base)';
 const factorial=Array.from({length:d},(_,i)=>i+1).reduce((a,b)=>a*b,1);
 const body=String.raw`
const mint inv_factorial=mint(${factorial}).inv();
for(auto q:qs){${bindings}
 long long base=0,maximum=0,largest_gap=0,gap[${d}];
 mint volume=1;
 ${blocks}
 const long long H=${form(p.high)};
 ${low}
 const auto count=[&](long long t,const long long* active,int size){
  // Bounds imply |t| <= 7*10^12+1 and subset offsets <= 12*10^12+6.
  // Multiply the binomial's D linear factors modulo MOD, never as integers.
  long long omitted=0;unsigned gray=0;mint total=0;
  for(unsigned i=0;i<(1U<<size);i++){
   if(i){
    const unsigned bit=i&(~i+1U);gray^=bit;
    const auto w=active[__builtin_ctz(bit)];omitted+=(gray&bit)?w:-w;
   }
   const long long r=t-omitted;
   if(r>=0){
    mint ways=1;
    for(int k=1;k<=${d};k++)ways*=mint(r+k);
    total+=(i&1)?-ways:ways;
   }
  }
  return total*inv_factorial;
 };
 const auto prefix=[&](long long t)->mint{
  if(t<0)return 0;
  if(t>=maximum)return volume;
  // Reflect all shifted coordinates to evaluate the smaller tail.
  const bool reflected=t>maximum-t-1;
  if(reflected)t=maximum-t-1;
  mint ways;
  if(largest_gap<=t)ways=count(t,gap,${d});
  else{
   // A subset containing any gap above t contributes zero.
   long long active[${d}];int size=0;
   for(long long w:gap)if(w<=t)active[size++]=w;
   ways=count(t,active,size);
  }
  return reflected?volume-ways:ways;
 };
 answer[q.id]=${result};
}
`;
 return {defs:'',body};
}
const boxTotal={ID:BOX_ID,match:boxMatch,evalAt:boxEval,cpp:boxCpp};
root.SigmaNested={match,evaluate,cpp,boxTotal};if(typeof module!=='undefined')module.exports=root.SigmaNested;
})(typeof globalThis!=='undefined'?globalThis:this);

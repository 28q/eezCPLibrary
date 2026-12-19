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
  derivation:'内側の上端 H(i) と下端 L(i) に対し、H(i)−L(i)=s·i+t。H(i)≥L(i) を満たす外側の区間だけを残し、内外の原始差分を順に適用する。',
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
function cpp(p,{field,lit}){
 const affineCpp=t=>'clip_int('+t.c+'LL)'+t.coeff.map(([name,c])=>'+clip_int('+c+'LL)*query.'+field(name)).join('');
 const polynomial=p.terms.map(t=>'mint('+lit(t.coefficient)+')'+Object.entries(t.powers).map(([k,d])=>'*'+(k===p.pivot?'end_mod':'mint(query.'+field(k)+')')+'.pow('+d+')').join('')).join('+')||'mint(0)';
 const defs=String.raw`
using clip_int=__int128;
clip_int nested_floor_div(clip_int a,clip_int positive_b){return a/positive_b-(a%positive_b<0);}
mint nested_antidifference(clip_int end,const Query& query){
 const mint end_mod=static_cast<long long>(end%MOD);
 return ${polynomial};
}
`;
 const [lo,hi,l,h]=p.endpoints.map(affineCpp),s=p.endpoints[3].s-p.endpoints[2].s;
 const body=String.raw`
for(const auto& query:qs){
 clip_int a=${lo},b=${hi};
 if(a>b)continue;
 const clip_int t=(${h})-(${l});
 ${s>0n?'a=max(a,-nested_floor_div(t,'+s+'LL));':s<0n?'b=min(b,nested_floor_div(t,'+(-s)+'LL));':'if(t<0)continue;'}
 if(a<=b)answer[query.id]=nested_antidifference(b+1,query)-nested_antidifference(a,query);
}
`;
 return {defs,body};
}
root.SigmaNested={match,evaluate,cpp};if(typeof module!=='undefined')module.exports=root.SigmaNested;
})(typeof globalThis!=='undefined'?globalThis:this);

(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const bound=1000000000000n, productLimit=1n<<40000n;
class ExactPreviewBudgetError extends RangeError {}
function checkedExact(value){
 if(value.a>=productLimit||value.a<=-productLimit||value.b>=productLimit)
  throw new ExactPreviewBudgetError('厳密値が大きすぎます（分子・分母は各40,000 bitまで）。生成C++では法998244353で計算できます');
 return value;
}
function isExactBudgetError(error){
 return error instanceof ExactPreviewBudgetError||error?.code==='SIGMA_EXACT_PREVIEW_BUDGET'||
  error?.message==='結果が大きすぎます（40,000 bit 制限）';
}
function arrayEndpoint(a,env){
 const checked=x=>{
  if(x < -bound||x > bound)throw Error('端点式の途中値と最終値の絶対値は10^12以下が必要です');
  return x;
 };
 if(a.type==='num'&&a.value.b===1n)return checked(a.value.a);
 if(a.type==='var')return checked(BigInt(env[a.name]));
 if(a.type==='neg')return -arrayEndpoint(a.x,env);
 if(a.type==='call'&&['min','max'].includes(a.name)){
  const [x,y]=a.args.map(t=>arrayEndpoint(t,env));
  return (a.name==='min'?x<y:x>y)?x:y;
 }
 if(a.type==='bin'&&['+','-','*'].includes(a.op)){
  const x=arrayEndpoint(a.left,env),y=arrayEndpoint(a.right,env);
  return checked(a.op==='+'?x+y:a.op==='-'?x-y:x*y);
 }
 throw Error('配列の端点には整数の算術式が必要です');
}
function arrayProduct(data){
 let values,zeros;
 return {
  supports:plan=>plan.array&&plan.op==='product',
  evaluate(plan,env){
   const legacy=plan.id==='product-prefix';
   const L=legacy?BigInt(env.n):arrayEndpoint(plan.lo,env),R=legacy?BigInt(env.m):arrayEndpoint(plan.hi,env);
   // The existing legacy prefix C++ accepts only nonempty ranges. The
   // expression-prefix implementation explicitly supports an empty product.
   if(L<0n||legacy&&L>R)throw Error('配列の区間は 0 ≤ n ≤ m < 配列長 が必要です');
   if(L>R)return E.q(1);
   if(R>=BigInt(data.length))throw Error('配列の添字が範囲外です');
   if(!values){
    values=data.map(BigInt);zeros=new Uint32Array(values.length+1);
    for(let i=0;i<values.length;++i)zeros[i+1]=zeros[i]+Number(values[i]===0n);
   }
   const l=Number(L),r=Number(R)+1;
   // A zero after a long sequence of nonzero factors still makes the
   // product exactly zero, even if that sequence exceeds the bit limit.
   if(zeros[r]!==zeros[l])return E.q(0);
   let product=1n;
   for(let i=l;i<r;++i){
    product*=values[i];
    if(product>=productLimit||product<=-productLimit)throw new ExactPreviewBudgetError('厳密な積が大きすぎます。生成C++では法998244353で計算できます');
   }
   return E.q(product);
  }
 };
}

const arithmetic={
 '+':(a,b)=>a.add(b),'-':(a,b)=>a.sub(b),'*':(a,b)=>a.mul(b),'/':(a,b)=>a.div(b),'neg':a=>a.neg()
};
function polynomial(terms){
 const rows=terms.map(t=>[t.coefficient,Object.entries(t.powers)]);
 if(rows.some(([,vars])=>vars.some(([,d])=>!Number.isSafeInteger(d)||d<0)))return null;
 return env=>rows.reduce((sum,[c,vars])=>
  checkedExact(sum.add(vars.reduce((v,[name,d])=>v.mul(BigInt(env[name])**BigInt(d)),c))),E.q(0));
}
// Compile algebraic composition, projection, and certified rewrites
// only when every leaf has an exact point evaluator.
// Existing direct preview remains the fallback for unsupported trees.
function build(plan,kernels,depth=0){
 if(!plan||depth>40)return null;
 if(plan.id==='compose'){
  if(!Object.hasOwn(arithmetic,plan.op)||!Array.isArray(plan.parts))return null;
  const sub=plan.parts.map(p=>build(p.choice,kernels,depth+1));
  if(sub.length!==(plan.op==='neg'?1:2)||sub.some(x=>!x))return null;
  const op=arithmetic[plan.op];
  return env=>checkedExact(op(...sub.map(f=>f(env))));
 }
 if(plan.kind==='project'){
  if(plan.coordinates.length!==2)return null;
  const child=build(plan.child,kernels,depth+1);
  if(!child)return null;
  const [x,y]=plan.coordinates;
  return env=>child({n:env[x],m:env[y]});
 }
 if(plan.kind==='rewrite'){
  if(!Array.isArray(plan.coordinates)||!Array.isArray(plan.rewriteSteps)||!plan.rewriteSteps.length||
     plan.rewriteSteps.some(step=>step?.proven!==true))return null;
  const child=build(plan.child,kernels,depth+1);
  if(!child)return null;
  // Rewrites retain coordinate names. Match the generated C++ bridge: an
  // added dummy coordinate for a constant child is initialized to zero.
  return env=>child(Object.fromEntries(plan.coordinates.map(name=>[name,Object.hasOwn(env,name)?env[name]:0])));
 }
 if(plan.id==='polynomial'&&Array.isArray(plan.terms))return polynomial(plan.terms);
 const kernel=Object.hasOwn(kernels,plan.id)?kernels[plan.id]:null;
 if(typeof kernel==='function')return env=>checkedExact(kernel(plan,env));
 return kernel?.supports?.(plan)?env=>checkedExact(kernel.evaluate(plan,env)):null;
}
function compile(choices,kernels){
 for(const plan of choices){
  const directArray=plan.array&&plan.op==='product'&&['product-prefix','expression-prefix'].includes(plan.id);
  if(!directArray&&plan.id!=='compose'&&plan.id!=='polynomial'&&plan.kind!=='project'&&plan.kind!=='rewrite')continue;
  const evaluate=build(plan,kernels);
  if(evaluate)return evaluate;
 }
 return null;
}
root.SigmaQueryExactTree={compile,arrayProduct,isExactBudgetError};
if(typeof module!=='undefined')module.exports=root.SigmaQueryExactTree;
})(typeof globalThis!=='undefined'?globalThis:this);

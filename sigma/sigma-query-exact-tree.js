(function(root){
'use strict';
const E=root.SigmaEngine||(typeof require==='function'?require('./engine.js'):null);
const arithmetic={
 '+':(a,b)=>a.add(b),'-':(a,b)=>a.sub(b),'*':(a,b)=>a.mul(b),'/':(a,b)=>a.div(b),'neg':a=>a.neg()
};
function polynomial(terms){
 const rows=terms.map(t=>[t.coefficient,Object.entries(t.powers)]);
 if(rows.some(([,vars])=>vars.some(([,d])=>!Number.isSafeInteger(d)||d<0)))return null;
 return env=>rows.reduce((sum,[c,vars])=>
  sum.add(vars.reduce((v,[name,d])=>v.mul(BigInt(env[name])**BigInt(d)),c)),E.q(0));
}
// Compile only algebraic composition/projection of leaves with an exact
// point evaluator. A modular-only leaf cannot be treated as an exact value.
// Existing direct preview remains the fallback for unsupported trees.
function build(plan,kernels,depth=0){
 if(!plan||depth>40)return null;
 if(plan.id==='compose'){
  if(!Object.hasOwn(arithmetic,plan.op)||!Array.isArray(plan.parts))return null;
  const sub=plan.parts.map(p=>build(p.choice,kernels,depth+1));
  if(sub.length!==(plan.op==='neg'?1:2)||sub.some(x=>!x))return null;
  const op=arithmetic[plan.op];
  return env=>op(...sub.map(f=>f(env)));
 }
 if(plan.kind==='project'){
  if(plan.coordinates.length!==2)return null;
  const child=build(plan.child,kernels,depth+1);
  if(!child)return null;
  const [x,y]=plan.coordinates;
  return env=>child({n:env[x],m:env[y]});
 }
 if(plan.id==='polynomial'&&Array.isArray(plan.terms))return polynomial(plan.terms);
 const kernel=Object.hasOwn(kernels,plan.id)?kernels[plan.id]:null;
 return typeof kernel==='function'?env=>kernel(plan,env):null;
}
function compile(choices,kernels){
 for(const plan of choices){
  if(plan.id!=='compose'&&plan.id!=='polynomial'&&plan.kind!=='project')continue;
  const evaluate=build(plan,kernels);
  if(evaluate)return evaluate;
 }
 return null;
}
root.SigmaQueryExactTree={compile};
if(typeof module!=='undefined')module.exports=root.SigmaQueryExactTree;
})(typeof globalThis!=='undefined'?globalThis:this);

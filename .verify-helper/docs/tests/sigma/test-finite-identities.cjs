// Independent exact finite-sum oracles: this suite never uses fitted recurrences.
const assert = require('node:assert/strict');
const E = require('./engine.js'), R = require('./rewrite.js');
let checks=0;
const choose=(n,k)=>{
 if(k<0) return 0n;
 let v=1n; for(let i=1;i<=k;i++) v=v*BigInt(n-i+1)/BigInt(i);
 return v;
};
function make(src){
 const ast=E.parse(src,null), result=R.normalize(ast);
 assert(!E.format(result.ast).includes('sum('),src);
 assert(result.steps.some(s=>s.proven),src);
 return (env,want)=>{
  const params=Object.fromEntries(Object.entries(env).map(([s,x])=>[s,E.q(x)]));
  assert.equal(String(E.evaluate(result.ast,0,{steps:0},params)),String(want),src+' @ '+JSON.stringify(env));
  checks++;
 };
}
for(const dir of [1,-1]){
 const run=make('sum(C(s'+(dir===1?'+':'-')+'k,r),k,a-2,b-3)');
 for(let a=0;a<=6;a++)for(let b=0;b<=7;b++)for(let r=0;r<=6;r++)for(let s=0;s<=5;s++){
  let value=0n;for(let k=a-2;k<=b-3;k++)value+=choose(s+dir*k,r);
  run({a,b,r,s},value);
 }
}
for(const [expr,weight] of [['1',()=>1n],['k',k=>BigInt(k)],['k^4+2*k+3',k=>BigInt(k)**4n+2n*BigInt(k)+3n],['n*k^3-k+1',(k,n)=>BigInt(n*k*k*k-k+1)]]){
 const run=make('sum(C(n,k)*(a-2)^k*(b-2)^(n-k)*('+expr+'),k,0,n)');
 for(let n=0;n<=10;n++)for(let a=0;a<=4;a++)for(let b=0;b<=4;b++){
  let value=0n;for(let k=0;k<=n;k++)value+=choose(n,k)*BigInt(a-2)**BigInt(k)*BigInt(b-2)**BigInt(n-k)*weight(k,n);
  run({n,a,b},value);
 }
}
for(const src of [
 'sum(C(k,k),k,0,n)', // lower parameter depends on k
 'sum(C(2*k,r),k,0,n)', // non-unit stride
 'sum(C(k,-1),k,0,n)', // r must not be -1
 'sum(C(k/2,r),k,0,n)', // top not proven integral
 'sum(C(n,k)*a^k*b^(n-k),k,0,m)', // bounds do not span the binomial support
 'sum(C(n,k)*(k+1)^k,k,0,n)', // varying base
 'sum(C(n,k)*a^k*(1/k),k,0,n)' // k=0 is a pole
]){
 const steps=R.normalize(E.parse(src,null)).steps;
 assert(!steps.some(s=>s.reason.includes('Pascal')||s.reason.includes('重み付き二項定理')),src);
 checks++;
}
console.log('finite identities:',checks,'passed');

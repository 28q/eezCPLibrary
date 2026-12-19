// Regression tests for proof-sensitive plan selection and signed affine floor/ceil.
const assert = require('node:assert/strict');
const E = require('./engine.js'), O = require('./optimize.js');
const floor = (a,b) => a>=0n ? a/b : -((-a+b-1n)/b);
const ceil = (a,b) => -floor(-a,b);
function expand({a:P,b:Q},N){
 const out=[];
 for(let n=0;n<=N;n++){
  let t=P[n]||E.q(0);
  for(let i=1;i<=n && i<Q.length;i++)t=t.sub(Q[i].mul(out[n-i]));
  out.push(t.div(Q[0]));
 }
 return out;
}
let checks=0;
for(const [a,b,d] of [[2,-3,5],[-3,8,7],[0,-3,5],[6,3,4],[-1,-7,1],[1,3,64]]){
 for(const [name,round] of [['floor',floor],['ceil',ceil]]){
  const expr=i=>name+'(('+a+'*'+i+'+('+b+'))/'+d+')';
  for(const prefix of [false,true]){
   const source=prefix?'sum('+expr('j')+',j,0,n)':expr('n');
   const ast=E.parse(source),r=O.rationalGF(ast);assert.ok(r,source);
   let acc=0n;
   expand(r,150).forEach((value,i)=>{
    const x=round(BigInt(a*i+b),BigInt(d));acc+=x;
    assert.equal(String(value),String(prefix?acc:x),source+' @ '+i);checks++;
   });
  }
 }
}
assert.equal(O.rationalGF(E.parse('floor(n/1000000000000)')),null);
assert.equal(O.rationalGF(E.parse('floor(n*n/2)')),null);
// Do not erase the integral domain check in C(top,k) simply because k is fixed.
for(const source of ['binomial((n+m)/2,2)','sum(binomial(j/2,1),j,0,n)']){
 const a=E.parse(source,null);
 assert.equal(O.multivariate(a,E.freeVariables(a)),null);
}
assert.ok(O.multivariate(E.parse('binomial(3*n-1,2)'),['n']));
const shifted=E.analyze('sum(ceil((3*j-7)/5),j,0,n)',{start:4,count:24});
assert.equal(shifted.fast.proven,true);assert.equal(shifted.fast.start,0);
// Nine products of order-two sequences have the (not necessarily minimal) bound
// 512. Clamping the value to 256 is fine for a search budget, never for a proof.
assert.equal(O.structure(E.parse(Array(9).fill('fibonacci(n)').join('*'))).order,512);
// Even a tempting bogus fit cannot replace an available exact FPS construction.
const ast=E.parse('bell(n)');
const bogus=O.planFor({simple:ast,g:{order:1,degree:0,p:[[E.q(-1)],[E.q(1)]],proven:false},
                      seq:[E.q(1)],start:8});
assert.equal(bogus.kind,'bell');assert.equal(bogus.proven,true);assert.equal(bogus.start,0);
console.log('PASS certified optimizer: '+checks+' independent signed rounding / cumulative checks + guardrails');

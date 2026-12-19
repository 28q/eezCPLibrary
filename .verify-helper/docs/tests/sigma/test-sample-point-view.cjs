'use strict';
const assert=require('node:assert/strict'),E=require('./engine.js'),S=require('./samples.js'),V=require('./sigma-sample-eval.js');
const MOD=998244353n,MAX=(1n<<63n)-1n,q=E.q;
const fixture=(fast)=>({mode:'samples',fast,samplePoints:[{n:1},{n:4}]});
const calls=[];
const orig=S.candidateEvaluator;
S.candidateEvaluator=(result,arithmetic)=>{
 calls.push(arithmetic);
 const evaluate=orig(result,arithmetic);
 return n=>{calls.push(n);return evaluate(n);};
};
let evaluate=V.scalarEvaluator(fixture({kind:'polynomial',start:0,p:[q(1),q(2)]}));
assert.deepEqual(calls,['exact']); // Do not evaluate a point or even prepare the field branch before submitting.
assert.equal(evaluate(-1n).error.code,'index-out-of-range');
assert.deepEqual(calls,['exact',-1n]);
assert.deepEqual(evaluate(1n),{scope:'observed',exact:{value:'3'},field:{value:'3'}});
assert.deepEqual(evaluate(2),{scope:'unobserved',exact:{value:'5'},field:{value:'5'}});
const far=evaluate(MAX);
assert.equal(far.scope,'extrapolation');assert.equal(far.exact.value,String(2n*MAX+1n));assert.equal(far.field.value,String((2n*MAX+1n)%MOD));
assert.equal(calls.filter(x=>x==='modular').length,1);
evaluate=V.scalarEvaluator(fixture({kind:'rational-values',start:0,A:[q(MOD),q(1)],B:[q(2n*MOD),q(1)]}));
assert.equal(evaluate(0n).exact.value,'1/2');
assert.equal(evaluate(0n).field.code,'field-pole'); // Symbolic denominator required by C++; do not reduce exact 1/2 mod p.
evaluate=V.scalarEvaluator(fixture({kind:'rational-values',start:0,A:[q(1)],B:[q(-3),q(1)]}));
assert.equal(evaluate(3n).exact.code,'exact-pole');assert.equal(evaluate(3n).field.code,'field-pole');
evaluate=V.scalarEvaluator(fixture({kind:'polynomial',start:0,p:[q(0),new E.Q(1,MOD)]}));
assert.equal(evaluate(1n).exact.value,'1/'+MOD);
assert.equal(evaluate(1n).field.code,'field-coefficients');
assert.throws(()=>V.scalarEvaluator(fixture({kind:'rational'})),e=>e.code==='unsupported-model');
assert.throws(()=>V.scalarEvaluator({...fixture(null),search:{exponentialReason:'ambiguous'}}),e=>e.code==='ambiguous');
console.log('PASS opt-in sample-point view: no auto evaluation, 64-bit scope, exact vs field poles and coefficients, unsupported/ambiguous candidates');

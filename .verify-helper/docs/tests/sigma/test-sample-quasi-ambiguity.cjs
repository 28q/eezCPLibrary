'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(base,'queries.js')), E=require(path.join(base,'engine.js')), S=require(path.join(base,'samples.js')), C=require(path.join(base,'code-output.js'));
const Data=require(path.join(base,'sigma-data.js')),range=(n,start=0)=>Array.from({length:n},(_,i)=>start+i);
const run=(xs,f,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:xs.map(n=>n+','+f(n)).join('\n'),...opts});
const period2=n=>n%2,period3=n=>Number(n%3!==0);
const xs=range(120).filter(n=>[0,1,5].includes(n%6));
assert.ok(xs.every(n=>period2(n)===period3(n)));
function refused(r,n,values){
 assert.equal(r.fast,null);assert.equal(r.g,null);assert.deepEqual(r.predictions,[]);
 assert.equal(r.search.sampleReason,'quasipolynomial-ambiguous');assert.match(r.structure.reason,/検算には進んでいません/);
 const w=r.search.disambiguation;assert.equal(w.kind,'quasipolynomial');assert.equal(w.n,n);
 assert.deepEqual(w.alternatives.map(String),values.map(String));assert.match(r.sampleNotice,/周期 2 と 3/);
 assert.match(r.sampleNotice,new RegExp('n = '+n+' '));assert.throws(()=>C.sequence(r,'fast-nth'),/未検出|検出できません/);
 assert.throws(()=>S.candidateEvaluator(r),e=>e.code==='ambiguous');
}
// Distinct periods both fit every supplied point; neither can win on degree or period alone.
const r=run(xs,period2,{maxDegree:0});refused(r,2,[0,1]);
const guide=Data.guideSamples(r,{format:'pairs'});
assert.ok(guide.notes.some(x=>x.includes('複数')));assert.ok(guide.notes.some(x=>x.includes('0 と 1')));
const f=(n,t)=>new E.Q(BigInt(n*n+t*(n+7)),7n);
const a=n=>f(n,period2(n)),b=n=>f(n,period3(n));
refused(run(xs,a,{maxDegree:2}),2,[a(2),b(2)]);
const dense=run(range(96),a,{maxDegree:2});
assert.equal(dense.fast.kind,'quasipolynomial');assert.equal(dense.fast.period,2);
assert.equal(dense.fast.proven,false);assert.equal(dense.search.disambiguation,null);
// Periods 4, 6 and 8 also fit a dense true period-2 model, but are the
// same function. Keep the old smallest equivalent period, exact predictions and code.
assert.deepEqual(dense.predictions.map(x=>String(x.value)),dense.predictions.map(x=>String(a(x.n))));
assert.match(C.sequence(dense).code,/rows\[N % 2\]/);
// Ask for unseen data, skipping any candidate roots and measured rows.
const g=(n,t)=>new E.Q(BigInt(3*n*n+t*(n-2)*(n-3)),11n);
refused(run(xs,n=>g(n,period2(n)),{maxDegree:2}),4,[g(4,period2(4)),g(4,period3(4))]);
// Put new distinguishing coordinates exclusively in the untouched
// validation tail; choosing either set of their values cannot settle training ambiguity.
const testOnly=xs.slice(0,-8).concat(range(8,150));
refused(run(testOnly,period2,{maxDegree:0}),2,[0,1]);
refused(run(testOnly,period3,{maxDegree:0}),2,[0,1]);
refused(run(testOnly,n=>n<150?period2(n):0,{maxDegree:0}),2,[0,1]);
// New rows whose coordinates sort inside the training set distinguish the aliases.
const resolved=run(xs.concat([2,3,4]),period2,{maxDegree:0});
assert.equal(resolved.fast.kind,'quasipolynomial');assert.equal(resolved.fast.period,2);
assert.equal(resolved.search.disambiguation,null);
console.log('PASS quasipolynomial ambiguity: frozen overlap, first usable witness, equivalent periods, dense control, and data refinement');

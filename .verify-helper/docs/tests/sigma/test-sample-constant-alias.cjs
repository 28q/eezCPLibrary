'use strict';
const assert=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const E=load('engine.js'),S=load('samples.js'),C=load('code-output.js'),D=load('sigma-data.js');
const range=(n,l=0)=>Array.from({length:n},(_,i)=>l+i);
const run=(xs,f,opts={})=>S.analyze(xs.map(n=>n+','+f(n)).join('\n'),opts);
for(const [start,constant] of [[0,E.q(7)],[5,new E.Q(-17n,7n)],[999700,new E.Q(13n,19n)]]){
 const xs=range(32).map(k=>start+2*k);
 const alt=n=>constant.add(new E.Q(2n**BigInt(n-start)-(-2n)**BigInt(n-start),4n));
 assert.ok(xs.every(n=>alt(n).eq(constant)));
 const r=run(xs,()=>constant);
 assert.equal(r.fast,null);assert.equal(r.simple,null);assert.equal(r.g,null);assert.deepEqual(r.predictions,[]);
 assert.equal(r.search.exponentialReason,'ambiguous');assert.match(r.structure.reason,/検算には進んでいません/);
 assert.match(r.sampleNotice,/定数と、未入力の添字で定数から外れる指数和を区別できません/);
 const w=r.search.disambiguation;
 assert.equal(w.kind,'exponential');assert.equal(w.n,start+1);
 assert.deepEqual(w.alternatives.map(String),[String(constant),String(alt(w.n))]);
 assert.notEqual(String(constant),String(alt(w.n)));
 assert.ok(D.guideSamples(r).notes.some(line=>line.includes('候補値（未証明）')));
 assert.throws(()=>S.candidateEvaluator(r),e=>e.code==='ambiguous');assert.throws(()=>C.sequence(r,'fast-nth'),/高速計算方法/);
 // Tail coordinates can distinguish, but their values are not allowed to
 // select the preferred class. All three replacements keep the same witness.
 const coords=xs.slice(0,-8).concat(range(8,start+80));
 for(const f of [()=>constant,alt,n=>E.q(n%113)]){
  const blind=run(coords,n=>n<start+80?constant:f(n));
  assert.equal(blind.fast,null);assert.equal(blind.search.exponentialReason,'ambiguous');assert.deepEqual(blind.search.disambiguation,w);
 }
 assert.deepEqual(run(xs.slice().reverse(),()=>constant).search.disambiguation,w);
 // The new even/odd-parity point is now actually inside the fitting set.
 const res=run(xs.concat([w.n]),()=>constant);
 assert.equal(res.search.disambiguation,null);assert.equal(res.fast.kind,'polynomial');assert.equal(res.fast.proven,false);
 assert.match(C.sequence(res,'fast-nth').code,/NOT MATHEMATICALLY PROVEN/);
}
// Do not change dense input, a nonconstant ordinary polynomial, out-of-scope
// exponent span or too-short data, or an explicit limited search budget.
assert.equal(run(range(32),()=>7).fast.kind,'polynomial');
assert.equal(run(range(32).map(k=>2*k),n=>2*n+3).fast.kind,'polynomial');
assert.equal(run(range(32).map(k=>100*k),()=>7).fast.kind,'polynomial');
assert.equal(run(range(8).map(k=>2*k),()=>7).fast.kind,'polynomial');
assert.equal(run(range(32).map(k=>2*k),()=>7,{maxAttempts:77}).fast.kind,'polynomial');
assert.equal(run(range(32).map(k=>2*k),()=>7,{exactSearch:true}).search.exponentialReason,'skipped');
const out=run(range(32).map(k=>2*k),()=>7,{maxAttempts:78,maxDegree:0});
assert.equal(out.search.disambiguation.n,1);assert.equal(out.fast,null);
console.log('PASS constant vs fixed-base alias: exact witnesses, no output, unchanged across heldout values and order, mixed parity and search-scope controls');

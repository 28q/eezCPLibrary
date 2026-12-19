'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),C=require(path.join(base,'code-output.js'));
const fit=(rows,opts={})=>S.analyze(rows.map(([n,v])=>n+' '+v).join('\n'),{sampleFormat:'pairs',...opts});
const sorted=(a,b)=>a-b;
function verify(result,rows,kind,n,alts){
 assert.equal(result.fast,null);assert.equal(result.g,null);assert.equal(result.predictions.length,0);
 const d=result.search.disambiguation;
 assert(d);assert.equal(d.kind,kind);assert.equal(d.n,n);
 assert(!rows.some(([i])=>i===n));assert.deepEqual(d.alternatives.map(String).sort((a,b)=>Number(a)-Number(b)),alts.map(String));
 assert.match(result.sampleNotice,new RegExp('n = '+n+' の値を追加'));
 assert.match(result.structure.reason,/検算には進んでいません/);
 assert.throws(()=>C.sequence(result,'fast-nth',false,'disabled'),/高速計算方法/);
 return d;
}
const periodic=[0,1,2,3,...Array.from({length:140},(_,i)=>i+4).filter(n=>[0,4,5].includes(n%6))];
const phase=periodic.map(n=>[n,n<4?10+n:n%2]);
const proof=verify(fit(phase,{maxDegree:0}),phase,'periodic',7,[0,1]);
assert.equal(fit(phase,{maxDegree:0}).search.ratioAttempts,0);
assert.equal(fit(phase,{maxDegree:0}).search.exponentialAttempts,0);
const changed=phase.map(([n,v],i)=>[n,i>=phase.length-8?111+' / 2':v]).map(([n,v])=>[n,String(v).replace(/ /g,'')]);
assert.deepEqual(fit(changed.reverse(),{maxDegree:0}).search.disambiguation,proof);
const offset=999850,shifted=phase.map(([n,v])=>[n+offset,v]);
verify(fit(shifted,{maxDegree:0}),shifted,'periodic',offset+7,[0,1]);
// Only coords from the held-out rows may influence which point is new.
const training=Array.from({length:18},(_,i)=>2*i),tail=[37,39,41,43,45,47];
const signed=training.concat(tail).map(n=>[n,2n**BigInt(n)]);
const exp=verify(fit(signed),signed,'exponential',1,[-2,2]);
const perturb=signed.map(([n,v],i)=>[n,i>=training.length?123456789:v]);
assert.deepEqual(fit(perturb.slice().reverse()).search.disambiguation,exp);
assert.equal(fit(signed).search.exponentialReason,'ambiguous');
// The recommendation is actually actionable: adding the new observation
// to the input (not peeking at the old holdout) breaks this sign alias.
const refined=fit([...signed,[1,2]]);
assert.equal(refined.search.disambiguation,null);
assert.equal(refined.fast.kind,'sparse-exponential-values');
assert.deepEqual(refined.fast.terms.map(x=>x.base).sort(sorted),[2]);
assert.equal(refined.fast.proven,false);
const wide=training.concat(tail).map(n=>[n+999950,2n**BigInt(n)]);
verify(fit(wide),wide,'exponential',999951,[-2,2]);
const ordinary=fit(Array.from({length:30},(_,n)=>[n,n*n]));
assert.equal(ordinary.search.disambiguation,null);assert.equal(ordinary.fast.kind,'polynomial');
console.log('PASS sample disambiguation: earliest novel offsets for exact periodic and fixed-base aliases, holdout value independence, no generated code, and successful refinement');

'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const E=load('engine.js'),S=load('samples.js'),C=load('code-output.js');
const q=E.q,range=n=>Array.from({length:n},(_,i)=>i);
const make=(start,zero,den=()=>1n,len=24)=>{
 const seq=[q(1)];
 const A=n=>(n-BigInt(zero))*(n+3n)*(n+4n)*(n+5n);
 for(let k=0;k<len-1;k++){
  const n=BigInt(start+k),d=den(n);
  seq.push(d?seq.at(-1).mul(A(n)).div(d):q(0)); // Value supplied even at the test's artificial singular step.
 }
 return {seq,A,den};
};
const run=(seq,start)=>S.analyze(seq.slice(0,13).join(','),{sampleFormat:'values',sampleStart:start});
for(const [start,zero] of [[0,9],[0,10],[17,27],[17,28]]){
 const {seq,A:numerator}=make(start,zero),r=run(seq,start);
 A.equal(r.g?.family,'short-hypergeometric',r.sampleNotice);
 A.deepEqual(r.g.ratioDegrees,[4,0]);A.equal(r.g.proven,false);
 A.equal(r.search.train,10);A.equal(r.search.holdout,3);
 A.equal(r.search.recurrenceReason,'holdout-match');A.equal(r.fast.kind,'p-recursive');
 A.ok(seq.slice(10,13).some(v=>v.zero()));
 A.ok(seq.slice(0,10).every(v=>!v.zero()));
 for(const k of range(16)){
  const n=BigInt(start+k);
  A.ok(E.polyEval(r.g.p[0],n).neg().eq(E.polyEval(r.g.p[1],n).mul(numerator(n))));
  A.ok(!E.polyEval(r.g.p[1],n).zero());
 }
 A.deepEqual(r.predictions.map(p=>String(p.value)),seq.slice(13,18).map(String));
 A.match(C.sequence(r,'fast-nth',false,'zero_tail').code,/NOT MATHEMATICALLY PROVEN/);
 // A nonzero restart after entering the zero tail cannot be justified.
 const bad=seq.slice();bad[12]=q(1);
 const no=run(bad,start);A.equal(no.fast,null);A.equal(no.search.recurrenceReason,'holdout-mismatch');
 A.equal(no.search.attempts,r.search.attempts);A.equal(no.search.hypergeometricAttempts,r.search.hypergeometricAttempts);
}
const regular=make(0,40).seq,valid=run(regular,0);
A.equal(valid.g.family,'short-hypergeometric');
regular[12]=q(0);const wrongZero=run(regular,0);
A.equal(wrongZero.fast,null);A.equal(wrongZero.search.recurrenceReason,'holdout-mismatch');
A.equal(wrongZero.search.hypergeometricAttempts,valid.search.hypergeometricAttempts);
// A zero lead still yields 0=0, not a prediction, even after a legal zero transition.
const singular=run(make(0,9,n=>n-10n).seq,0);
A.equal(singular.fast,null);A.equal(singular.search.recurrenceReason,'holdout-mismatch');
A.ok(singular.search.hypergeometricAttempts>0);
const withTrainZero=make(0,3).seq;
A.notEqual(run(withTrainZero,0).g?.family,'short-hypergeometric');
console.log('PASS short rational-ratio zero holdout: valid zeros accepted; wrong zeros, restarts, true singularities and train zeros constrained');

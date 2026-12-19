'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),S=require('./samples.js'),D=require('./sigma-data.js'),C=require('./code-output.js');
const offsets=[-11,-10,-9,-6,-5,-1,1,5,6,9,10,11],magnitude=50400n,mod=998244353n;
const run=(ns,y,opts={})=>S.analyze(ns.map(n=>n+','+y(n)).join('\n'),{maxDegree:6,...opts});
for(const [mid,scale] of [[20,1n],[184,7n],[999989,31n]]){
 const ns=offsets.map(k=>mid+k);
 // B(t)=t³−91t takes ±90 and ±330 on these twelve coordinates.
 const f=n=>{const t=BigInt(n)-BigInt(mid);return new E.Q((t*t*t-91n*t)**2n-58500n,scale);};
 const g=n=>new E.Q(magnitude*magnitude,scale*scale).div(f(n));
 A.ok(ns.every(n=>f(n).eq(g(n))));
 const r=run(ns,f),w=r.search.disambiguation;
 A.equal(r.fast,null);A.equal(r.simple,null);A.equal(r.g,null);A.deepEqual(r.predictions,[]);
 A.equal(r.search.sampleReason,'polynomial-rational-ambiguous');
 A.equal(r.search.train,9);A.equal(r.search.holdout,3);
 A.match(r.structure.reason,/残り3件での検算には進んでいません/);
 A.match(r.sampleNotice,/未証明.*区別できない.*C\+\+ は生成しません/);
 A.equal(w.kind,'polynomial-rational');A.ok(w.n>=0&&w.n<=1000000&&!ns.includes(w.n));
 A.deepEqual(w.alternatives.map(String),[String(f(w.n)),String(g(w.n))]);
 A.ok(!w.alternatives[0].eq(w.alternatives[1]));
 A.equal(w.models[0].kind,'polynomial');A.equal(w.models[1].kind,'rational-values');
 for(const n of [...ns,w.n]){
  A.ok(E.polyEval(w.models[0].p,n).eq(f(n)));
  A.ok(E.polyEval(w.models[1].A,n).div(E.polyEval(w.models[1].B,n)).eq(g(n)));
 }
 const guide=D.guideSamples(r);
 A.match(guide.notes.join('\n'),/候補値（未証明）：多項式 .*有理関数/);
 A.match(guide.notes.join('\n'),/多項式候補：a\(n\) = P\(n\)/);
 A.match(guide.notes.join('\n'),/有理関数候補：a\(n\) = .* \/ P\(n\)/);
 A.equal(guide.showChecks,false);
 A.throws(()=>S.candidateEvaluator(r),e=>e.code==='ambiguous');
 for(const mode of ['fast-nth','fast-prefix'])A.throws(()=>C.sequence(r,mode),/高速計算方法/);
 A.deepEqual(run(ns.slice().reverse(),f).search.disambiguation,w);
 // Alter the values at all reserved coordinates: same frozen candidates
 // and witness, no choice made using those values.
 const altered=run(ns,n=>n>=ns[9]?f(n).add(701+n):f(n));
 A.equal(altered.search.sampleReason,'polynomial-rational-ambiguous');
 A.deepEqual(altered.search.disambiguation,w);
 A.match(altered.structure.reason,/検算には進んでいません/);
 const limited=run(ns,f,{maxUnknowns:7});
 A.equal(limited.fast.kind,'polynomial');assertNoAlias(limited);
}
function assertNoAlias(r){A.equal(r.search.disambiguation,null);}
const ns=offsets.map(k=>20+k),t=n=>BigInt(n)-20n,f=n=>(t(n)**3n-91n*t(n))**2n-58500n;
const rival=n=>new E.Q(magnitude*magnitude,f(n));
const discriminating=ns.slice(0,-1).concat(32);
const good=run(discriminating,f);
A.equal(good.fast?.kind,'polynomial');A.equal(good.fast.proven,false);
A.equal(good.search.sampleReason,'holdout-match');assertNoAlias(good);
const reservedRival=run(discriminating,rival);
A.equal(reservedRival.fast,null);A.equal(reservedRival.search.sampleReason,'polynomial-holdout');assertNoAlias(reservedRival);
const notSymmetric=run(ns,n=>f(n)+1n);
A.equal(notSymmetric.fast?.kind,'polynomial');assertNoAlias(notSymmetric);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-alias-polyratio-'));
 try{
  const file=path.join(tmp,'t.cpp'),bin=path.join(tmp,'t');
  const code=C.sequence(good,'fast-nth',false,'verified_candidate').code;
  const ns=[0n,9n,12n,32n,100n,(1n<<63n)-1n];
  const checks=ns.map(n=>'if(::verified_candidate('+n+'LL)!='+(f(n)%mod+mod)%mod+')return 1;').join('\n');
  fs.writeFileSync(file,code+'\nint main(){\n'+checks+'\n}\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin);
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS polynomial reciprocal ambiguity: exact in-class rival, novel witnesses including upper index edge, untouched holdouts, safe discriminating controls and generated code');

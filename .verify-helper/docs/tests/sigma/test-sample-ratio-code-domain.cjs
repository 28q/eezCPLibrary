'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const S=load('samples.js'),X=load('sigma-explain.js'),F=load('fast-cpp.js'),C=load('code-output.js');
const prime=998244353n,points=Array.from({length:40},(_,i)=>BigInt(i+1));
const run=(den,ns=points)=>S.analyze(ns.map(n=>n+',1/'+den(n)).join('\n'));
for(const offset of [0n,prime]){
 const r=run(n=>n+offset);
 A.equal(r.fast.kind,'rational-values');A.equal(r.fast.proven,false);A.equal(r.search.holdout,8);
 const D=F.rationalValueDomain(r.fast);A.equal(D.zero,false);A.equal(D.firstPole,0n);A.equal(D.poleAt(0),true);
 A.equal(D.poleAt(100),false);A.ok(C.sequence(r,'fast-nth').code.includes('NOT MATHEMATICALLY PROVEN'));
 A.throws(()=>C.sequence(r,'fast-prefix'),/n = 0.*単項出力/);
 A.throws(()=>F.generate(r,'prefix'),/n = 0.*単項出力/);
 const x=X.explain(r,{target:'fast-prefix',n:200});A.equal(x.status,'unavailable');A.match(x.selection,/n = 0.*単項出力/);
 A.throws(()=>S.candidateEvaluator(r,'modular')(0),e=>e.code==='field-pole');
 if(offset===prime)A.equal(String(S.candidateEvaluator(r)(0)),'1/'+prime);
}
const r=run(n=>n-100n),domain=F.rationalValueDomain(r.fast);
A.equal(domain.firstPole,100n);A.equal(domain.poleAt(100n+prime),true);A.equal(domain.poleAt(101n+prime),false);
const api=C.sequence(r,'fast-nth',false,'nth'),pref=C.sequence(r,'fast-prefix',false,'prefix');
A.match(api.example,/::nth\(1\)/);A.match(pref.example,/::prefix\(0\)/);
A.match(pref.code,/prefix must end before n = 100/i);
A.match(pref.code,/if\s*\(N\s*>=\s*100\).*noninvertible denominator/);
A.equal(X.explain(r,{target:'fast-prefix',n:99}).selection,'');
A.match(X.explain(r,{target:'fast-prefix',n:101}).selection,/n = 100/);
A.match(X.explain(r,{target:'fast-nth',n:100n+prime}).selection,/この添字では分母/);
A.equal(X.explain(r,{target:'fast-nth',n:101}).selection,'');
const quad=run(n=>(n-5n)*(n-7n),points.map(n=>n+10n));
A.equal(quad.fast.kind,'rational-values');A.equal(F.rationalValueDomain(quad.fast).firstPole,null);
A.match(C.sequence(quad,'fast-prefix').code,/noninvertible denominator modulo 998244353 in prefix/);
// Quadratic roots are not guessed; only the known invalid endpoint is reported.
A.match(X.explain(quad,{target:'fast-prefix',n:5}).selection,/n = 5/);
A.equal(X.explain(quad,{target:'fast-prefix',n:8}).selection,'');
const changed=r.samplePoints.slice().map((p,i)=>p.n+','+(i===39?'0':p.value)).join('\n');
const failed=S.analyze(changed);A.equal(failed.search.sampleReason,'ratio-holdout');A.equal(failed.fast,null);
console.log('PASS rational sample code domain: origin and later linear field poles, honest usable examples, exact/mod separation and blind holdout');

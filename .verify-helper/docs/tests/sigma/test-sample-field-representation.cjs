'use strict';
const A=require('node:assert/strict'),path=require('node:path');
const load=name=>require(path.resolve(process.argv[2]||__dirname,name));
const S=load('samples.js'),E=load('engine.js'),C=load('code-output.js'),X=load('sigma-explain.js'),F=load('fast-cpp.js');
const M=998244353n,run=(ns,f)=>S.analyze(ns.map(n=>n+','+f(BigInt(n))).join('\n'));
const dense=Array.from({length:48},(_,n)=>n);
const sparse=[0,1,3,6,8,11,12,15,18,19,22,25,27,28,32,33,36,37,41,44,45,47,52,54];
const fact=[1n];for(let n=1n;n<48n;n++)fact.push(fact.at(-1)*n);
const cases=[
 ['polynomial',dense,n=>new E.Q(n,M),'係数'],
 ['quasipolynomial',dense,n=>new E.Q(n%2n?n+1n:2n*n+1n,M),'係数'],
 ['eventual-periodic',dense,n=>n===0n?new E.Q(1n,M):2n+n%3n,'初期値'],
 ['piecewise-polynomial',dense,n=>new E.Q(n<25n?n*n+1n:2n*n+7n,M),'係数'],
 ['sparse-exponential-values',sparse,n=>new E.Q(3n**n,M),'係数'],
 ['p-recursive',dense,n=>new E.Q(fact[Number(n)],M),'初期値'],
];
for(const [kind,ns,f,what] of cases){
 const r=run(ns,f);A.equal(r.fast?.kind,kind,r.sampleNotice);
 A.equal(r.fast.proven,false);A.equal(r.search.sampleReason,'holdout-match');A.match(r.sampleNotice,/未証明/);
 const problem=F.sampleFieldIssue(r);A.match(problem,new RegExp(what+'.*分母.*C\\+\\+ は生成できません'));
 for(const mode of ['fast-nth','fast-prefix']){
  const info=X.explain(r,{target:mode,n:ns[0]});
  A.equal(info.status,'unavailable');A.equal(info.label,'法のコード生成不可');
  A.equal(info.selection,problem);A.match(info.strategy,/厳密有理数で検算に一致/);
  A.match(info.detail,new RegExp(r.search.holdout+' 項で検算'));A.match(info.detail,/証明ではありません/);
  A.throws(()=>C.sequence(r,mode),e=>e.message===problem);
 }
}
const plain=run(dense,n=>new E.Q(n,M));
assertExactAtCancellation(plain);
function assertExactAtCancellation(r){
 A.equal(String(S.candidateEvaluator(r,'exact')(M)),'1');
 A.throws(()=>S.candidateEvaluator(r,'modular'),e=>e.code==='field-coefficients');
}
const valid=run(dense,n=>new E.Q(n+10n,7n));
A.equal(F.sampleFieldIssue(valid),null);A.equal(X.explain(valid,{target:'fast-nth'}).status,'guessed');
A.match(C.sequence(valid,'fast-nth').code,/NOT MATHEMATICALLY PROVEN/);
const bad=run(dense,n=>new E.Q(n+(n===47n?1n:0n),M));
A.equal(bad.fast,null);A.equal(bad.search.sampleReason,'polynomial-holdout');
A.equal(F.sampleFieldIssue(bad),null);A.notEqual(X.explain(bad,{target:'fast-nth'}).label,'法のコード生成不可');
// A polynomial denominator reducing to the zero polynomial is a distinct
// issue, despite having representable integral coefficient literals.
const noRat=run(dense.slice(1),n=>new E.Q(1n,M*(n+1n)));
A.equal(noRat.fast.kind,'rational-values');A.equal(F.sampleFieldIssue(noRat),null);
A.match(X.explain(noRat,{target:'fast-nth'}).selection,/分母が零多項式/);
console.log('PASS exact samples vs field code: six valid fitted shapes stay exact, unavailable coefficient/seed emission, blind holdout and zero-denominator distinction');

'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),E=require(path.join(base,'engine.js')),C=require(path.join(base,'code-output.js'));
const P=998244353n,I64=(1n<<63n)-1n;
const evalPoint=S.candidateEvaluator;
const err=(fn,code)=>assert.throws(fn,e=>e.code===code);
const row=(xs,f)=>xs.map(n=>n+' '+f(BigInt(n))).join('\n');
const span=(start,count)=>Array.from({length:count},(_,i)=>i+start);
const make=(start,count,f)=>S.analyze(row(span(start,count),f),{sampleFormat:'pairs'});
const q=(a,b=1n)=>new E.Q(a,b);
const mod=a=>(a%P+P)%P;
const mpow=(a,n)=>{let r=1n;a=mod(a);for(;n;n>>=1n,a=a*a%P)if(n&1n)r=r*a%P;return r;};
const fieldOracle=v=>mod(v.a)*mpow(v.b,P-2n)%P;
const cases=[
 ['polynomial',0,30,n=>q(3n*n*n-2n*n+1n,5n)],
 ['quasipolynomial',0,48,n=>q((n%3n+1n)*(n*n+n)+2n*n-1n,7n)],
 ['eventual-periodic',17,60,n=>n<20n?q([19n,12n,7n][Number(n-17n)],11n):q([9n,2n,-5n][Number((n-20n)%3n)],7n)],
 ['rational-values',0,36,n=>q(n*n-n+4n,3n*n+5n)],
];
let exact=0,field=0,cpp='',checks='',id=0;
for(const [kind,start,count,oracle] of cases){
 const r=make(start,count,oracle);assert.equal(r.fast?.kind,kind,r.sampleNotice);
 const x=evalPoint(r),m=evalPoint(r,'modular');assert.equal(r.fast.proven,false);
 const name='sample_nth_'+id++;
 cpp+=C.sequence(r,'fast-nth',false,name).code+'\n';
 for(const n of [BigInt(start),BigInt(start+1),BigInt(start+3),99n,998244352n,998244353n,998244354n,1000000000000000123n,I64]){
  const want=oracle(n);
  for(const form of [n,String(n),...(n<=BigInt(Number.MAX_SAFE_INTEGER)?[Number(n)]:[])]){
   assert(x(form).eq(want));assert.equal(m(form),fieldOracle(want));++exact;
  }
  checks+='assert('+name+'('+n+'LL)=='+m(n)+');\n';++field;
 }
 for(const f of [x,m]){
  err(()=>f('-1'),'index-out-of-range');err(()=>f(I64+1n),'index-out-of-range');err(()=>f('9223372036854775808'),'index-out-of-range');
  err(()=>f(1e20),'invalid-index');err(()=>f(1.25),'invalid-index');err(()=>f('1e3'),'invalid-index');err(()=>f('1,4'),'invalid-index');err(()=>f(null),'invalid-index');
  if(start>0)err(()=>f(BigInt(start)-1n),'index-out-of-range');
 }
}
const onlyOneBadBranch=make(0,48,n=>n%2n===0n?q(1n):q(1n,P));
assert.equal(onlyOneBadBranch.fast.kind,'quasipolynomial');
assert.equal(String(evalPoint(onlyOneBadBranch)(20)), '1');
err(()=>evalPoint(onlyOneBadBranch,'modular'),'field-coefficients');
assert.throws(()=>C.sequence(onlyOneBadBranch));
const unrepresentable=make(0,30,n=>q(1n,P*(n+1n)));
assert.equal(unrepresentable.fast.kind,'rational-values');
assert.equal(String(evalPoint(unrepresentable)(36n)),'1/'+(37n*P));
err(()=>evalPoint(unrepresentable,'modular'),'field-zero-denominator');assert.throws(()=>C.sequence(unrepresentable));
const cancellation=make(1,26,n=>q(n,n+P));
assert.equal(cancellation.fast.kind,'rational-values');
assert.equal(String(evalPoint(cancellation)(P)),'1/2');
err(()=>evalPoint(cancellation,'modular')(P),'field-pole');
assert.equal(evalPoint(cancellation,'modular')(P+1n),1n);
const truePole=make(0,16,n=>q(1n,n-16n));
err(()=>evalPoint(truePole)(16n),'exact-pole');err(()=>evalPoint(truePole,'modular')(16n),'field-pole');
assert.equal(String(evalPoint(truePole)(16n+P)),'1/'+String(P));err(()=>evalPoint(truePole,'modular')(16n+P),'field-pole');
cpp+=C.sequence(cancellation,'fast-nth',false,'sample_bad_mod').code+'\n';
checks+='must_throw([&]{sample_bad_mod(998244353LL);});\n';++field;
const ambiguous=S.analyze(row(Array.from({length:18},(_,j)=>2*j).concat([37,39,41,43,45,47]),n=>2n**n));
assert.equal(ambiguous.fast,null);err(()=>evalPoint(ambiguous),'ambiguous');
const noFit=S.analyze('0,0\n1,1\n2,2\n3,7');assert.equal(noFit.fast,null);err(()=>evalPoint(noFit),'no-candidate');
let fib=[0n,1n];while(fib.length<36)fib.push(fib.at(-1)+fib.at(-2));
const recurrence=make(0,36,n=>fib[Number(n)]);assert.equal(recurrence.fast.kind,'rational');err(()=>evalPoint(recurrence),'unsupported-model');
err(()=>evalPoint({mode:'sequence'}),'not-sample-result');err(()=>evalPoint(noFit,'float'),'bad-arithmetic');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-sample-point-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\ntemplate<class F> void must_throw(F f){bool ok=false;try{f();}catch(const std::runtime_error&){ok=true;}assert(ok);}\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2','-Wall','-Wextra','-pedantic-errors',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS 1D point evaluator: '+exact+' exact and field pairs, '+field+' generated C++ parity cases, signed bounds, exact/mod poles, coefficient, ambiguity, and no-fit errors');

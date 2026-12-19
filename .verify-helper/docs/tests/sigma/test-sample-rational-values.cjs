'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(base,'queries.js')),E=require(path.join(base,'engine.js')),C=require(path.join(base,'code-output.js')),X=require(path.join(base,'sigma-explain.js'));
const mod=998244353n;
const make=(rows,o={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:rows.map(([n,v])=>n+' '+v).join('\n'),...o});
const rowsFrom=(xs,f)=>xs.map(n=>[n,f(BigInt(n))]);
// Independent evaluator: direct integer powers and cross multiplication.
const powEval=(coeff,n)=>coeff.reduce((sum,a,i)=>sum+a*n**BigInt(i),0n);
const asQ=(A,B,n)=>new E.Q(powEval(A,n),powEval(B,n));
const norm=x=>(x%mod+mod)%mod;
const powmod=(x,k)=>{let r=1n;x=norm(x);for(;k>0n;k>>=1n,x=x*x%mod)if(k&1n)r=r*x%mod;return r;};
const field=(A,B,n)=>norm(powEval(A,n))*powmod(powEval(B,n),mod-2n)%mod;
let cpp='',checks='',exact=0,generated=0,serial=0;
for(const [A,B,N] of [
 [[1n],[1n,1n],6],
 [[-1n,4n],[11n,0n,2n],20],
 [[9n,8n,7n,-6n,5n,0n,4n],[31n,2n,0n,1n,0n,-1n,3n],72],
 [[-7n,0n,12n,-5n],[4n,1n,-3n,5n],80],
 [[0n,0n,17n],[703n,0n,0n,0n,1n,7n],74]
]){
 const f=n=>asQ(A,B,n),rows=rowsFrom(Array.from({length:N},(_,i)=>4*i+3),f);
 const r=make(rows.slice().reverse(),{maxDegree:6}),p=r.fast;
 assert.equal(p?.kind,'rational-values',r.sampleNotice);
 assert.equal(p.proven,false);assert.equal(r.g,null);assert.equal(r.gf,null);
 assert.deepEqual(p.A.map(x=>x.a),A);assert.deepEqual(p.B.map(x=>x.a),B);
 assert.ok([...p.A,...p.B].every(x=>x.b===1n));
 assert.deepEqual(r.predictions.map(z=>String(z.value)),r.predictions.map(z=>String(f(BigInt(z.n)))));
 for(let n=0n;n<180n;n++){
  assert.ok(E.polyEval(p.A,n).div(E.polyEval(p.B,n)).eq(f(n)));++exact;
 }
 assert.equal(X.explain(r,{target:'fast-nth',n:'9223372036854775807'}).status,'guessed');
 const a='ratio_nth_'+serial,b='ratio_prefix_'+serial++;
 const nth=C.sequence(r,'fast-nth',false,a).code,prefix=C.sequence(r,'fast-prefix',false,b).code;
 for(const code of [nth,prefix]){
  assert.match(code,/NOT MATHEMATICALLY PROVEN/);
  assert.match(code,/Throws if the reduced denominator is zero modulo/);
  assert.doesNotMatch(code,/void ntt\(/);
 }
 cpp+=nth+'\n'+prefix+'\n';
 for(const n of [0n,1n,999n,mod-1n,mod,mod+1n,1000000000000000123n,9223372036854775807n]){
  if(norm(powEval(B,n))===0n)checks+='must_throw([&]{ '+a+'('+n+'LL); });\n';
  else checks+='assert('+a+'('+n+'LL)=='+field(A,B,n)+');\n';
  ++generated;
 }
 checks+='auto values'+serial+'='+b+'(100);\n';
 for(let n=0n;n<=100n;n++){
  checks+='assert(values'+serial+'['+n+']=='+field(A,B,n)+');\n';++generated;
 }
 const bad=rows.slice();bad[bad.length-1]=[bad.at(-1)[0],bad.at(-1)[1].add(1)];
 const rejected=make(bad,{maxDegree:6});assert.equal(rejected.fast,null);
 assert.equal(rejected.g,null);assert.match(rejected.sampleNotice,/再試行/);
}
// Shared factors are removed; a 0/0 fit may not conceal an outlier.
const removable=Array.from({length:25},(_,n)=>[n,n===3?'1/4':(n-3)+'/'+((n-3)*(n+1))]);
const canonical=make(removable);assert.equal(canonical.fast.kind,'rational-values');
assert.deepEqual(canonical.fast.A.map(String),['1']);assert.deepEqual(canonical.fast.B.map(String),['1','1']);
const sparseOutlier=removable.filter(([n])=>n!==9).map(([n,v])=>[n,n===3?'9':v]);
assert.equal(make(sparseOutlier).fast,null);
// Undefined training/holdout points may not be claimed as verified.
const hole=Array.from({length:16},(_,n)=>[n,n===15?'0':'1/'+(n-15)]);
assert.equal(make(hole).fast,null);assert.match(make(hole).sampleNotice,/分母が 0/);
const beforeHole=make(hole.slice(0,15));
assert.deepEqual(beforeHole.predictions.map(p=>[p.n,String(p.value)]),[[15,'null'],[16,'1'],[17,'1/2'],[18,'1/3'],[19,'1/4']]);
cpp+=C.sequence(beforeHole,'fast-nth',false,'has_pole').code+'\n'+C.sequence(beforeHole,'fast-prefix',false,'prefix_pole').code;
checks+='assert(prefix_pole(14).size()==15);must_throw([&]{ prefix_pole(15); });must_throw([&]{ has_pole(15); });assert(has_pole(16)==1);\n';generated+=4;
// Q is nonzero over Q but is the zero polynomial modulo p: refuse generation.
const noField=make(Array.from({length:30},(_,n)=>[n,'1/'+(mod*BigInt(n+1))]));
assert.equal(noField.fast.kind,'rational-values');
assert.equal(X.explain(noField,{target:'fast-prefix'}).status,'unavailable');
assert.throws(()=>C.sequence(noField,'fast-nth'),/零多項式/);
assert.throws(()=>C.sequence(noField,'fast-prefix'),/零多項式/);
// Sparse modular degeneration (mod p) is refused even when exact P/Q at a
// particular n simplifies to an integer. No quotient-by-zero fallback.
const cancellation=make(Array.from({length:24},(_,i)=>i+1).map(n=>[n,n+'/'+(BigInt(n)+mod)]));
assert.equal(cancellation.fast.kind,'rational-values');
cpp+=C.sequence(cancellation,'fast-nth',false,'guard_cancel').code;
checks+='must_throw([&]{ guard_cancel(0); });must_throw([&]{ guard_cancel(998244353LL); });assert(guard_cancel(1)==1);\n';generated+=3;
// Explicit recurrence-only search stays separate and respects sparse input.
assert.equal(make(rowsFrom([1,3,5,7,9,11,13,15],n=>'1/'+(n+1n)),{exactSearch:true}).fast,null);
// A high-degree singleton on a short sample does not win over better evidence.
assert.equal(make(rowsFrom([0,1,2,3,4,5],n=>'1/'+(n+1n))).fast.kind,'rational-values');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-data-ratio-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\ntemplate<class F> void must_throw(F f){bool ok=false;try{f();}catch(const std::runtime_error&){ok=true;}assert(ok);}\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS sample rational values: '+exact+' exact unseen and '+generated+' generated C++ checks; rank, removable/true poles, untouched holdout, field guards');

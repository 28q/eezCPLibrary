'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(base,'queries.js')),S=require(path.join(base,'samples.js')),E=require(path.join(base,'engine.js')),O=require(path.join(base,'optimize.js')),C=require(path.join(base,'code-output.js'));
const range=(l,r)=>Array.from({length:r-l},(_,i)=>l+i);
const run=(xs,y,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:xs.map(n=>[n,y(BigInt(n))].join(',')).join('\n'),...opts});
const xs=range(10,58),T=31n,rat=(a,b=1n)=>new E.Q(a,b);
const f=n=>n<T?rat(n**4n-9n*n+3n,7n):rat(-n*n+5n*n-19n,11n);
const r=run([...xs].reverse(),f);
assert.equal(r.fast?.kind,'piecewise-polynomial',r.sampleNotice);assert.equal(r.fast.proven,false);
assert.deepEqual(r.search.changeInterval,[31,31]);assert.deepEqual(r.search.holdoutRows,[1,3,...range(40,48)]);
assert.equal(r.search.train+r.search.holdout,r.count);
assert.equal(r.fast.left.length,5);assert.equal(r.fast.right.length,3);
for(const v of r.predictions)assert.equal(String(v.value),String(f(BigInt(v.n))));
const exact=S.candidateEvaluator(r),field=S.candidateEvaluator(r,'modular');
const query=[...range(10,115).map(BigInt),998244353n,(1n<<63n)-1n];
for(const n of query){
 assert.equal(String(exact(n)),String(f(n)));assert.equal(field(n),O.residue(f(n)));
}
assert.throws(()=>exact(9),e=>e.code==='index-out-of-range');
for(const p of r.search.holdoutRows){
 const idx=BigInt(xs[p]),bad=run(xs,n=>n===idx?f(n).add(1):f(n));
 assert.equal(bad.search.sampleReason,'piecewise-holdout');assert.equal(bad.fast,null);assert.equal(bad.g,null);
 assert.equal(bad.predictions.length,0);assert.deepEqual(bad.search.changeInterval,[31,31]);
 assert.throws(()=>C.sequence(bad,'fast-nth',false,'bad'));
}
// Threshold choices [30,33] straddle missing inputs; do not choose one using the holdout.
const gap=xs.filter(n=>n<30||n>32);
const a=run(gap,f);assert.equal(a.fast,null);assert.equal(a.search.sampleReason,'piecewise-ambiguous');assert.deepEqual(a.search.changeInterval,[30,33]);
assert.match(a.sampleNotice,/n = 30/);assert.throws(()=>S.candidateEvaluator(a),e=>e.code==='ambiguous');
// L and R agree on every integer in [30,33), so thresholds give the same function on the whole domain.
const eq=n=>rat(n<32n?0n:(n-30n)*(n-31n)*(n-32n));
const e=run(gap,eq);assert.equal(e.fast?.kind,'piecewise-polynomial');assert.deepEqual(e.search.changeInterval,[30,33]);
for(const n of query)assert.equal(String(S.candidateEvaluator(e)(n)),String(eq(n)));
// Enumerate every threshold independently, including gapped observations.
for(let seed=0;seed<32;seed++){
 const t=28+seed%7,d=1+(seed%4),a=2+seed%3;
 const coords=xs.filter(n=>n<25||n>38||(n+seed)%4!==0);
 const oracle=n=>n<BigInt(t)?rat(n**BigInt(d)+BigInt(a),3n):rat(-3n*n-7n,5n);
 const out=run(coords,oracle,{maxDegree:d}),held=new Set(out.search.holdoutRows);
 const valid=range(10,58).filter(t0=>coords.every((n,i)=>held.has(i)||
  (n<t0?rat(BigInt(n)**BigInt(d)+BigInt(a),3n):rat(-3n*BigInt(n)-7n,5n)).eq(oracle(BigInt(n)))));
 assert.deepEqual(out.search.changeInterval,[valid[0],valid.at(-1)]);
 if(valid.length===1){assert.equal(out.fast.kind,'piecewise-polynomial');for(const n of range(10,74))assert.equal(String(S.candidateEvaluator(out)(n)),String(oracle(BigInt(n))));}
 else {assert.equal(out.fast,null);assert.equal(out.search.sampleReason,'piecewise-ambiguous');}
}
const only=run(xs,n=>rat(2n*n*n+7n));assert.equal(only.fast.kind,'polynomial');
const quasi=run(xs,n=>rat(n%2n?n:-n));assert.equal(quasi.fast.kind,'quasipolynomial');
const step=run(xs,n=>rat(n<T?9n:3n));assert.notEqual(step.fast?.kind,'piecewise-polynomial');
assert.notEqual(run(xs,f,{exactSearch:true,maxOrder:1,maxDegree:1}).fast?.kind,'piecewise-polynomial');
assert.notEqual(run(xs,f,{maxDegree:3}).fast?.kind,'piecewise-polynomial');
const modbad=run(xs,n=>n<T?rat(n,998244353n):rat(-n));
assert.equal(String(S.candidateEvaluator(modbad)(20)),String(rat(20n,998244353n)));
assert.throws(()=>S.candidateEvaluator(modbad,'modular'),e=>e.code==='field-coefficients');
assert.throws(()=>C.sequence(modbad,'fast-nth',false,'bad'),/分母/);
let cpp=C.sequence(r,'fast-nth',false,'pieceNth').code+'\n'+C.sequence(r,'fast-prefix',false,'piecePrefix').code;
assert.match(cpp,/NOT MATHEMATICALLY PROVEN/);assert.match(cpp,/eezCPLibrary/);
cpp+='\n#include <cassert>\nint main(){auto p=piecePrefix(114);assert(p.size()==105);\n';
for(const n of query){cpp+='assert(pieceNth('+n+'LL)=='+O.residue(f(n))+');\n';if(n<=114n)cpp+='assert(p['+(n-10n)+']=='+O.residue(f(n))+');\n';}
cpp+='try{pieceNth(9);return 1;}catch(const std::exception&){}try{piecePrefix(9);return 1;}catch(const std::exception&){} }\n';
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-one-change-'));
try{const file=path.join(dir,'t.cpp'),bin=path.join(dir,'t');fs.writeFileSync(file,cpp);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS one-change: two-sided blind checks, uncertain/equivalent thresholds, exact/field and C++ nth/prefix agreement');

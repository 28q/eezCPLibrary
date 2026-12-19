'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(base,'queries.js')), E=require(path.join(base,'engine.js')), O=require(path.join(base,'optimize.js')), C=require(path.join(base,'code-output.js'));
const make=(rows,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:rows.map(([n,v])=>n+' '+v).join('\n'),...opts});
const oracle=(n,p,d)=>{
 const r=n%BigInt(p);
 // Distinct leading coefficients require the full period; mixed signs and denominators.
 const b=r+1n;
 return new E.Q((r&1n?-b:b)*(n**BigInt(d)+2n*n+5n)-3n*r*r,7n);
};
let cpp='',assertions='',comparisons=0;
for(const [m,d] of [[2,0],[3,2],[4,3],[5,4],[8,6]]) {
 // Skip whole blocks of indices. The order of the supplied rows is irrelevant.
 const xs=Array.from({length:16*m},(_,i)=>m*(Math.floor(i/m)*2+2)+(i%m));
 const rows=xs.map(n=>[n,oracle(BigInt(n),m,d)]);
 const r=make(rows.slice().reverse(),{maxDegree:6});
 assert.equal(r.fast?.kind,'quasipolynomial',r.sampleNotice);
 assert.equal(r.fast.period,m);assert.equal(r.fast.proven,false);assert.equal(r.g,null);
 assert.equal(r.polynomial,null);assert.equal(r.search.holdout,8);
 assert.deepEqual(r.predictions.map(v=>v.value.toString()),r.predictions.map(v=>String(oracle(BigInt(v.n),m,d))));
 for(let n=0;n<150;n++){
  assert.ok(E.polyEval(r.fast.branches[n%m],n).eq(oracle(BigInt(n),m,d)));++comparisons;
 }
 const item=C.sequence(r,'fast-nth',false,'nth'+m),prefix=C.sequence(r,'fast-prefix',false,'prefix'+m);
 assert.match(item.code,/NOT MATHEMATICALLY PROVEN/);assert.match(prefix.code,/NOT MATHEMATICALLY PROVEN/);
 cpp+=item.code+'\n'+prefix.code+'\n';
 for(const n of [0n,1n,999n,998244353n,1000000000000000123n,9223372036854775807n])
  assertions+='assert(nth'+m+'('+n+'LL)=='+O.residue(oracle(n,m,d))+');\n';
 for(let n=0;n<110;n++)assertions+='assert(prefix'+m+'(109)['+n+']=='+O.residue(oracle(BigInt(n),m,d))+');\n';
 // An outlier in holdout cannot be repaired by increasing the period.
 const bad=rows.slice();bad[bad.length-1]=[bad.at(-1)[0],bad.at(-1)[1].add(1)];
 const rejected=make(bad,{maxDegree:6});
 assert.equal(rejected.fast,null);assert.equal(rejected.predictions.length,0);assert.match(rejected.sampleNotice,/別の周期/);
}
// Known recurrence & ordinary polynomial regressions stay on their existing routes.
const ordinary=make(Array.from({length:28},(_,n)=>[n,BigInt(n)**3n]));
assert.equal(ordinary.fast.kind,'polynomial');
let fib=[0n,1n];while(fib.length<36)fib.push(fib.at(-1)+fib.at(-2));
assert.notEqual(make(fib.map((x,i)=>[i,x])).fast?.kind,'quasipolynomial');
// Sparse held-out rows all even: the odd formula must not be silently extrapolated.
const indices=Array.from({length:24},(_,n)=>n).concat(Array.from({length:8},(_,i)=>24+2*i));
const absent=make(indices.map(n=>[n,n%2?3:1]));assert.equal(absent.fast,null);
assert.match(absent.sampleNotice,/全剰余/);
// Unsupported modular coefficients still allow exact inference; C++ is refused.
const mod=make(Array.from({length:32},(_,n)=>[n,(n%2?'1':'2')+'/998244353']));
assert.equal(mod.fast.kind,'quasipolynomial');assert.throws(()=>C.sequence(mod,'fast-nth',false,'bad'),/分母/);
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-qpoly-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\nint main(){'+assertions+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS sample quasipolynomial: '+comparisons+' exact unseen comparisons; 580 C++ nth/prefix checks, outliers, missing residues and modulo denominator guards');

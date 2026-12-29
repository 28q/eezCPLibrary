'use strict';
// End-to-end fixture for https://yukicoder.me/problems/no/3866 . The
// predictor sees only consecutive residues and their starting index.
// Neither the exercise nor its solution is a built-in inference rule.
const assert = require('node:assert/strict');
const fs = require('node:fs'), os = require('node:os'), path = require('node:path');
const {execFileSync} = require('node:child_process');
const base = path.resolve(process.argv[2] || (fs.existsSync(path.join(__dirname, 'queries.js')) ?
  __dirname : path.join(__dirname, '../../static/sigma')));
const Q = require(path.join(base, 'queries.js')), C = require(path.join(base, 'code-output.js'));
const P = 998244353n;

// Tiny literal model, independent of both the compressed walk and fitting.
// A state gives the current mate of each person (the singleton maps to
// itself). Move one person to the singleton; BFS counts all shortest paths.
function bfs(n) {
  const size = 2*n-1, initial = Array.from({length:size}, (_,i) => i===size-1 ? i : i^1);
  const key = a => String.fromCharCode(...a), start = key(initial);
  const fifo = [start], seen = new Map([[start, {depth:0, paths:1n}]]);
  let total = 0n;
  for (let i=0; i<fifo.length; ++i) {
    const s=fifo[i], {depth,paths}=seen.get(s), a=Array.from(s,c=>c.charCodeAt(0));
    total+=paths;
    const free=a.findIndex((v,j)=>v===j);
    for(let j=0;j<size;++j) if(j!==free) {
      const other=a[j], b=a.slice();
      b[free]=j; b[j]=free; b[other]=other;
      const t=key(b), prev=seen.get(t);
      if (!prev) { seen.set(t,{depth:depth+1,paths}); fifo.push(t); }
      else if (prev.depth===depth+1) prev.paths+=paths;
    }
  }
  return total % P;
}

// Superpose the initial matching on the current one. Its nontrivial
// components are one open alternating path (b pair-edges) and cycles of
// lengths k measured in pairs. A distance potential is b + sum(k+1) over
// k>=2: a move increases it by at most one, and each non-start state has
// a move decreasing it (shrink a path, or open a nontrivial cycle).
// Thus shortest histories are exactly the moves increasing it by one:
// open an untouched pair (choose either endpoint), or cut off the unique
// cycle of a given size 2<=k<=b at the free end of the path.
// After j distinct original pairs have been opened, factor out the
// 2^j (n-1) falling-factorial j labelings. Counting the remaining shapes
// needs only b: enter from (j-1,b-1), or close from (j,c) for c>=b+2.
function orbitDP(limit) {
  const a=[0n,1n], shapeTotals=[1n]; let prev=[1n];
  for(let j=1;j<limit;++j) {
    const row=Array(j+2).fill(0n); let suffix=0n;
    for(let b=j;b>=0;--b) {
      row[b]=((b ? prev[b-1] : 0n)+suffix)%P;
      suffix=(suffix+row[b+1])%P;
    }
    prev=row; shapeTotals.push(row.reduce((s,t)=>(s+t)%P,0n));
    let ways=1n,ans=1n;
    for(let t=1;t<=j;++t) {
      ways=ways*2n*BigInt(j+1-t)%P;
      ans=(ans+ways*shapeTotals[t])%P;
    }
    a.push(ans);
  }
  return a;
}
const truth=orbitDP(161);
for(let n=2;n<=6;++n) assert.equal(truth[n],bfs(n),'literal BFS at n='+n);
assert.equal(truth[2],3n); assert.equal(truth[7],3771133n);
const start=2, count=75;
const values=truth.slice(start,start+count),lift=P*(10n**98n);
const input=values.map((v,i)=>i%3===0?v-lift:i%3===1?v+lift:v);
const infer=(opts)=>Q.run('',{mode:'samples',sampleMod:String(P),...opts});
const r=infer({sampleFormat:'values',sampleStart:start,samples:input.join(' ')});
assert(r.fast && r.g, r.sampleNotice);
assert.equal(r.fast.proven,false); assert.equal(BigInt(r.modulus),P);
assert.deepEqual(r.seq.map(v=>v.a),values);
assert.deepEqual(r.predictions.map(({n,value})=>[n,value.a]),
  Array.from({length:5},(_,i)=>[start+count+i,truth[start+count+i]]));
const pairs=infer({sampleFormat:'pairs',samples:values.map((v,i)=>(start+i)+','+v).join('\n')});
assert.deepEqual(r.predictions,pairs.predictions);
const corrupt=values.slice(); corrupt[corrupt.length-1]=(corrupt.at(-1)+1n)%P;
const rejected=infer({sampleFormat:'values',sampleStart:start,samples:corrupt.join(' ')});
assert(!rejected.fast); assert(!rejected.predictions.length);

// Exercise the actual public C++ API in both output modes, not a JS
// implementation of the same recurrence. N=169231 is the third published
// example; it and all indices >=77 were not provided to the predictor.
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-matching-'));
try {
  for(const mode of ['fast-nth','fast-prefix']) {
    const name=mode==='fast-nth'?'match_nth':'match_prefix';
    const code=C.sequence(r,mode,false,name).code;
    const points=[2,7,77,81,99,123,161];
    const checks=mode==='fast-nth'
      ? points.map(n=>'assert('+name+'('+n+')=='+truth[n]+');').join('\n')
        +'\nassert('+name+'(169231)==215470201);'
      : 'auto result='+name+'(161); assert(result.size()==160);\n'
        +'const int want[]={'+truth.slice(2).join(',')+'};\n'
        +'for(int i=0;i<160;++i) assert(result[i]==want[i]);';
    const src=path.join(dir,'driver.cpp'),bin=path.join(dir,'driver');
    fs.writeFileSync(src,code+'\n#include <cassert>\nint main(){\n'+checks+'\n}\n');
    execFileSync(process.env.CXX||'c++',['-std=c++17','-O2',src,'-o',bin],{stdio:'inherit',timeout:120000});
    execFileSync(bin,[],{stdio:'inherit',timeout:30000});
  }
  // Optional exhaustive verification, not part of the normal CI budget.
  // From a full checkout: EEZ_SIGMA_FULL_ORACLE=1 node <this test file>
  // A path instead of 1 may identify a checkout containing the daily headers.
  const full=process.env.EEZ_SIGMA_FULL_ORACLE;
  if (full && full !== '0') {
    const repo=path.resolve(full==='1' ? path.join(__dirname,'../../../..') : full);
    const generated=C.sequence(r,'fast-prefix',false,'matching_prediction').code;
    fs.writeFileSync(path.join(dir,'matching-prediction.hpp'),generated);
    const driver=path.join(__dirname,'matching-geodesics-full-oracle.cpp');
    const bin=path.join(dir,'all-matching-inputs');
    execFileSync(process.env.CXX||'c++',['-std=c++20','-O2','-I'+dir,'-I'+repo,driver,'-o',bin],
      {stdio:'inherit',timeout:120000});
    execFileSync(bin,[],{stdio:'inherit',timeout:120000});
  }
} finally { fs.rmSync(dir,{recursive:true,force:true}); }
console.log('PASS modular geodesic counts: literal BFS, orbit DP, unseen terms, public large sample and generated C++.');

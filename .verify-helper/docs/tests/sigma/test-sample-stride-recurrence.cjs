'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const E=require(path.join(base,'engine.js')),Q=require(path.join(base,'queries.js')),O=require(path.join(base,'optimize.js')),S=require(path.join(base,'samples.js')),C=require(path.join(base,'code-output.js'));
const D=require(path.join(base,'sigma-explain.js'));
const rat=(a,b)=>new E.Q(a,b),mod=998244353n,start=113,h=37;
const run=(xs,y,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:xs.map((n,i)=>[n,y(i,n)].join(',')).join('\n'),...opts});
const indices=Array.from({length:42},(_,k)=>start+h*k);
let cpp='',checks='',tested=0;
function sample(w,seed){let seq=seed.map(x=>rat(x,17n));for(let i=w.length;i<104;i++)seq.push(w.reduce((s,x,j)=>s.add(seq[i-w.length+j].mul(x)),rat(0n,1n)));return seq;}
function dot(A,B){return A.map(row=>B[0].map((_,j)=>row.reduce((s,x,i)=>(s+x*B[i][j])%mod,0n)));}
function oracle(w,seed,k){
 if(k<BigInt(w.length))return O.residue(seed[Number(k)]);
 const r=w.length;let A=Array.from({length:r},(_,i)=>i+1===r?w.map(O.residue):Array.from({length:r},(_,j)=>i+1===j?1n:0n));
 let B=seed.map(x=>[O.residue(x)]);
 for(let e=k-BigInt(r)+1n;e;e>>=1n){if(e&1n)B=dot(A,B);A=dot(A,A);}
 return B.at(-1)[0];
}
for(const [coef,seed] of [[[11n],[5n]],[[3n,1n],[7n,-5n]],[[2n,-1n,1n],[3n,9n,-5n]],[[5n,7n,0n,-1n],[12n,-3n,21n,6n]]]){
 const i=seed.length,full=sample(coef,seed),r=run(indices,k=>full[k]);
 assert.equal(r.fast?.kind,'stride-recurrence',r.sampleNotice);
 assert.equal(r.fast.proven,false);assert.equal(r.g,null);assert.equal(r.gf,null);
 assert.deepEqual(r.search.strideDomain,{start,step:h,order:i});assert.equal(r.search.holdout,8);
 assert.match(r.sampleNotice,/間の添字の値は推測しません/);
 assert.deepEqual(r.predictions.map(x=>[x.n,String(x.value)]),full.slice(42,47).map((v,k)=>[start+(42+k)*h,String(v)]));
 assert.equal(D.explain(r,{n:start}).status,'guessed');
 assert.match(D.explain(r,{n:start+1}).selection,/適用範囲外/);
 assert.equal(D.explain(r,{target:'fast-prefix'}).status,'unavailable');
 assert.throws(()=>S.candidateEvaluator(r),e=>e.code==='unsupported-model');
 assert.throws(()=>C.sequence(r,'fast-prefix',false,'no'),/だけに対応/);
 const out=C.sequence(r,'fast-nth',false,'term'+i);
 assert.match(out.code,/eezCPLibrary/);assert.match(out.code,/NOT MATHEMATICALLY PROVEN/);
 assert.match(out.code,/113 \+ 37\*k/);assert.match(out.example,/\(113\)/);
 cpp+=out.code+'\n';
 const last=(1n<<63n)-1n,hs=BigInt(h),st=BigInt(start);
 for(const k of [...Array.from({length:104},(_,j)=>BigInt(j)),1000000023456n,(last-st)/hs]){
  const n=st+hs*k,expected=oracle(coef,full.slice(0,i),k);
  checks+='assert(term'+i+'('+n+'LL)=='+expected+');\n';tested++;
 }
 for(const n of [start-1,start+1,start+h+1])checks+='try{term'+i+'('+n+'LL);return 2;}catch(const std::exception&) {}\n';
 for(const k of [34,36,41]){
  const broken=run(indices,j=>j===k?full[j].add(1):full[j]);
  assert.equal(broken.fast,null);assert.equal(broken.search.sampleReason,'stride-holdout');assert.deepEqual(broken.search.strideDomain,r.search.strideDomain);
 }
 const missing=indices.slice();missing.splice(36,1);
 assert.notEqual(run(missing,(_,n)=>full[(n-start)/h]).fast?.kind,'stride-recurrence');
}
const rank4=sample([5n,7n,0n,-1n],[12n,-3n,21n,6n]);
assert.notEqual(run(indices,k=>rank4[k],{maxOrder:3}).fast?.kind,'stride-recurrence');
assert.notEqual(run(indices,k=>rank4[k],{exactSearch:true}).fast?.kind,'stride-recurrence');
assert.equal(run(indices,(_,n)=>n**3+1).fast.kind,'polynomial');
assert.equal(run(indices,(_,n)=>'1/'+(n+1)).fast.kind,'rational-values');
const alias=run(Array.from({length:36},(_,k)=>3+2*k),k=>4n**BigInt(k));
assert.equal(alias.fast,null);assert.equal(alias.search.exponentialReason,'ambiguous');
assert.equal(alias.search.disambiguation.n,4);
const lead=run(indices,k=>rat(1n,mod**BigInt(k)));
assert.equal(lead.fast.kind,'stride-recurrence');assert.equal(D.explain(lead).status,'unavailable');assert.throws(()=>C.sequence(lead,'fast-nth',false,'bad'),/最高ラグ/);
const badseed=run(indices,k=>rat(11n**BigInt(k),mod));
assert.equal(badseed.fast.kind,'stride-recurrence');assert.equal(D.explain(badseed).status,'unavailable');assert.throws(()=>C.sequence(badseed,'fast-nth',false,'bad'),/分母/);
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-sampled-grid-'));
try{const file=path.join(dir,'t.cpp'),bin=path.join(dir,'t');fs.writeFileSync(file,cpp+'\n#include <cassert>\nint main(){\n'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS regular-grid sample recurrence: '+tested+' generated nth vs independent companion matrix checks, grid and int64 endpoints, no prefix/off-grid code, held-out and modulus rejection');

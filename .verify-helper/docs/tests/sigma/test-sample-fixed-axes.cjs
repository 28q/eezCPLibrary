const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const N=require('./sigma-samples-nd.js'),V=require('./sigma-sample-eval.js'),C=require('./code-output.js');
const M=998244353n,mod=x=>String((x%M+M)%M);
const f=y=>y*y+1n;
const data=(names,rows)=>[names.concat('value').join(','),...rows.map(r=>r.join(','))].join('\n');
const fit=(names,rows)=>N.analyze(data(names,rows),{sampleDimensions:names.length,maxDegree:2});
const rows=Array.from({length:8},(_,y)=>[7,y,f(BigInt(y))]);
const a=fit(['fixed','y'],rows),av=V.evaluator(a);
assert.equal(a.search.reason,'holdout-match');
assert.deepEqual(a.fixedAxes,[{axis:0,value:7}]);
assert.match(a.sampleNotice,/固定.*外を推定しません/);
for(const y of [-1000000007n,-2n,0n,5n,123456789123456789n]){
 assert.equal(String(N.evaluateCandidate(a,[7n,y])),String(f(y)));
 const p=av.evaluate([7n,y]);
 assert.equal(p.exact,String(f(y)));assert.equal(p.modular,mod(f(y)));
}
// F(y) and F(y)+x−7 fit all supplied points, not just the training split.
assert(rows.every(([x,y,v])=>v===f(BigInt(y))+BigInt(x-7)));
assert.notEqual(f(5n),f(5n)+8n-7n);
for(const x of [8n,7n+M,7n-M]){
 assert.throws(()=>av.evaluate([x,5n]),/固定軸 fixed は 7/);
 assert.throws(()=>N.evaluateCandidate(a,[x,5n]),/固定軸 fixed は 7/);
}
const damaged=rows.map(r=>r.slice());damaged[a.search.holdoutRows[0]][2]+=1n;
const bad=fit(['fixed','y'],damaged);
assert.deepEqual(bad.search.holdoutRows,a.search.holdoutRows);
assert.equal(bad.search.reason,'holdout-mismatch');assert.equal(bad.candidate,null);
assert.throws(()=>C.sampleND(bad),/検算を通った.*候補がありません/);
const rev=fit(['fixed','y'],rows.slice().reverse());
assert.deepEqual(rev.fixedAxes,a.fixedAxes);
assert.deepEqual(rev.search.holdoutRows.map(i=>rev.samplePoints[i].coords),a.search.holdoutRows.map(i=>a.samplePoints[i].coords));
const b=fit(['x','y','z'],rows.map(([,y,v])=>[-1_000_000,y,1_000_000,v]));
assert.deepEqual(b.fixedAxes,[{axis:0,value:-1_000_000},{axis:2,value:1_000_000}]);
const bv=V.evaluator(b);
assert.equal(bv.evaluate([-1000000n,100n,1000000n]).exact,'10001');
const batch='x,y,z\r\n-1000000,7,1000000\r\n\r\n-1000000,8,1000001';
assert.throws(()=>V.evaluateBatch(batch,b.variables,bv.evaluate),
 e=>e.line===4&&/^4行目: 固定軸 z は 1000000/.test(e.message));
assert.deepEqual(V.evaluateBatch(batch.replace('1000001','1000000'),b.variables,bv.evaluate)
 .map(p=>p.exact),['50','65']);
for(const pt of [[-999999n,100n,1000000n],[-1000000n,100n,1000001n]])
 assert.throws(()=>bv.evaluate(pt),/固定軸/);
const normal=fit(['x','y'],Array.from({length:16},(_,i)=>[i%4,i>>2,2*(i%4)+(i>>2)]));
assert.deepEqual(normal.fixedAxes,[]);assert.equal(V.evaluator(normal).evaluate([31n,-11n]).exact,'51');
assert.doesNotMatch(C.sampleND(normal).code,/outside this slice|fixed sample axis/);
const ac=C.sampleND(a,false,'fixed2'),bc=C.sampleND(b,false,'fixed3');
assert.match(ac.example,/::fixed2\(7, 4\)/);
assert.match(ac.code,/Fixed sample axes .*fixed = 7/);
assert.match(bc.code,/Fixed sample axes .*x = -1000000, z = 1000000/);
const cc=process.env.CXX||'g++';
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-fixed-axes-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
  fs.writeFileSync(file,ac.code+'\n'+bc.code+`
int main(){
  if(::fixed2(7, 123456789123456789LL)!=${mod(f(123456789123456789n))}) return 1;
  if(::fixed3(-1000000, -100, 1000000)!=10001) return 2;
  for(long long x : {8LL,7LL+998244353LL,7LL-998244353LL}){
    try { ::fixed2(x,5); return 3; } catch(const std::invalid_argument&) {}
  }
  try { ::fixed3(-999999,5,1000000); return 4; } catch(const std::invalid_argument&) {}
  try { ::fixed3(-1000000,5,1000001); return 5; } catch(const std::invalid_argument&) {}
}
`);
  cp.execFileSync(cc,['-std=c++17','-pedantic-errors','-Wall','-Wextra','-Werror','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('Sigma ND singleton-axis domain, blind split, JS and'+(process.env.SIGMA_SKIP_CPP==='1'?' uncompiled':' compiled')+' C++ checks passed');

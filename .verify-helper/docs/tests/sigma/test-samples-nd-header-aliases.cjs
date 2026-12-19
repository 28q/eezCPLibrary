'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const N=require('./sigma-samples-nd.js'),E=require('./engine.js'),V=require('./sigma-sample-eval.js'),C=require('./code-output.js');
const M=998244353n,inv7=(6n*M+1n)/7n;
const f=(y,z)=>new E.Q((1n+BigInt(y)**4n)*(3n+BigInt(z)**4n),7n);
function run(names){
 const rows=Array.from({length:56},(_,i)=>{
  const y=i%7-3,z=(i/7|0)-2;return [7,y,z,f(y,z)].join(',');
 });
 return N.analyze([names.map(s=>'"'+s+'"').concat('"value"').join(','),...rows].join('\r\n'),{sampleDimensions:3,maxDegree:4});
}
const names=['errno','argument_0','size_t'],r=run(names);
A.deepEqual(r.variables,names);
A.deepEqual(r.fixedAxes,[{axis:0,value:7}]);
A.equal(r.search.holdoutStatus,'matched');A.equal(r.search.holdout,14);
A.equal(r.candidate.kind,'separable');A.equal(r.candidate.proven,false);
A.ok(r.samplePoints.some(p=>p.value.b===1n));A.ok(r.samplePoints.some(p=>p.value.b===7n));
const out=C.sampleND(r,true,'fit_compiled');
A.equal(out.signature,'int fit_compiled(long long argument_0_, long long argument_0, long long argument_2)');
A.match(out.code,/Input columns: errno, argument_0, size_t/);
A.match(out.code,/fixed sample axis: errno = 7/);
A.match(out.code,/NOT MATHEMATICALLY PROVEN/);A.doesNotMatch(out.code,/long long errno/);
const normal=C.sampleND(run(['fixed','row','col']),false,'portable_fit');
A.equal(normal.signature,'int portable_fit(long long fixed, long long row, long long col)');
const other=C.sampleND(run(['row','errno','argument_1']),false,'fit_other');
A.equal(other.signature,'int fit_other(long long row, long long argument_1_, long long argument_1)');
A.match(other.code,/Input columns: row, errno, argument_1/);
A.throws(()=>C.sampleND(r,false,'errno'),/標準ヘッダーと衝突/);
const model=V.evaluator(r);
A.equal(model.codeAvailable,true);A.equal(model.evaluate([7n,1n,1n]).exact,'8/7');
A.match(V.csv(names,[model.evaluate([7n,1n,1n])]),/^errno,argument_0,size_t,/);
for(const n of [8n,7n+M])A.throws(()=>model.evaluate([n,1n,1n]),/固定軸 errno は 7/);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-nd-header-alias-'));
 try{
  const file=path.join(tmp,'main.cpp'),bin=path.join(tmp,'main'),program=out.code;
  fs.writeFileSync(file,program);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-pedantic-errors','-Wall','-Wextra','-Werror','-O2',file,'-o',bin],{stdio:'inherit'});
  for(const [y,z] of [[1n,1n],[-3n,5n],[-9223372036854775808n,9223372036854775807n]]){
   const want=f(y,z),residue=String((want.a%M)*(want.b===1n?1n:inv7)%M);
   const got=cp.execFileSync(bin,[],{encoding:'utf8',input:[7,y,z].join(' ')+'\n'}).trim();
   A.equal(got,residue);A.equal(model.evaluate([7n,y,z]).modular,residue);
  }
  for(const n of [8n,7n+M]){
   const got=cp.spawnSync(bin,[],{encoding:'utf8',input:n+' 1 1\n'});
   A.equal(got.status,1);A.equal(got.stdout,'');A.match(got.stderr,/fixed sample axis: errno = 7/);
  }
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS ND output header aliases: errno macro, typedef/alias collisions, original CSV labels and fixed bounds, exact/mod and emitted C++17 main');

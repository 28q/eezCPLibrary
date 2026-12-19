'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=process.argv[2]?path.resolve(process.argv[2]):__dirname;
const Q=require(path.join(base,'queries.js')),E=require(path.join(base,'engine.js')),O=require(path.join(base,'optimize.js')),C=require(path.join(base,'code-output.js')),X=require(path.join(base,'sigma-explain.js'));
const make=(rows,opts={})=>Q.run('',{mode:'samples',sampleFormat:'pairs',samples:rows.map(([n,v])=>n+' '+v).join('\n'),...opts});
const at=(model,n)=>{
 const offset=BigInt(n)-BigInt(model.start);
 let i=0,start=BigInt(model.head.length);
 if(offset<start)return model.head[Number(offset)];
 for(const v of model.loop){if((offset-start)%BigInt(model.loop.length)===BigInt(i))return v;i++;}
 throw Error('unreachable');
};
const value=(n,s=5)=>new E.Q(BigInt(n),BigInt(s));
let cpp='',checks='',generated=0,exact=0;
for(const [id,start,len,period,sparse] of [[1,0,3,1,false],[2,13,1,2,true],[3,17,4,3,false],[4,999700,3,5,true],[5,100,32,8,false]]){
 const model={start,head:Array.from({length:len},(_,i)=>value(30-i)),loop:Array.from({length:period},(_,j)=>value((j%2?-1:1)*(j+1),7))};
 const count=len+period*20+20;
 const contiguous=Array.from({length:count},(_,i)=>start+i);
 const xs=sparse?contiguous.filter((n,i)=>i<len+2*period||i>=count-8||Math.floor((i-len)/period)%2===1):contiguous;
 const rows=xs.map(n=>[n,at(model,n)]);
 const result=make(rows.slice().reverse()),plan=result.fast;
 assert.equal(plan?.kind,'eventual-periodic',result.sampleNotice);
 assert.equal(plan.start,start);assert.equal(plan.begin,start+len);assert.equal(plan.period,period);assert.equal(plan.proven,false);
 assert.deepEqual(plan.seeds.map(String),model.head.map(String));assert.deepEqual(plan.tail.map(String),model.loop.map(String));
 assert.equal(result.gf.proven,false);assert.match(result.gf.formula,/1 − x/);
 assert.equal(result.g,null);assert.equal(result.search.holdout,8);assert.match(result.sampleNotice,/開始位置も推測/);
 assert.deepEqual(result.predictions.map(x=>String(x.value)),result.predictions.map(x=>String(at(model,x.n))));
 assert.equal(X.explain(result,{target:'fast-nth',n:'9223372036854775807'}).status,'guessed');
 for(let n=start;n<start+210;n++){
  const got=n<plan.begin?plan.seeds[n-plan.start]:plan.tail[(n-plan.begin)%plan.period];
  assert.ok(got.eq(at(model,n)));++exact;
 }
 const a='periodic_nth_'+id,b='periodic_prefix_'+id;
 for(const [name,mode] of [[a,'fast-nth'],[b,'fast-prefix']]){
  const out=C.sequence(result,mode,false,name).code;
  assert.match(out,/NOT MATHEMATICALLY PROVEN/);
  assert.doesNotMatch(out,/bostan_mori|void ntt\(/);
  cpp+=out+'\n';
 }
 for(const n of [BigInt(start),BigInt(start+len-1),BigInt(start+len),998244353n,1000000000000000123n,9223372036854775807n]){
  checks+='assert('+a+'('+n+'LL)=='+O.residue(at(model,n))+');\n';++generated;
 }
 checks+='auto seq'+id+'='+b+'('+(start+109)+');assert(seq'+id+'.size()==110);\n';++generated;
 if(start>0){
  checks+='must_throw([&]{ '+a+'('+(start-1)+'); });must_throw([&]{ '+b+'('+(start-1)+'); });\n';generated+=2;
 }
 for(let n=start;n<start+110;n++){
  checks+='assert(seq'+id+'['+(n-start)+']=='+O.residue(at(model,n))+');\n';++generated;
 }
 const bad=rows.slice();bad[bad.length-1]=[bad.at(-1)[0],value(523)];
 const rejected=make(bad);assert.equal(rejected.fast,null);assert.equal(rejected.predictions.length,0);assert.match(rejected.sampleNotice,/再試行/);
}
// Each heldout point matches its class, but one class is never observed.
const onlyEven=Array.from({length:32},(_,i)=>i).concat(Array.from({length:8},(_,i)=>32+2*i));
const f=n=>n<3?10+n:(n%2?2:1);
assert.equal(make(onlyEven.map(n=>[n,f(n)])).fast,null);
assert.match(make(onlyEven.map(n=>[n,f(n)])).sampleNotice,/覆わない/);
// A missing transient point cannot silently fabricate the emitted prefix.
assert.notEqual(make(Array.from({length:50},(_,i)=>i).filter(n=>n!==1).map(n=>[n,f(n)])).fast?.kind,'eventual-periodic');
// There are two incompatible ways (p=2 and p=3) to continue this sparse data.
// No heldout points may be used as a tie-break for deciding on either.
const ambiguous=[0,1,2,3,...Array.from({length:140},(_,i)=>i+4).filter(n=>[0,4,5].includes(n%6))];
const amb=make(ambiguous.map(n=>[n,n<4?10+n:n%2]),{maxDegree:0});
assert.equal(amb.fast,null);assert.match(amb.sampleNotice,/絞り込めません/);
// Pure periodic / polynomial routes preserve their own fast paths.
const steady=Array.from({length:48},(_,n)=>[n,n%2?1:4]);
assert.equal(make(steady).fast.kind,'quasipolynomial');
assert.equal(make(steady.map(([n])=>[n,n*n])).fast.kind,'polynomial');
assert.notEqual(make(steady,{exactSearch:true,maxOrder:2,maxDegree:0}).fast?.kind,'eventual-periodic');
const fromFormula=Q.run('fibonacci(n)',{mode:'sequence',count:40,start:0});
assert.equal(fromFormula.fast.proven,true);
const noField=make(Array.from({length:42},(_,n)=>[n,n===0?'1/998244353':2+(n%3)]));
assert.equal(noField.fast.kind,'eventual-periodic');assert.throws(()=>C.sequence(noField,'fast-nth'),/分母/);
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-eventual-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\ntemplate<class F> void must_throw(F f){bool ok=false;try{f();}catch(const std::runtime_error&){ok=true;}assert(ok);}\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS eventually periodic samples: '+exact+' exact and '+generated+' generated C++ checks, ambiguity, missing residue, sparse validation, proven-expression preference');

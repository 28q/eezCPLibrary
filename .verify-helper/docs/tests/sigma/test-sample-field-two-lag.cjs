'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const runner=require(path.join(base,'queries.js')),C=require(path.join(base,'code-output.js')),M=require(path.join(base,'modular.js'));
const fit=(values,start,p,opts={})=>runner.run('',{mode:'samples',sampleFormat:'values',samples:values.join(' '),sampleStart:start,sampleMod:String(p),...opts});
const norm=(x,p)=>(x%p+p)%p;
function inverse(x,p){let a=p,b=norm(x,p),u=0n,v=1n;while(b){const t=a/b;[a,b]=[b,a%b];[u,v]=[v,u-t*v];}if(a!==1n)throw Error('oracle pole');return norm(u,p);}
const seeds=[5n,3n,11n,17n];
// Independent product formula along each residue class, one inverse per
// answer by extended Euclid. No recurrence discovery, Gaussian elimination,
// or production arithmetic is shared with the oracle.
function oracle(k,r,start,A,B,p){
 const evalP=(cs,n)=>norm(cs.reduce((s,c,i)=>s+c*n**BigInt(i),0n),p);
 let u=seeds[k%r],v=1n;
 for(let i=k%r;i<k;i+=r){const n=BigInt(i+start);u=u*evalP(A,n)%p;v=v*evalP(B,n)%p;}
 return u*inverse(v,p)%p;
}
const unit=[1n],cubic=[1n,2n,3n,4n],linear=[17n,3n];
let source='',checks='',nChecks=0;
for(const [r,start,A,B,l,p] of [
 [1,7,cubic,unit,12,998244353n],
 [2,11,unit,cubic,14,1000000007n],
 [3,19,cubic,linear,17,998244353n],
 [4,27,linear,cubic,21,2147483647n],
]){
 const expected=k=>oracle(k,r,start,A,B,p);
 const input=Array.from({length:l},(_,i)=>expected(i)-(i%2?p:0n));
 const res=fit(input,start,p),g=res.g;
 assert.equal(g?.family,'field-two-lag');assert.equal(g.proven,false);
 assert.deepEqual([g.order,...g.lagDegrees],[r,A.length-1,B.length-1]);assert(res.search.holdout>=r);
 assert(g.p.slice(1,r).every(row=>row.length===1&&row[0].zero()));
 for(const t of res.predictions)assert.equal(t.value.a,expected(t.n-start));
 assert.equal(res.predictions.length,5);
 assert.throws(()=>C.sequence(res,'recurrence'),/厳密値/);
 const head='two_lag_nth_'+r,pre='two_lag_prefix_'+r;
 source+=C.sequence(res,'fast-nth',false,head).code+C.sequence(res,'fast-prefix',false,pre).code;
 for(const k of [0,r,l-1,l,l+50,900]){
  checks+='assert('+head+'('+(start+k)+')=='+expected(k)+');\n';++nChecks;
 }
 checks+='auto v'+r+'='+pre+'('+(start+64)+');assert(v'+r+'.size()==65);\n';
 for(let k=0;k<=64;k++){checks+='assert(v'+r+'['+k+']=='+expected(k)+');\n';++nChecks;}
 // Perturb each held-out observation independently. Neither the frozen
 // candidate nor the attempt count is permitted to depend on these values.
 for(let k=res.search.train;k<l;k++){
  const bad=input.slice();bad[k]+=1n;
  const rejected=fit(bad,start,p);
  assert.equal(rejected.g,null);assert.equal(rejected.fast,null);assert.deepEqual(rejected.predictions,[]);
  assert.equal(rejected.search.attempts,res.search.attempts);
 }
 assert.equal(fit(input,start,p,{maxAttempts:1}).g,null);
 const {train}=res.search;
 assert.equal(M.fieldRecurrence(input.slice(0,train).map(y=>Number(norm(y,p))),start,r,Math.max(A.length,B.length)-1,Number(p),Date.now()+5000),null);
}
// The ratio 1/((n-15)(n+2)(n+7)) becomes singular just outside input.
const p=998244353n,den=[-210n,-121n,-6n,1n],start=0,r=2,l=15;
const input=Array.from({length:l},(_,k)=>oracle(k,r,start,unit,den,p));
const pole=fit(input,start,p);assert.equal(pole.g?.family,'field-two-lag');
assert.deepEqual(pole.predictions.map(t=>t.n),[15,16]);assert.match(pole.sampleNotice,/停止/);
assert.equal(M.fieldTwoLag(Array(20).fill(0),0,2,2,1,101,Date.now()+5000),null);
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-two-lag-'));
try{
 const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
 fs.writeFileSync(file,source+'\n#include <cassert>\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
 cp.execFileSync(bin);
}finally{fs.rmSync(tmp,{recursive:true,force:true});}
console.log('PASS field two-lag: 4 sparse shapes, 3 primes, independent holdouts and pole, '+nChecks+' generated nth/prefix values');

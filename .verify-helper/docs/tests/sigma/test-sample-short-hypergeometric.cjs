'use strict';
const assert=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),cp=require('node:child_process'),path=require('node:path');
const base=path.resolve(process.argv[2]||(fs.existsSync(path.join(__dirname,'engine.js'))?__dirname:path.join(__dirname,'../../static/sigma')));
const S=require(path.join(base,'samples.js')),E=require(path.join(base,'engine.js')),M=require(path.join(base,'modular.js')),C=require(path.join(base,'code-output.js'));
const P=998244353n,q=E.q;
const possible=(n,list)=>list.reduce((acc,x)=>acc*(n+x),1n),quartic=n=>possible(n,[2n,3n,4n,5n]),unit=n=>1n;
const fit=(a,start=0,o={})=>S.analyze(a.join(','),{sampleFormat:'values',sampleStart:start,...o});
const seq=(length,start,num,den)=>{let a=q(1),ans=[];for(let t=0;t<length;t++){ans.push(a);const n=BigInt(t+start);if(t+1<length)a=a.mul(num(n)).div(den(n));}return ans;};
const norm=a=>(a%P+P)%P;
const powmod=(a,n)=>{let ret=1n;a=norm(a);for(;n;n>>=1n,a=a*a%P)if(n&1n)ret=ret*a%P;return ret;};
function oracle(target,start,num,den){
 let a=1n,b=1n;for(let i=BigInt(start);i<BigInt(target);i++){a=norm(a*num(i));b=norm(b*den(i));}
 return a*powmod(b,P-2n)%P;
}
let cpp='',checks='',exact=0,generated=0,id=0;
for(const [start,num,den,degrees] of [
 [0,unit,quartic,[0,4]],
 [0,quartic,unit,[4,0]],
 [17,n=>n+1n,quartic,[1,4]],
 [31,quartic,n=>n+1n,[4,1]],
]){
 const values=seq(13,start,num,den),r=fit(values,start);
 const label='ratio_order1_'+id,pre='prefix_order1_'+id++;
 assert.equal(r.fast?.kind,'p-recursive',r.sampleNotice);assert.equal(r.g.family,'short-hypergeometric');
 assert.equal(r.g.order,1);assert.equal(r.g.proven,false);assert.deepEqual(r.g.ratioDegrees,degrees);
 assert.equal(r.search.train,10);assert.equal(r.search.holdout,3);
 assert.equal(r.search.recurrenceReason,'holdout-match');
 assert(r.search.hypergeometricAttempts>0);
 assert.equal(M.fit(values,start,1,4,{holdout:3,trainOnly:true}),null);
 assert.equal(fit(values,start,{exactSearch:true,maxOrder:1,maxDegree:4}).fast,null);
 const longer=seq(45,start,num,den);
 for(const row of r.predictions){assert(row.value.eq(longer[row.n-start]));++exact;}
 for(let i=0;i<longer.length;i++){
  const n=i+start;assert(E.polyEval(r.g.p[1],n).mul(num(BigInt(n))).eq(E.polyEval(r.g.p[0],n).neg().mul(den(BigInt(n)))));++exact;
 }
 cpp+=C.sequence(r,'fast-nth',false,label).code+'\n'+C.sequence(r,'fast-prefix',false,pre).code+'\n';
 for(const n of [start,start+1,start+12,start+13,start+77,start+5000,start+10000]){
  checks+='assert('+label+'('+n+')=='+oracle(n,start,num,den)+');\n';++generated;
 }
 checks+='auto a'+id+'='+pre+'('+(start+100)+');assert(a'+id+'.size()==101);\n';++generated;
 for(let n=start;n<=start+100;n++){checks+='assert(a'+id+'['+(n-start)+']=='+oracle(n,start,num,den)+');\n';++generated;}
 checks+='must_throw([&]{ '+label+'(998244353LL); });\n';++generated;
 if(start){checks+='must_throw([&]{ '+label+'('+(start-1)+'); });\n';++generated;}
 // Changing only heldout (or replacing it with zeros) keeps shape search
 // unchanged and creates no guessed p-recursive result.
 for(const v of [values.at(-1).add(1),q(0)]){
  const rejected=fit([...values.slice(0,-1),v],start);
  assert.equal(rejected.fast,null);assert.equal(rejected.search.recurrenceReason,'holdout-mismatch');
  assert.equal(rejected.search.attempts,r.search.attempts);
  assert.equal(rejected.search.hypergeometricAttempts,r.search.hypergeometricAttempts);
 }
 const earlyZero=values.slice();earlyZero[3]=q(0);
 assert.notEqual(fit(earlyZero,start).g?.family,'short-hypergeometric');
}
const lateDen=n=>possible(n,[-14n,3n,4n,5n]);
const afterPole=fit(seq(13,0,unit,lateDen));
assert.equal(afterPole.g.family,'short-hypergeometric');
assert.deepEqual(afterPole.predictions.map(row=>row.n),[13,14]);
cpp+=C.sequence(afterPole,'fast-nth',false,'expected_pole').code;
checks+='must_throw([&]{ expected_pole(15); });\n';++generated;
const fieldDen=n=>possible(n,[P-14n,3n,4n,5n]);
const fieldPole=fit(seq(13,0,unit,fieldDen));assert.equal(fieldPole.g.family,'short-hypergeometric');
cpp+=C.sequence(fieldPole,'fast-nth',false,'modular_pole').code;
checks+='must_throw([&]{ modular_pole(15); });\n';++generated;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-hypergeom-'));
try{
 const file=path.join(dir,'all.cpp'),bin=path.join(dir,'all');
 fs.writeFileSync(file,cpp+'\n#include <cassert>\ntemplate<class F> void must_throw(F f){bool ok=false;try{f();}catch(const std::runtime_error&){ok=true;}assert(ok);}\nint main(){'+checks+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});cp.execFileSync(bin);
}finally{fs.rmSync(dir,{recursive:true,force:true});}
console.log('PASS short asymmetric ratio inference: '+exact+' exact & '+generated+' generated C++ checks, rank/sample advantage, frozen holdout, zero/pole and MOD guards');

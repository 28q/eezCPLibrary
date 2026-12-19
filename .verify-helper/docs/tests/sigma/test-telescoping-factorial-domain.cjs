'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),R=require('./rewrite.js'),C=require('./code-output.js'),X=require('./sigma-explain.js');
const fit=(source,options={})=>O.analyze(source,{count:32,maxOrder:1,maxDegree:0,...options});
const bad='sum(factorial(30*max(0,min((k+1)-50,90-(k+1))))-factorial(30*max(0,min(k-50,90-k))),k,0,n)';
const partial=fit(bad),rangeError=/整数 0〜256/;
const fact=n=>{let p=1n;for(let i=1n;i<=BigInt(n);i++)p*=i;return p;};
A.equal(partial.simple.name,'sum');
A.equal(partial.fast,null);
A.equal(X.explain(partial,{target:'fast-nth'}).status,'unavailable');
A.equal(X.explain(partial,{target:'direct'}).status,'conditional');
A.equal(String(E.evaluate(partial.simple,57)),String(fact(240)-1n));
for(const n of [58,59,80,100]) {
 A.throws(()=>E.evaluate(partial.ast,n),rangeError);
 A.throws(()=>E.evaluate(partial.simple,n),rangeError);
 for(const {ast} of R.variants(partial.ast))A.throws(()=>E.evaluate(ast,n),rangeError);
}
A.throws(()=>fit(bad,{start:50}),/n = 58:.*整数 0〜256/);
const eligibility=s=>O.telescopeDomainChecks(E.parse(s,['k','n']),new Set(['k','n']),'k');
for(const s of ['factorial(k/2)','factorial(k*n)','factorial(k*k)','factorial(30*max(0,min(k-50,90-k)))','sum(factorial(j+k),j,0,k)'])
 A.equal(eligibility(s),false,s);
for(const s of ['factorial(k)','factorial(256-k)','factorial(2*k+3)','factorial((3*k+k)/2)','factorial(n/2)','factorial(k+n/2)'])
 A.equal(eligibility(s),true,s);
const controls=[
 ['sum(factorial(k+1)-factorial(k),k,0,n)',255,256],
 ['sum(factorial(2*(k+1)+3)-factorial(2*k+3),k,0,n)',125,126],
 ['sum(factorial(256-(k+1))-factorial(256-k),k,0,n)',255,256],
];
for(const [source,last,beyond] of controls){
 const r=fit(source);
 A.notEqual(r.simple.name,'sum',source);
 for(const n of [0,17,last])A.equal(String(E.evaluate(r.simple,n)),String(E.evaluate(r.ast,n)),source);
 A.throws(()=>E.evaluate(r.simple,beyond),rangeError,source);
 A.throws(()=>E.evaluate(r.ast,beyond),rangeError,source);
}
const known=fit(controls[0][0]);
A.equal(known.fast.proven,true);
A.match(C.sequence(known,'fast-nth').code,/PROVEN: identities/);
// UI example uses the independent hypergeometric antidifference lane.
const preset=fit('sum(k*factorial(k),k,0,n)');
A.equal(preset.fast.proven,true);
for(const n of [0,17,255])A.equal(String(E.evaluate(preset.simple,n)),String(E.evaluate(preset.ast,n)));
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-factorial-telescope-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
  fs.writeFileSync(file,C.sequence(partial,'direct',false,'strict_factorial').code+'\n'+C.sequence(known,'direct',false,'safe_factorial').code+`
int main(){
 if(::strict_factorial(57).str()!="${String(fact(240)-1n)}")return 1;
 if(::safe_factorial(5).str()!="719"||::safe_factorial(255).str()!="${String(fact(256)-1n)}")return 2;
 for(int n:{58,80,100}){
  try{::strict_factorial(n);return 3;}catch(const std::exception&){}
 }
 try{::safe_factorial(256);return 4;}catch(const std::exception&){}
}
`);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS factorial telescope: non-affine interior range error retained, step/offset and nested guards, exact upper endpoints, documented factorial example');

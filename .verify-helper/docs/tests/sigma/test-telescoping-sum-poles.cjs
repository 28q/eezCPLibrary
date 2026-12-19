'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),R=require('./rewrite.js'),C=require('./code-output.js'),X=require('./sigma-explain.js');
const fit=s=>O.analyze(s,{count:32,maxOrder:1,maxDegree:0});
const singular='sum(1/(k+1-80)-1/(k-80),k,0,n)';
const partial=fit(singular);
const rejects=[
 [singular,79],
 ['sum(1/(k+1-80)-1/(k-80),k,2,n+2)',77],
 ['sum(floor(1/(k+1-80))-floor(1/(k-80)),k,0,n)',79],
 ['sum(1/((k+1-80)^2)-1/((k-80)^2),k,0,n)',79],
];
for(const [source,pole] of rejects){
 const r=fit(source);
 A.equal(r.fast,null);A.equal(X.explain(r,{target:'fast-nth'}).status,'unavailable');
 A.equal(X.explain(r,{target:'direct'}).status,'conditional');
 A.doesNotMatch(r.steps.join('\n'),/望遠鏡和|（恒等式）/);
 A.equal(String(E.evaluate(r.ast,pole-1)),String(E.evaluate(r.simple,pole-1)));
 // Both endpoints are finite after the pole, but the original sum isn't.
 for(const n of [pole,pole+1,90]){
  A.throws(()=>E.evaluate(r.ast,n),/ゼロ除算/);
  A.throws(()=>E.evaluate(r.simple,n),/ゼロ除算/);
 }
 A.throws(()=>O.analyze(source,{start:75,count:32}),new RegExp('n = '+pole+': .*ゼロ除算'));
}
// Independent pole eligibility tests: variable sign must be certified,
// not guessed from several values.
const domain=new Set(['k','n']);
for(const s of ['1/(k-80)','1/((k-80)^2)','1/((k+1)*(k-80))','1/sum(1/(k-80),k,-1,n)'])
 A.equal(O.noTelescopingPoles(E.parse(s,['k','n']),domain),false,s);
for(const s of ['1/(k+1)','1/((k+1)*(-k-2))','1/((k-80)^2+1)','1/(-((k-80)^2+1))'])
 A.equal(O.noTelescopingPoles(E.parse(s,['k','n']),domain),true,s);
const controls=[
 'sum(1/((k+1)+1)-1/(k+1),k,0,n)',
 'sum(1/(((k+1)+1)*(-(k+1)-2))-1/((k+1)*(-k-2)),k,0,n)',
 'sum(1/((k+1-80)^2+1)-1/((k-80)^2+1),k,0,n)',
 'sum(factorial(k+1)-factorial(k),k,0,n)',
];
for(const source of controls){
 const r=fit(source);A.notEqual(r.simple.name,'sum');
 for(const n of [0,1,30,78,79,80,90])A.equal(String(E.evaluate(r.simple,n)),String(E.evaluate(r.ast,n)));
}
A.equal(fit(controls[3]).fast.proven,true);
const square=fit(controls[2]);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-telescope-sum-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
  fs.writeFileSync(file,C.sequence(partial,'direct',false,'telescope_strict').code+'\n'+C.sequence(square,'direct',false,'telescope_square').code+`
int main(){
 if(::telescope_strict(78).str()!="-79/80")return 1;
 for(int n:{79,80,90}){
  try{::telescope_strict(n);return 2;}catch(const std::exception&){}
 }
 if(::telescope_square(90).str()!="6279/780922")return 3;
}
`);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS telescoping sum poles: strict interior check, shifted and squared poles, positive-definite / factored denominators, exact and proved controls');

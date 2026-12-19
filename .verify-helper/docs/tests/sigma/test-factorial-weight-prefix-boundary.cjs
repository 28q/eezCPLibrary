'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),C=require('./code-output.js'),X=require('./sigma-explain.js'),D=require('./sigma-math-display.js');
const text='sum(k*factorial(k),k,0,n)',r=O.analyze(text,{count:32});
A.equal(r.simple.name,E.factorialWeightPrefixName);
A.equal(D.project(r.simple).name,'factorialWeightPrefix');
const roundTrip=E.parse(E.format(r.simple)),expected=[];
let factorial=1n,tally=0n;
for(let n=-512;n<=256;n++){
 if(n>0){factorial*=BigInt(n);tally+=BigInt(n)*factorial;}
 expected.push(String(tally));
 for(const ast of [r.ast,r.simple,roundTrip])A.equal(String(E.evaluate(ast,n)),String(tally),'n='+n);
}
for(const n of [-513,257,512,513,new E.Q(-1,2),new E.Q(1,2)]){
 let rawError;
 try{E.evaluate(r.ast,n);}catch(e){rawError=e.message;}
 A.ok(rawError);A.throws(()=>E.evaluate(r.simple,n),e=>e.message===rawError);
}
A.equal(r.fast.kind,'p-recursive');A.equal(r.g.proven,true);A.equal(r.fast.proven,true);
for(const mode of ['fast-nth','fast-prefix'])A.match(C.sequence(r,mode).code,/PROVEN: identities/);
const direct=C.sequence(r,'direct',false,'sum_factorial_exact');
A.deepEqual(direct.directRange,{start:0,end:256});
A.match(X.explain(r,{target:'direct',n:257}).selection,/対応範囲外/);
A.doesNotMatch(X.explain(r,{target:'fast-nth',n:257}).conditions,/0 ≤ n ≤ 256/);
A.match(direct.code,/fn_sigma_factorial_weight_prefix/);
A.doesNotMatch(direct.code,/template<class T> Q range/);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-factorial-weight-prefix-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
  fs.writeFileSync(file,direct.code+`
int main(){
 using namespace eez_sigma_sum_factorial_exact_detail;
 for(int n:{-512,-1,0,1,255,256}){
  Z fact=1,ans=0;
  for(int k=1;k<=n;++k){fact*=k;ans+=fact*k;}
  if(fn_sigma_factorial_weight_prefix(Q(n)).str()!=ans.convert_to<std::string>())return 1;
 }
 for(int n:{-513,257,512,513}){
  try { fn_sigma_factorial_weight_prefix(Q(n));return 2; } catch(const std::exception&) {}
 }
 for(int numerator:{-1,1}){
  try { fn_sigma_factorial_weight_prefix(Q(Z(numerator),Z(2)));return 3; } catch(const std::exception&) {}
 }
 if(::sum_factorial_exact(255).str()!="${expected[255+512]}"||
    ::sum_factorial_exact(256).str()!="${expected[256+512]}")return 4;
 try { ::sum_factorial_exact(257);return 5; } catch(const std::exception&) {}
}
`);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS factorial-weight prefix: raw/optimized agree at all 769 valid integer bounds; rejects invalid and fractional bounds; direct C++ accepts 255/256, existing fast proof retained');

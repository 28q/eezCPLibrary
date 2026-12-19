'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),R=require('./rewrite.js'),C=require('./code-output.js');
const cases=[
 ['n+0*(1/(n-120))',/ゼロ除算/],
 ['n+0*(0*(1/(n-120)))',/ゼロ除算/],
 ['n+0*floor(1/(n-120))',/ゼロ除算/],
 ['n+0*factorial(119-n)',/整数 0〜256/],
 ['n+0*gcd(floor(1/(1+abs(n-120)))/2,1)',/整数が必要/],
 ['sum(0*(1/(k-120)),k,0,n)',/ゼロ除算/],
];
const doAnalyze=(source,opt={})=>O.analyze(source,{count:32,maxOrder:1,maxDegree:0,...opt});
const results=cases.map(([source,reason])=>{
 const r=doAnalyze(source);
 A.notEqual(r.fast?.proven,true,source);
 A.throws(()=>E.evaluate(r.ast,120),reason,source);
 A.throws(()=>E.evaluate(r.simple,120),reason,source);
 A.equal(String(E.evaluate(r.simple,119)),String(E.evaluate(r.ast,119)),source);
 A.throws(()=>doAnalyze(source,{start:100}),new RegExp('n = 120: .*'+reason.source),source);
 return r;
});
const guessed=doAnalyze(cases[0][0],{maxOrder:4,maxDegree:4});
A.notEqual(guessed.fast?.proven,true);
if(guessed.fast)A.match(C.sequence(guessed,'fast-nth').code,/NOT MATHEMATICALLY PROVEN/);
const safe=doAnalyze('n+0*(n*n/7+floor(n/2))');
A.equal(E.format(safe.simple),'n');A.equal(safe.fast.proven,true);
A.match(C.sequence(safe,'fast-nth').code,/PROVEN: identities/);
const norm=R.variants(E.parse('0*(n+2)^3+0/7'))[0];
A.equal(E.format(norm.ast),'0');
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-zero-product-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test');
  const code=[C.sequence(results[0],'direct',false,'strict_div').code,
   C.sequence(results[3],'direct',false,'strict_fn').code,C.sequence(safe,'fast-nth',false,'total_fast').code];
  fs.writeFileSync(file,code.join('\n')+`
int main(){
 if(::strict_div(119).str()!="119"||::strict_div(121).str()!="121"||::strict_fn(119).str()!="119")return 1;
 if(::total_fast(120)!=120)return 2;
 try{::strict_div(120);return 3;}catch(const std::exception&){}
 try{::strict_fn(120);return 4;}catch(const std::exception&){}
}
`);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS strict zero factors: division and restricted primitives remain undefined, displayed samples have no false proof, total polynomial C++ remains proved');

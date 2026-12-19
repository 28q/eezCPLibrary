'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),F=require('./fast-cpp.js'),C=require('./code-output.js'),X=require('./sigma-explain.js');
const MOD=998244353n,options={count:24,maxOrder:1,maxDegree:0};
const both='sum(binomial(2*(n-1),n-1),k,0,-floor(1/(n+1)))';
const scaled='998244353*binomial(2*n,n)/(n+1)';
const fraction='binomial(2*n,n)/(998244353*(n+1))';
let central=1n,catalan=1n;
const expectedCentral=[1n],expectedCatalan=[1n];
for(let n=0n;n<65n;n++){
 central=central*2n*(2n*n+1n)/(n+1n);catalan=central/(n+2n);
 expectedCentral.push(central);expectedCatalan.push(catalan);
}
const cases=[
 [both,n=>n?expectedCentral[n-1]:0n,/偏微分が 0/,true],
 [scaled,n=>MOD*expectedCatalan[n],/偏微分が 0/,false],
 [fraction,n=>new E.Q(expectedCatalan[n],MOD),/初期値の分母/,false],
];
for(const [formula,fn,expectedIssue,singularExact] of cases){
 const r=O.analyze(formula,options);
 A.equal(r.fast.kind,'algebraic');A.ok(r.gf.algebraic);A.equal(r.gf.proven,false);
 A.deepEqual(r.seq.map(String),r.seq.map((_,n)=>String(fn(n))));
 const derivative=r.fast.polynomials[1][0].add(r.fast.polynomials[2][0].mul(r.fast.initial).mul(2));
 A.equal(derivative.zero(),singularExact);
 const issue=F.algebraicFieldIssue(r);A.match(issue,expectedIssue);
 for(const mode of ['fast-nth','fast-prefix']){
  const explanation=X.explain(r,{target:mode,n:0});
  A.equal(explanation.status,'unavailable');A.equal(explanation.label,'法のコード生成不可');A.equal(explanation.selection,issue);
  A.throws(()=>C.sequence(r,mode),e=>e.message===issue);
 }
 A.match(C.sequence(r,'direct').code,/PROVEN: identities/);
}
const control=O.analyze('binomial(2*n,n)/(n+1)',options);
A.equal(control.fast.kind,'algebraic');A.equal(control.fast.proven,false);
A.equal(F.algebraicFieldIssue(control),null);A.equal(X.explain(control).status,'guessed');
const nth=C.sequence(control,'fast-nth',false,'catalan_nth'),prefix=C.sequence(control,'fast-prefix',false,'catalan_prefix');
A.match(nth.code,/algebraic_series/);A.match(prefix.code,/algebraic_series/);
const known=O.analyze('fibonacci(n)',options);A.equal(known.fast.proven,true);A.equal(F.algebraicFieldIssue(known),null);
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-algebraic-branch-'));
 try{
  const file=path.join(tmp,'verify.cpp'),bin=path.join(tmp,'verify');
  const n=expectedCatalan.length-1;
  fs.writeFileSync(file,nth.code+'\n'+prefix.code+`
int main(){
 const int oracle[]={${expectedCatalan.map(v=>String(v%MOD)).join(',')}};
 const auto values=::catalan_prefix(${n});
 if(values.size()!=${n+1})return 1;
 for(int i=0;i<=${n};++i)if(values[i]!=oracle[i]||::catalan_nth(i)!=oracle[i])return 2;
}
`);
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS algebraic FPS: singular exact/field branches and nonrepresentable initial value rejected, observations and proven direct plan retained, nonsingular Newton nth and prefix unchanged');

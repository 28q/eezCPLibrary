'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const E=require('./engine.js'),O=require('./optimize.js'),S=require('./samples.js'),F=require('./fast-cpp.js'),C=require('./code-output.js'),X=require('./sigma-explain.js');
const M=998244353n,normalize=x=>(x%M+M)%M;
function pow(x,n){x=normalize(x);let a=1n;for(;n;n>>=1n,x=x*x%M)if(n&1n)a=a*x%M;return a;}
const exact=(f,options={})=>O.analyze(f,{count:32,maxOrder:1,maxDegree:0,...options});
const fixtures=[
 {src:'998244353^n',terms:[[M,1n,1n]],bias:0n},
 {src:'(998244353/7)^n',terms:[[M,7n,1n]],bias:0n},
 {src:'1+(998244353)^n',terms:[[M,1n,1n]],bias:1n},
 {src:'(998244353/7)^n+2^n+3^n',terms:[[M,7n,1n],[2n,1n,1n],[3n,1n,1n]],bias:0n},
 {src:'2^n',terms:[[2n,1n,1n]],bias:0n},
];
let seed=731;
const next=n=>{seed=(Math.imul(seed,1664525)+1013904223)>>>0;return seed%n;};
for(let i=0;i<27;i++){
 const a=BigInt(1+next(7))*M*(next(2)?-1n:1n),b=BigInt(2+next(13)),c=BigInt(2+next(8))*(next(2)?-1n:1n),d=BigInt(next(19)-9),e=BigInt(1+next(11));
 fixtures.push({src:`${e}*(${a}/${b})^n+(${c})^n+(${d})`,terms:[[a,b,e],[c,1n,1n]],bias:d});
}
const oracle=({terms,bias},n)=>normalize(terms.reduce((z,[a,b,c])=>z+c*pow(a*pow(b,M-2n),n),bias));
const checked=fixtures.map(f=>{
 const r=exact(f.src);
 A.equal(r.fast?.kind,'rational',f.src);A.equal(r.fast.proven,true);
 const part=F.rationalData(r.fast),series=[];
 A.equal(part.Q[0],1n);
 for(let n=0;n<73;n++){
  let value=part.P[n]??0n;
  // Use the full denominator, independently of the C++ dispatch/taps.
  for(let j=1;j<part.Q.length&&j<=n;j++) value-=part.Q[j]*series[n-j];
  series.push(normalize(value));
  A.equal(series[n],oracle(f,BigInt(n)),f.src+' n='+n);
  if(n<32)A.equal(O.residue(r.seq[n]),series[n]);
 }
 for(const mode of ['fast-nth','fast-prefix']) A.notEqual(X.explain(r,{target:mode,n:70}).status,'unavailable');
 return r;
});
A.deepEqual(F.rationalData(checked[0].fast),{P:[1n],Q:[1n],taps:[]});
A.match(X.explain(checked[0],{n:1}).selection,/係数は 0/);
A.equal(F.rationalData(checked[3].fast).Q.length,3);
const scaled={kind:'rational',proven:true,start:0,P:[E.q(2n*M),E.q(M)],Q:[E.q(M),E.q(-2n*M)]};
A.deepEqual(F.rationalData(scaled),{P:[2n,1n],Q:[1n,M-2n],taps:[[1,2n]]});
A.equal(X.explain({fast:scaled},{n:10}).status,'proved');
const bad=exact('(1/998244353)^n');
for(const mode of ['fast-nth','fast-prefix']){
 A.equal(X.explain(bad,{target:mode}).status,'unavailable');
 A.throws(()=>C.sequence(bad,mode),/正規化しても、法 998244353 で係数を表せません/);
}
for(const plan of [{P:[E.q(1)],Q:[E.q(M),E.q(1)]},{P:[E.q(1)],Q:[E.q(0),E.q(1)]}]){
 A.throws(()=>F.rationalData(plan));
 A.equal(X.explain({fast:{kind:'rational',...plan}}).status,'unavailable');
}
const data=Array.from({length:20},(_,n)=>n+',1/'+M**BigInt(n)).join('\n');
const sample=S.analyze(data);
A.equal(sample.fast.kind,'rational');A.equal(sample.search.sampleReason,'holdout-match');
A.match(F.sampleFieldIssue(sample),/係数を表せません/);
A.equal(X.explain(sample).label,'法のコード生成不可');
const goodData=Array.from({length:20},(_,n)=>n+','+M**BigInt(n)).join('\n');
const goodSample=S.analyze(goodData);
A.equal(goodSample.fast.kind,'rational');A.equal(goodSample.search.sampleReason,'holdout-match');
A.equal(F.sampleFieldIssue(goodSample),null);A.equal(X.explain(goodSample).status,'guessed');
if(process.env.SIGMA_SKIP_CPP!=='1'){
 const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-rational-q0-'));
 try{
  const file=path.join(tmp,'test.cpp'),bin=path.join(tmp,'test'),far=[0n,1n,2n,17n,5000n,10n**12n,(1n<<63n)-1n];
  const ids=[0,2,3,5,20],code=[],checks=[];
  for(const i of ids){
   code.push(C.sequence(checked[i],'fast-nth',false,'a'+i).code);
   for(const n of far)checks.push(`if(::a${i}(${n}LL)!=${oracle(fixtures[i],n)})return 1;`);
  }
  for(const i of [0,3]){
   code.push(C.sequence(checked[i],'fast-prefix',false,'pre'+i).code);
   const expected=Array.from({length:40},(_,n)=>oracle(fixtures[i],BigInt(n))).join(',');
   checks.push(`if(::pre${i}(39)!=std::vector<int>{${expected}})return 2;`);
  }
  code.push(C.sequence(bad,'direct',false,'exact_fraction').code);
  checks.push('if(::exact_fraction(2).str()!="1/996491788296388609")return 3;');
  fs.writeFileSync(file,code.join('\n')+'\nint main(){\n'+checks.join('\n')+'\n}\n');
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'});
 }finally{fs.rmSync(tmp,{recursive:true,force:true});}
}
console.log('PASS rational constant-term normalization: 32 exact fixtures, 2336 independent coefficient checks, valid/nonrepresentable sample distinction, generated nth/prefix and strict fractions');

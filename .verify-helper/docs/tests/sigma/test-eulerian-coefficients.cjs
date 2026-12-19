'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),os=require('node:os'),path=require('node:path'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),EU=load('sigma-eulerian-coefficients.js');
const named='eulerian(n,k)',formula='sum((-1)^j*C(n+1,j)*(k+1-j)^n,j,0,k)';
const ea=E.parse(named,null),fa=E.parse(formula,null),P=998244353n;
const norm=x=>(x%P+P)%P,pow=(a,n)=>{let v=1n;for(a=norm(a);n;n>>=1n,a=a*a%P)if(n&1n)v=v*a%P;return v;};
function permutations(n){
 const hist=Array(n+2).fill(0n);
 function put(mask,last,k){
  if(mask===(1<<n)-1){hist[k]++;return;}
  for(let i=0;i<n;i++)if(!(mask>>i&1))put(mask|1<<i,i,k+Number(last>i));
 }
 put(0,-1,0);return hist;
}
let total=0;
for(let n=0;n<=8;n++)for(const [k,answer] of permutations(n).entries()){
 for(const ast of [ea,fa]){A.equal(String(Q.evaluateAt(ast,{n,k})),String(answer));total++;}
}
A.equal(String(Q.evaluateAt(fa,{n:-1,k:2})),'1/3'); // original signed domain remains exact fallback
A.equal(String(Q.evaluateAt(ea,{n:2,k:-1})),'0');
A.equal(String(Q.evaluateAt(ea,{n:0,k:0})),'1');
A.equal(String(Q.evaluateAt(ea,{n:0,k:1})),'0');
A.equal(String(Q.evaluateAt(ea,{n:1000000000000,k:999999999999})),'1');
A.equal(String(Q.evaluateAt(ea,{n:4096,k:1})),String(2n**4096n-4097n));
A.throws(()=>Q.evaluateAt(ea,{n:4097,k:1}),/4096/);
A.throws(()=>Q.evaluateAt(ea,{n:3000,k:513}),/512/);
for(const s of [
 'sum((-1)^j*C(n+1,j)*(k+1-j)^n,j,0,k+1)', // extra 0^0 changes n=0
 'sum((-1)^j*C(n+1,j)*(k+1-j)^n,j,1,k)',
 'sum(C(n+1,j)*(k+1-j)^n,j,0,k)',
 'sum((-1)^j*C(n,j)*(k+1-j)^n,j,0,k)',
 'sum((-1)^j*C(n+1,j)*(k-j)^n,j,0,k)',
 'sum((-1)^k*C(n+1,k)*(k+1-k)^n,k,0,k)',
 'sum((-1)^j*C(n+1,j)*(k+1-j)^j,j,0,k)',
 'sum((-1)^j*C(n+1,j)*(k+1-j)^n*2,j,0,k)',
])A.equal(EU.sumArgs(E.parse(s,null)),null,s);
const formatted=Q.run(formula,{mode:'queries',queries:'0 0\n5 2\n10 4\n1000000000000 3'});
const native=Q.run(named,{mode:'queries',queries:'0 0\n5 2\n10 4\n1000000000000 3'});
for(const q of [native,formatted]){
 A.equal(q.choices[0].id,EU.ID);A.equal(q.choices[0].proven,true);
 A.deepEqual(q.values.slice(0,3).map(x=>String(x.value)),['1','66','1310354']);
 A.match(q.values[3].error,/4096/);
}
const direct=Q.run('sum((-1)^j*C(n+1,j)*(3-j)^n,j,0,2)',{count:26});
const seq=C.sequence(direct,'direct',false,'euler_exact').code;
A.match(seq,/return fn_eulerian/);
// Independent row insertion recurrence. This oracle does not convolve,
// enumerate the inclusion-exclusion terms, or use the reflected index.
function recurrence(N){
 let row=[1n];
 for(let n=1;n<=N;n++){
  const next=Array(n).fill(0n);
  for(let k=0;k<n;k++)next[k]=(BigInt(k+1)*(row[k]||0n)+BigInt(n-k)*(row[k-1]||0n))%P;
  row=next;
 }
 return row;
}
const nDense=520,dp=recurrence(nDense),rows=[];
for(let i=0;i<nDense;i++)rows.push([BigInt(nDense),BigInt(i*67%nDense)]);
const expected=rows.map(x=>String(dp[x[1]]));
const special=[[P-1n,1n],[P-1n,99999n],[P,2n],[P,100000n],[P+1n,25n],[P+1n,P-4n]];
const specialExpected=['1','1','1','1','2','2'];
const lo=(n,k)=>k===1?norm(pow(2n,n)-(n+1n)):
 k===2?norm(pow(3n,n)-(n+1n)*pow(2n,n)+n*(n+1n)/2n):
 norm(pow(4n,n)-(n+1n)*pow(3n,n)+n*(n+1n)/2n*pow(2n,n)-n*(n+1n)*(n-1n)/6n);
for(const n of [P-2n,P-1n,P,P+1n,P*7n+15n,1000000000000n])for(const k of [1,2,3]){
 special.push([n,BigInt(k)],[n,n-1n-BigInt(k)]);specialExpected.push(String(lo(n,k)),String(lo(n,k)));
}
special.push([0n,0n],[0n,1n],[10n,10n],[10n,9n],[1000000000000n,999999999999n],[P,1n]);
specialExpected.push('1','0','0','1','1','1');
const xp=[0n,1n,5n,70n,256n],valueExact=n=>n<3n?0n:3n**n-(n+1n)*2n**n+n*(n+1n)/2n;
const vec=x=>'{'+x.map(q=>'{'+q.map(a=>a+'LL').join(',')+'}').join(',')+'}';
// Three calls use separate inputs to validate both dispatch choices.
const code1=C.queries(native,EU.ID,'queries',false,'euler_named').code;
const code2=C.queries(formatted,EU.ID,'queries',false,'euler_sigma').code;
// Expose counters only in the generated test code, ensuring both dense
// and sparse implementations are actually exercised.
const diagnostic=code1.replace(/if\s*\(use_ntt\)\s*\{/,x=>x+' std::cerr<<"dense\\n";');
A.notEqual(diagnostic,code1);
const batch=Array.from({length:7},(_,i)=>[999999999900n+BigInt(i),262143n]);
const source=[diagnostic,code2,seq,'int main(){'+
 'for(int v:euler_named('+vec(rows)+'))std::cout<<v<<"\\n";for(int v:euler_sigma('+vec(special)+'))std::cout<<v<<"\\n";'+
 'for(int n:{'+xp.join(',')+'})std::cout<<euler_exact(n).str()<<"\\n";int guard=0;'+
 'try{euler_named({{1000000000000LL,262144}});}catch(const std::runtime_error& e){if(std::string(e.what()).find("2^18")!=std::string::npos)guard++;}'+
 'try{euler_named('+vec(batch)+');}catch(const std::runtime_error& e){if(std::string(e.what()).find("120000000")!=std::string::npos)guard++;}'+
 'try{euler_named({{1000000000001LL,2}});}catch(const std::runtime_error&){guard++;}if(guard!=3)return 2;}'].join('\n');
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-eulerian-'));
try{
 const src=path.join(dir,'verify.cpp'),exe=path.join(dir,'verify');fs.writeFileSync(src,source);
 const flags=['-std=c++17','-O2','-fsanitize=undefined','-fno-sanitize-recover=all'];if(process.env.BOOST_INCLUDE)flags.push('-I'+process.env.BOOST_INCLUDE);
 cp.execFileSync(process.env.CXX||'g++',[...flags,src,'-o',exe],{stdio:'inherit'});
 const ret=cp.spawnSync(exe,[],{encoding:'utf8',timeout:20000});A.equal(ret.status,0,ret.stderr||ret.error);
 A.equal(ret.stderr.trim(),'dense');
 const want=expected.concat(specialExpected,xp.map(n=>String(valueExact(n))));
 A.deepEqual(ret.stdout.trim().split(/\s+/),want);
 console.log('PASS Eulerian coefficients: '+total+' permutation enumeration checks; '+want.length+' C++ exact, dense, high-N finite sums, p-crossings and guards.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

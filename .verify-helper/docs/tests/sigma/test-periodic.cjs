'use strict';
const fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process'),assert=require('node:assert/strict');
const E=require('./engine.js'),P=require('./sigma-periodic.js'),Q=require('./queries.js'),C=require('./code-output.js'),QC=require('./query-cpp.js');
const PRIME=998244353n,mod=(a,b)=>(a%b+b)%b,sgn=x=>x%2n===0n?1n:-1n;
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-periodic-'));
let state=325363,checks=0;function rand(n){state=(Math.imul(state,1664525)+1013904223)>>>0;return state%n;}
function sum(lo,hi,f){let r=0n;for(let k=lo;k<=hi;k++)r+=f(k);return r;}
function smallOracle(l,r,m){
 return sum(l-5n,r,k=>(k-l)**2n*mod(3n*k-m,5n)**2n*sgn(k+m));
}
// Independent large-range oracle uses the explicit formulas for the first three nonzero moments,
// not finite differences, Horner, or the optimizer's choice of short/long paths.
function largeOracle(l,r,m){
 let ans=0n;
 for(let t=0n;t<10n;t++){
  const k=l-5n+t;if(k>r)break;
  const n=(r-k)/10n+1n,a=k-l,series=n*a*a+10n*a*n*(n-1n)+100n*n*(n-1n)*(2n*n-1n)/6n;
  ans+=series*mod(3n*k-m,5n)**2n*sgn(k+m);
 }
 return ans;
}
function test(expression,name,variables,samples,oracle,divisor=1n){
 const code=[],expect=[];
 for(let i=0;i<samples.length;i+=128){
  const part=samples.slice(i,i+128);
  const text=part.map(env=>variables.split(' ').map(k=>env[k]).join(' ')).join('\n');
  const result=Q.run(expression,{mode:'queries',variables,queries:text});
  assert.equal(QC.resolvePlan(result,'auto').id,'periodic-polynomial-sum',expression);
  if(!i)code.push(C.queries(result,'auto','queries',false,name).code);
  for(let j=0;j<part.length;j++){
   const env=part[j],actual=result.values[j];const raw=oracle(env);
   const expected=new E.Q(raw,divisor);
   assert.equal(actual.error,null,actual.error);assert.equal(String(actual.value),String(expected));
   if(Object.values(env).every(x=>x<=256n))assert.equal(String(Q.evaluateAt(result.ast,env)),String(expected));
   const residue=mod(raw,PRIME),down=mod(divisor,PRIME);let normalized=residue;
   while(normalized%down)normalized+=PRIME;
   expect.push(String(normalized/down));checks++;
  }
 }
 const points=samples.map(env=>'{'+variables.split(' ').map(k=>env[k]).join(',')+'}').join(',');
 return {code:code[0],run:'if('+name+'({'+points+'})!=std::vector<int>{'+expect.join(',')+'})return 1;'};
}
const cases=[];
try{
 const small=[];
 for(let i=0;i<640;i++)small.push({l:BigInt(rand(202)),r:BigInt(rand(250)),m:BigInt(rand(256))});
 const extremes=[{l:0n,r:10n**12n,m:10n**12n},{l:999999999995n,r:10n**12n,m:999999999996n},{l:999999999998n,r:2n,m:10n**12n}];
 for(const {l,r,m} of small)assert.equal(smallOracle(l,r,m),largeOracle(l,r,m));
 cases.push(test('sum((k-l)^2*mod(3*k-m,5)^2*(-1)^(k+m),k,l-5,r)','mixed_phase','r l m',[...small,...extremes],({l,r,m})=>largeOracle(l,r,m)));
 const points=Array.from({length:350},()=>({n:BigInt(rand(248)),l:BigInt(rand(30)),r:BigInt(rand(256))}));
 cases.push(test('sum(((k-2)*(mod(-k+n,7)-3)*(mod(3*k-1,8)+1)+n^2)/7,k,l-200,r)','product_phase','n l r',points,({n,l,r})=>sum(l-200n,r,k=>(k-2n)*(mod(-k+n,7n)-3n)*(mod(3n*k-1n,8n)+1n)+n*n),7n));
 cases.push(test('sum((3+q)*(-1)^(2*k+q)*mod(64*k-q,64),k,l-20,r-1)','constant_phase','q l r',points.slice(0,256).map(({n,l,r})=>({q:n,l,r})),({q,l,r})=>((r-l+20n)>0n?r-l+20n:0n)*(3n+q)*sgn(q)*mod(-q,64n)));
 cases.push(test('sum(k^8+(-1)^k,k,-50,n)','high_degree','n',Array.from({length:200},(_,i)=>({n:BigInt(i)})),({n})=>sum(-50n,n,k=>k**8n+sgn(k))));
 for(const s of ['sum(mod(k,13)*mod(k,17),k,0,n)','sum(mod(k*k,7),k,0,n)','sum(mod(k,m),k,0,n)','sum(mod(k,0),k,0,n)','sum(mod(k,5)^9,k,0,n)','sum(mod(k,7)/998244353,k,0,n)'])assert.equal(P.match(E.parse(s,null)),null,s);
 assert.equal(String(E.fn('mod',[E.q(-6),E.q(5)])),'4');
 assert.throws(()=>E.fn('mod',[new E.Q(1,2),E.q(5)]),/整数/);
 assert.throws(()=>E.fn('mod',[E.q(4),E.q(-1)]),/正整数/);
 const direct=Q.run('mod(3*n-m,5)',{mode:'queries',queries:'0 7\n3 5',variables:'n m'});
 const standalone=Q.run('mod(n-2,5)',{mode:'sequence',count:24});
 assert.equal(String(standalone.seq[0]),'3');
 cases.push({code:C.queries(direct,'auto','queries',false,'direct_mod').code,run:'if(direct_mod({{0,7},{3,5}})!=std::vector<int>{3,4})return 2;'});
 const bounds=Q.run('sum(mod(k,3),k,n*2,n*2+1)',{mode:'queries',queries:'600000000000\n1'});
 assert.match(bounds.values[0].error,/10¹²/);
 const compiled=path.join(dir,'periodic.exe'),src=path.join(dir,'periodic.cpp');
 fs.writeFileSync(src,cases.map(x=>x.code).join('\n')+'\nint main(){'+cases.map(x=>x.run).join('\n')+'}\n');
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',src,'-o',compiled],{timeout:120000});cp.execFileSync(compiled,[],{timeout:30000});
 console.log('PASS',checks,'independent exact and generated-C++ comparisons, widths through 10^12, direct and difference paths.');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

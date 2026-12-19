'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const E=load('engine.js'),Q=load('queries.js'),C=load('code-output.js'),B=load('sigma-binomial-progression.js');
const P=998244353n,mod=x=>((x%P)+P)%P;
function power(x,n){let r=1n;for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;return r;}
const inverse=x=>power(x,P-2n);
const residue=x=>mod(mod(x.a)*inverse(mod(x.b)));
const evalPoly=(cs,k)=>cs.reduceRight((v,t)=>v*k+BigInt(t),0n);
// Build small rows by Pascal's recurrence (not progression reduction).
const pascal=[[1n]];
for(let n=1;n<=260;n++){
 const p=pascal[n-1];pascal.push(Array.from({length:n+1},(_,i)=>(p[i]||0n)+(p[i-1]||0n)));
}
function exact(n,s,r,base,coeff){
 let res=E.q(0),a=E.q(1);
 for(let j=r,k=0;j<=n;j+=s,k++){
  res=res.add(a.mul(pascal[n][j]*evalPoly(coeff,BigInt(k))));
  a=a.mul(base);
 }
 return res;
}
// Independent high-N oracle: in characteristic P, (1+x)^P=1+x^P.
// With sparse digits, enumerate the actual nonzero binomial terms, not
// the quotient-ring coefficients or factorial moments.
function sparse(n,s,r,base,coeff){
 const top=n/P,low=n%P;
 let sum=0n,cTop=1n;
 for(let i=0n;i<=top;++i){
  let x=i*P,cLow=1n;
  for(let j=0n;j<=low;++j){
   if(x>=r&&(x-r)%s===0n){
    const k=(x-r)/s;sum=mod(sum+evalPoly(coeff,k)*power(base,k)*cTop*cLow);
   }
   cLow=mod(cLow*(low-j)*inverse(j+1n));++x;
  }
  cTop=mod(cTop*(top-i)*inverse(i+1n));
 }
 return sum;
}
// A second high-N oracle tracks ordinary moments of wrap counts in a
// Markov-style DP over choices of the N elements. Tiny dense matrix powers
// allow checking inputs with many nonzero binomial terms and negative base.
function matrix(n,s,r,a,coeff){
 const d=coeff.length,sz=s*d;
 const mul=(u,v)=>Array.from({length:sz},(_,i)=>Array.from({length:sz},(_,j)=>{
  let t=0n;for(let k=0;k<sz;k++)t+=u[i][k]*v[k][j];return t%P;
 }));
 let change=Array.from({length:sz},(_,i)=>Array.from({length:sz},(_,j)=>i===j?1n:0n)),tot=change.map(row=>row.slice());
 for(let i=0;i<s;i++)for(let h=0;h<d;h++){
  if(i<s-1)change[(i+1)*d+h][i*d+h]+=1n;
  else for(let j=0;j<=h;j++)change[h][i*d+j]+=a*pascal[h][j];
 }
 for(;n;n/=2n,change=mul(change,change))if(n%2n)tot=mul(change,tot);
 return mod(coeff.reduce((v,c,h)=>v+BigInt(c)*tot[r*d+h][0],0n));
}
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-binomial-progression-'));
const wants=[];let code='',main='int main(){\n',exactCount=0;
function test({expr,name,vars,rows,oracle,exactAt}){
 for(let i=0;i<rows.length;i+=128){
  const batch=rows.slice(i,i+128);
  const r=Q.run(expr,{mode:'queries',variables:vars,queries:batch.map(x=>x.join(' ')).join('\n')});
  A.equal(r.choices[0]?.id,B.ID,expr);
  if(i===0){
   const compiled=C.queries(r,'auto','queries',false,name);
   A.match(compiled.code,/bp_square/);A.match(compiled.code,/28q.github.io\/eezCPLibrary/);
   code+=compiled.code+'\n';
  }
  for(let j=0;j<batch.length;j++){
   const row=batch[j],x=exactAt(row);
   if(x!==null){A.equal(String(r.values[j].value),String(x),expr+': '+row);++exactCount;}
   else A.match(r.values[j].error,/2048/,expr+': '+row);
   wants.push(String(x===null?oracle(row):residue(x)));
  }
  main+='for(auto v:'+name+'({'+batch.map(row=>'{'+row.map(x=>x+'LL').join(',')+'}').join(',')+'})) std::cout<<v<<"\\n";\n';
 }
}
try{
 const tri=[];for(let n=0;n<=38;++n)for(let r=0;r<3;++r)for(const a of [0,1,2,998244352,998244353])tri.push([n,r,a]);
 tri.push([20,1,2],[0,1,0],[20,1,2],[2048,2,0],[1000000000000,2,0]);
 const triWeights=[3,-2,1];
 test({expr:'sum((k^2-2*k+3)*a^k*C(n,3*k+r),k,0,n)',name:'twisted',vars:'n r a',rows:tri,
  exactAt:([n,r,a])=>a===0&&n>260?E.q(3n*(r===0?1n:r===1?BigInt(n):BigInt(n)*(BigInt(n)-1n)/2n)):exact(n,3,r,E.q(a),triWeights)});
 const Qhi=[];
 for(const top of [1n,2n,11n,1001n])for(const lo of [0n,1n,17n])for(const r of [0,1,32,63])Qhi.push([Number(top*P+lo),r]);
 const hiWeights=[-2,7,0,0,0,0,0,0,1];
 test({expr:'sum((-k+7*k+k+k^8-2)*(-2)^k*C(n,r+64*k),k,0,floor((n-r)/64))',name:'sparse_high',vars:'n r',rows:Qhi,
  exactAt:()=>null,oracle:([n,r])=>sparse(BigInt(n),64n,BigInt(r),P-2n,hiWeights)});
 const exactRatRows=[];for(let n=0;n<=150;++n)exactRatRows.push([n]);
 test({expr:'sum((2-k)*(1/3)^k*C(n,2*k),k,0,floor(n/2))',name:'rational',vars:'n',rows:exactRatRows,
  exactAt:([n])=>exact(n,2,0,E.q(1).div(3),[2,-1])});
 const denseRows=[[Number(P-1n),0],[Number(P),1],[Number(P+1n),2],[1000000000000,1],[1000000000000,0],[1000000000000,2],[1000000000000,1]];
 test({expr:'sum((1-2*k+k^2)*C(n,3*k+r)*(-1)^k,k,0,n)',name:'dense_high',vars:'n r',rows:denseRows,
  exactAt:()=>null,oracle:([n,r])=>matrix(BigInt(n),3,r,P-1n,[1,-2,1])});
 const plain=[];for(let n=0;n<50;++n)plain.push([n,n%5]);
 test({expr:'sum(C(n,i*5+r),i,0,n)',name:'unweighted',vars:'n r',rows:plain,
  exactAt:([n,r])=>exact(n,5,r,E.q(1),[1])});
 for(const bad of ['sum(C(n,3*k+3),k,0,n)','sum(C(n,3*k+r),k,1,n)','sum(C(n,3*k+r),k,0,n-1)',
  'sum(C(n,3*k+r),k,0,floor(n/3))','sum(C(n,65*k),k,0,n)','sum((k/998244353)*C(n,7*k),k,0,n)',
  'sum((1/(k+1))*C(n,3*k),k,0,n)','sum(k^9*C(n,3*k),k,0,n)','sum((a/2)^k*C(n,3*k),k,0,n)',
  'sum(C(n,3*k+r)*C(n,k),k,0,n)','sum(C(n,3*k-r),k,0,n)','sum(C(n,n*k),k,0,n)']){
  A.equal(B.match(E.parse(bad,null)),null,bad);
 }
 const badR=Q.run('sum(C(n,5*k+r),k,0,n)',{mode:'queries',variables:'n r',queries:'0 5'});
 A.match(badR.values[0].error,/0 ≤ r < 5/);
 main+='bool threw=false;try{unweighted({{0,5}});}catch(const std::runtime_error&){threw=true;}if(!threw)return 2;\n}\n';
 const file=path.join(tmp,'generated.cpp'),exe=path.join(tmp,'generated');
 fs.writeFileSync(file,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/),wants);
 console.log('PASS binomial progression:',wants.length,'compiled values,',exactCount,'exact previews; dense and sparse high N, rational twists, and domain guards');
}finally{fs.rmSync(tmp,{recursive:true,force:true});}

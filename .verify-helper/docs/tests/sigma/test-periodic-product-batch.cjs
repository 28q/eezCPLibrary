'use strict';
const A=require('node:assert/strict'),fs=require('node:fs'),path=require('node:path'),os=require('node:os'),cp=require('node:child_process');
const load=f=>require(path.resolve(process.argv[2]||__dirname,f));
const Q=load('queries.js'),C=load('code-output.js');
const P=998244353n,mod=(x,p=P)=>(x%p+p)%p;
function power(x,n){let r=1n;for(;n;n/=2n,x=x*x%P)if(n%2n)r=r*x%P;return r;}
const fifth=power(5n,P-2n);
const formula='prod((2+mod(a*j+u,61)^2+mod(j+2*u,61)^2)/5,j,l-10,r-10)';
function periodicOracle(a,l,r,u){
 a=BigInt(a);l=BigInt(l)-10n;r=BigInt(r)-10n;u=BigInt(u);
 if(l>r)return 1n;
 const width=r-l+1n,full=width/61n,extra=width%61n;
 let cycle=1n,tail=1n;
 for(let j=0n;j<(full?61n:extra);++j){
  let k=l+j;
  const t=mod(a*k+u,61n),s=mod(k+2n*u,61n);
  const v=mod((2n+t*t+s*s)*fifth);
  cycle=cycle*v%P;if(j<extra)tail=tail*v%P;
 }
 return power(cycle,full)*tail%P;
}
// Independent insertion DP, via differences of exact prefixes modulo P.
// The test below chooses an inversion range for which the generated plan
// takes the FPS branch, then adds the independently checked periodic value.
function prefixDP(n,k){
 let p=Array(k+2).fill(1);p[0]=0;
 for(let i=2;i<=n;i++){
  const q=Array(k+2).fill(0);
  for(let j=1;j<=k+1;j++)q[j]=(p[j]-p[Math.max(0,j-i)]+q[j-1]+998244353)%998244353;
  p=q;
 }
 return p.slice(1).map((v,i)=>BigInt((v-p[i]+998244353)%998244353));
}
// Sparse independent coefficient oracle for checking the different dense
// NTT branch when N>=K. The periodic leaf has identical rows in that batch.
function coefficientOracle(n,k){
 const inverse=[0n,1n],b=[1n];
 for(let i=2;i<=k;++i)inverse[i]=mod(-(P/BigInt(i))*inverse[Number(P%BigInt(i))]);
 for(let i=1;i<=k;++i)b[i]=mod(b[i-1]*(n+BigInt(i-1))*inverse[i]);
 return x=>{
  let s=0n;const w=Math.ceil(Math.sqrt(x))+1;
  for(let j=-w;j<=w;++j){
   const i=j*(3*j-1)/2;if(i<=x)s+=(j%2?-1n:1n)*b[x-i];
  }
  return mod(s);
 };
}
const dir=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-periodic-batch-')),want=[];
let code='',main='int main(){\n';
function make(expr,name,vars,plan,items){
 const available=items.map(x=>x[0]);
 const result=Q.run(expr,{mode:'queries',variables:vars,queries:available.slice(0,128).map(row=>row.join(' ')).join('\n')});
 A.equal(result.choices[0]?.id,plan);
 const s=C.queries(result,'auto','queries',false,name).code;
 A.match(s,/const auto & prev = qs\[q.id - 1\]/);
 code+=s+'\n';
 if(available.length){
  main+='for(auto x:'+name+'({'+available.map(row=>'{'+row.map(a=>a+'LL').join(',')+'}').join(',')+'}))std::cout<<x<<"\\n";\n';
  want.push(...items.map(([,out])=>String(out)));
 }
}
try{
 const small=[[0,1,0,2],[4,2,2,3],[2,1,62,3],[2,1,62,3],[2,1,62,4],[2,1,63,4],[3,1,63,4],
  [61,0,1_000_000_000_000,5],[61,0,1_000_000_000_000,5],[3,1,63,4],[5,7,5,2]];
 make(formula,'periodic_fast','a l r u','periodic-finite-product',small.map(row=>[row,periodicOracle(...row)]));
 const p=prefixDP(400,6000),half=400*399/2,a=4,l=3,r=1000000000000,u=7;
 const rows=[0,1,4,4000,5995,6000,half-6000,half-5].map(k=>[[400,k,a,l,r,u],mod(p[Math.min(k,half-k)]+periodicOracle(a,l,r,u))]);
 make('mahonian(n,m)+'+formula,'mixed_combinatorics','n m a l r u','compose',rows);
 // Dense NTT crossover while the nested periodic function gets thousands
 // of identical adjacent rows even though the Mahonian child has distinct k.
 const max=45000,N=max+1, picks=[0,1,2,4,51,721,10_003,max-1,max];
 const bin=coefficientOracle(BigInt(N),max),base=periodicOracle(a,l,r,u);
 main+='std::vector<eez_sigma_mixed_combinatorics_query> rows;for(int k=0;k<='+max+';k++)rows.push_back({'+[N,'k',a,l,r,u].map(x=>x==='k'?x:x+'LL').join(',')+'});'+
  'auto result=mixed_combinatorics(rows);for(int k:{'+picks.join(',')+'})std::cout<<result[k]<<"\\n";\n';
 want.push(...picks.map(k=>String(mod(bin(k)+base))));
 // Check the outer mixed plan still propagates the inner Mahonian cap.
 main+='bool guarded=false;try{mixed_combinatorics({{1000000000000LL,262144,4,3,3,7}});}catch(const std::runtime_error&){guarded=true;}if(!guarded)return 2;\n}\n';
 const file=path.join(dir,'check.cpp'),exe=path.join(dir,'check');
 fs.writeFileSync(file,code+'\n'+main);
 cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',file,'-o',exe],{stdio:'inherit'});
 A.deepEqual(cp.execFileSync(exe,[],{encoding:'utf8'}).trim().split(/\s+/),want);
 console.log('PASS periodic batch:',want.length,'asserted results, 45001 mixed queries across both Mahonian FFT routes and exact periodic checks');
}finally{fs.rmSync(dir,{recursive:true,force:true});}

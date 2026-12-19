// Run beside fast-cpp.js: node test-fast-dispatch.cjs (requires C++17).
const assert = require('node:assert/strict'), fs = require('node:fs');
const os = require('node:os'), path = require('node:path'), cp = require('node:child_process');
const {generate}=require('./fast-cpp.js'), {q}=require('./engine.js');
const tmp=fs.mkdtempSync(path.join(os.tmpdir(),'sigma-dispatch-'));
const heads=new Set(), sources=[], main=[];
function snippet(ns,plan,target) {
  const code=generate({source:'dispatch check',fast:{...plan,proven:true}},target);
  for(const h of code.match(/^#include.*$/gm))heads.add(h);
  sources.push('namespace '+ns+' {\n'+code.replace(/^#include.*$/gm,'')+'\n}');
}
const literal=a=>'{'+a.join(',')+'}';
const P=[2,-3,0,11], Qs=[[3],[2,-6],[2,1,998244353],[2,0,0,0,-1],[3,-1,4,-5,6],
  [2,...Array.from({length:300},(_,i)=>1+(i%13))]];
for(let i=0;i<Qs.length;i++){
  const Q=Qs[i],p={kind:'rational',start:3,P:P.map(q),Q:Q.map(q)};
  snippet('nth'+i,p,'nth');snippet('prefix'+i,p,'prefix');
  main.push(`{const auto ref=naive(${literal(P)},${literal(Q)},2050);
    for(int n:{0,1,4,128,256,257,1001,2050}){
      auto a=prefix${i}::coefficients(3+n);if(int(a.size())!=n+1)return 1;
      for(int k=0;k<=n;++k)if(a[k].v!=ref[k])return 2;
      if(nth${i}::coefficient(3+n).v!=ref[n])return 3;
    }
    try{nth${i}::coefficient(2);return 4;}catch(const std::runtime_error&){}
  }`);
}
assert.throws(()=>generate({source:'test',fast:{kind:'rational',P:[q(1)],Q:[q(998244353),q(1)]}}),/定数項/);
snippet('part',{kind:'partition'},'prefix');
main.push(`{const int n=1500;std::vector<int>a(n+1);a[0]=1;
  for(int v=1;v<=n;++v)for(int k=v;k<=n;++k){a[k]+=a[k-v];if(a[k]>=998244353)a[k]-=998244353;}
  auto b=part::coefficients(n);for(int k=0;k<=n;++k)if(a[k]!=b[k].v)return 5;
  // Compare the large FPS branch to Euler's scalar recurrence, independent
  // of the transform implementation. Check the whole prefix, not one sample.
  const int cap=524287;auto c=part::coefficients(cap);
  for(int i=0;i<=cap;++i){long long v=(i==0);for(int t=1,sgn=1;;++t,sgn=-sgn){
    int p=t*(3*t-1)/2;if(p>i)break;v+=sgn*c[i-p].v;if(p+t<=i)v+=sgn*c[i-p-t].v;
  }if((v%998244353+998244353)%998244353!=c[i].v)return 6;}
}`);
const oracle=`std::vector<int> naive(std::vector<int> p,std::vector<int> q,int n){
  constexpr long long mod=998244353;long long inv=1;
  for(long long k=mod-2,b=q[0];k;k/=2,b=b*b%mod)if(k%2)inv=inv*b%mod;
  std::vector<int>a;for(int i=0;i<=n;++i){long long v=i<int(p.size())?p[i]:0;
  for(int j=1;j<=i&&j<int(q.size());++j)v=(v-1LL*q[j]*a[i-j])%mod;
  a.push_back((v*inv%mod+mod)%mod);}return a;}
`;
try {
  const cpp=path.join(tmp,'dispatch.cpp'),bin=path.join(tmp,'dispatch');
  fs.writeFileSync(cpp,[...heads,'#define SIGMA_NO_MAIN',...sources,oracle,'int main(){',...main,'}'].join('\n'));
  cp.execFileSync(process.env.CXX||'g++',['-std=c++17','-O2',cpp,'-o',bin],{stdio:'inherit'});
  cp.execFileSync(bin,[],{stdio:'inherit'}); console.log('PASS rational dispatch, FPS and partitions');
} finally {fs.rmSync(tmp,{recursive:true,force:true});}

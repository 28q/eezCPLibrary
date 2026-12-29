(function(root){
'use strict';
const O=root.SigmaOptimize||(typeof require!=='undefined'?require('./optimize.js'):null);
const E=root.SigmaEngine||(typeof require!=='undefined'?require('./engine.js'):null);
const units={
mod:{deps:[],code:String.raw`#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <stdexcept>
#include <vector>
using namespace std;
using u64 = uint64_t;
constexpr int MOD = 998244353;
struct mint {
 int v;
 mint(long long x=0):v(int(x%MOD)){if(v<0)v+=MOD;}
 mint operator+(mint b)const{return mint(1LL*v+b.v);}
 mint operator-(mint b)const{return mint(v-b.v);}
 mint operator-()const{return mint(v?MOD-v:0);}
 mint operator*(mint b)const{return mint(1LL*v*b.v);}
 mint& operator+=(mint b){return *this=*this+b;}
 mint& operator-=(mint b){return *this=*this-b;}
 mint& operator*=(mint b){return *this=*this*b;}
 mint pow(u64 n)const{mint a=*this,r=1;for(;n;n>>=1,a*=a)if(n&1)r*=a;return r;}
 mint inv()const{if(!v)throw runtime_error("noninvertible denominator modulo 998244353");return pow(MOD-2);}
 mint operator/(mint b)const{return *this*b.inv();}
};
using Poly=vector<mint>;
void trim(Poly& a){while(a.size()>1&&!a.back().v)a.pop_back();if(a.empty())a.push_back(0);}
mint eval(const Poly& p,mint x){mint r=0;for(int i=int(p.size())-1;i>=0;--i)r=r*x+p[i];return r;}
// This is an allocation limit for prefix/FPS methods, not a 256-term sample limit.
void prefix_limit(int N){if(N<0||N>(1<<21)-1)throw runtime_error("prefix requires 0 <= N < 2^21");}
`},
ntt:{deps:['mod'],code:String.raw`void ntt(Poly& a,bool inverse){
 int n=int(a.size());if(n==0||(n&(n-1))||n>(1<<23))throw runtime_error("NTT length exceeds 2^23");
 for(int i=1,j=0;i<n;i++){int bit=n>>1;for(;j&bit;bit>>=1)j^=bit;j^=bit;if(i<j)swap(a[i],a[j]);}
 // The butterfly starts from canonical residues. Sums are below 2*MOD,
 // differences are above -MOD, and every product fits in uint64_t.
 for(int len=2;len<=n;len<<=1){
  mint root=mint(3).pow((MOD-1)/len);if(inverse)root=root.inv();
  const int half=len/2;
  for(int i=0;i<n;i+=len){
   int w=1;
   for(int j=0;j<half;++j){
    const int u=a[i+j].v,v=int(uint64_t(a[i+j+half].v)*w%MOD);
    const int sum=u+v,diff=u-v;
    a[i+j].v=sum>=MOD?sum-MOD:sum;
    a[i+j+half].v=diff<0?diff+MOD:diff;
    w=int(uint64_t(w)*root.v%MOD);
   }
  }
 }
 if(inverse){const int scale=mint(n).inv().v;for(auto& x:a)x.v=int(uint64_t(x.v)*scale%MOD);}
}
Poly mul(Poly a,Poly b){
 if(a.empty()||b.empty())return {};int need=int(a.size()+b.size()-1);
 if(min(a.size(),b.size())<=32){Poly c(need);for(size_t i=0;i<a.size();i++)for(size_t j=0;j<b.size();j++)c[i+j]+=a[i]*b[j];return c;}
 int n=1;while(n<need)n<<=1;if(n>(1<<23))throw runtime_error("convolution exceeds NTT capacity");a.resize(n);b.resize(n);ntt(a,false);ntt(b,false);for(int i=0;i<n;i++)a[i]*=b[i];ntt(a,true);a.resize(need);return a;
}
`},
inv:{deps:['ntt'],code:String.raw`Poly fps_inv(const Poly& f,int n){
 if(n==0)return {};if(n<0||n>(1<<23))throw runtime_error("FPS inverse length exceeds 2^23");
 if(f.empty()||!f[0].v)throw runtime_error("FPS inverse needs nonzero constant term");
 mint inv0=f[0].inv();Poly g{inv0};
 // Direct division costs less than planning transforms for a tiny prefix.
 for(int i=1;i<min(32,n);++i){mint t=0;for(int j=1;j<=i&&j<int(f.size());++j)t+=f[j]*g[i-j];g.push_back(-t*inv0);}
 while(int(g.size())<n){
  int k=int(g.size()),m=2*k,take=min(m,n);Poly a(m),b(m);
  copy_n(f.begin(),min(take,int(f.size())),a.begin());copy(g.begin(),g.end(),b.begin());
  ntt(a,false);ntt(b,false);for(int i=0;i<m;++i)a[i]*=b[i];ntt(a,true);
  // In a cyclic product of lengths 2k and k, wrap-around only affects
  // indices below k. Keep the true high half of f*g-1, then shift it.
  for(int i=0;i<k;++i)a[i]=a[k+i];fill(a.begin()+k,a.end(),mint(0));
  ntt(a,false);for(int i=0;i<m;++i)a[i]*=b[i];ntt(a,true);
  for(int i=0;i<take-k;++i)g.push_back(-a[i]);
 }return g;
}
`},
log:{deps:['inv'],code:String.raw`Poly fps_log(const Poly& f,int n){
 if(f.empty()||f[0].v!=1)throw runtime_error("FPS log needs constant term 1");if(n==0)return {};
 Poly d(max(0,min(n,int(f.size()))-1));for(int i=1;i<=int(d.size());i++)d[i-1]=f[i]*i;Poly h=mul(d,fps_inv(f,n));h.resize(max(0,n-1));Poly out(n),iv(max(2,n));iv[1]=1;for(int i=2;i<n;i++)iv[i]=-mint(MOD/i)*iv[MOD%i];for(int i=1;i<n;i++)out[i]=h[i-1]*iv[i];return out;
}
`},
exp:{deps:['log'],code:String.raw`Poly fps_exp(const Poly& f,int n){
 if(!f.empty()&&f[0].v)throw runtime_error("FPS exp needs constant term 0");if(n==0)return {};Poly g{1};
 while(int(g.size())<n){int m=min(n,int(g.size())*2);Poly h=fps_log(g,m);for(int i=0;i<m;i++)h[i]=(i<int(f.size())?f[i]:mint(0))-h[i];h[0]+=1;g=mul(g,h);g.resize(m);}return g;
}
`},
// Euler's pentagonal theorem: prod(1-x^j) is sparse, and its reciprocal
// is the partition generating series. Both branches compute the same prefix.
partitions:{deps:['inv'],code:String.raw`Poly partition_numbers(int N){
 prefix_limit(N);
 vector<int> pent,sign;
 for(int k=1;;++k){
  int a=k*(3*k-1)/2;if(a>N)break;
  pent.push_back(a);sign.push_back(k%2?1:-1);
  int b=a+k;if(b<=N){pent.push_back(b);sign.push_back(sign.back());}
 }
 int padded=1,lg=0;while(padded<N+1){padded*=2;++lg;}
 // Recurrence work grows as N^(3/2), whereas transforms round up to
 // the next power of two. This crossover is a heuristic, not a guarantee.
 if(double(N)*sqrt(double(N))<=38.0*padded*max(1,lg)){
  Poly a(N+1);a[0]=1;
  for(int n=1;n<=N;++n){
   long long sum=0;
   for(size_t j=0;j<pent.size()&&pent[j]<=n;++j)sum+=1LL*sign[j]*a[n-pent[j]].v;
   a[n]=sum;
  }
  return a;
 }
 Poly q(N+1);q[0]=1;
 for(size_t i=0;i<pent.size();++i)q[pent[i]]=-sign[i];
 return fps_inv(q,N+1);
}
`},
factorials:{deps:['mod'],code:String.raw`void factorial_tables(int n,Poly& fac,Poly& ifac){
 if(n<0||n>=MOD)throw runtime_error("factorial table requires n < MOD");fac.assign(n+1,1);ifac.assign(n+1,1);for(int i=1;i<=n;i++)fac[i]=fac[i-1]*i;ifac[n]=fac[n].inv();for(int i=n;i>0;i--)ifac[i-1]=ifac[i]*i;
}
`},
bostan:{deps:['ntt'],code:String.raw`mint bostan_mori(Poly P,Poly Q,u64 N){
 if(Q.empty()||!Q[0].v)throw runtime_error("rational series needs Q(0) != 0");trim(P);trim(Q);
 while(N){Poly minus=Q;for(size_t i=1;i<minus.size();i+=2)minus[i]=-minus[i];Poly s=mul(P,minus),t=mul(Q,minus);P.clear();Q.clear();for(size_t i=N&1;i<s.size();i+=2)P.push_back(s[i]);for(size_t i=0;i<t.size();i+=2)Q.push_back(t[i]);trim(P);trim(Q);N>>=1;}return P[0]/Q[0];
}
`},
batch:{deps:['mod'],code:String.raw`Poly batch_inverse(const Poly& a){
 Poly pref(a.size()+1,1),out(a.size());for(size_t i=0;i<a.size();i++){if(!a[i].v)throw runtime_error("recurrence has a singular denominator beyond the embedded initial terms");pref[i+1]=pref[i]*a[i];}mint x=pref.back().inv();for(size_t i=a.size();i-->0;){out[i]=x*pref[i];x*=a[i];}return out;
}
`},
linear_nth:{deps:['mod'],code:String.raw`// x^r = sum(c[j]*x^j) in the characteristic-polynomial quotient.
mint linear_nth(u64 n,const Poly& seed,const Poly& c){
 if(n<seed.size())return seed[size_t(n)];
 const int r=int(c.size());
 const size_t off=seed.size()-r; n-=off;
 if(r==1)return seed.back()*c[0].pow(n);
 // For nearby terms avoid polynomial products and return the direct recurrence.
 if(n<=u64(r)*4){Poly a(seed.end()-r,seed.end());for(size_t i=r;i<=n;++i){mint v=0;for(int j=0;j<r;++j)v+=c[j]*a[i-r+j];a.push_back(v);}return a.back();}
 auto combine=[&](const Poly& a,const Poly& b){
  Poly h(2*r-1);for(int i=0;i<r;++i)for(int j=0;j<r;++j)h[i+j]+=a[i]*b[j];
  for(int i=2*r-2;i>=r;--i)for(int j=0;j<r;++j)h[i-r+j]+=h[i]*c[j];
  h.resize(r);return h;
 };
 Poly acc(r),base(r);acc[0]=1;base[1]=1;
 while(n){if(n&1)acc=combine(acc,base);n>>=1;if(n)base=combine(base,base);}
 mint answer=0;for(int j=0;j<r;++j)answer+=acc[j]*seed[off+j];return answer;
}
`},
linear_prefix:{deps:['mod'],code:String.raw`Poly linear_prefix(int N,const Poly& seed,const Poly& c){
 const int r=int(c.size());Poly a(seed.begin(),seed.begin()+min(int(seed.size()),N+1));a.reserve(N+1);
 for(int i=int(a.size());i<=N;++i){mint v=0;for(int j=0;j<r;++j)v+=c[j]*a[i-r+j];a.push_back(v);}return a;
}
`},
rec_prefix:{deps:['batch'],code:String.raw`Poly recurrence_prefix(int N,int start,const vector<Poly>& p,const Poly& seeds){
 prefix_limit(N);if(N<start)throw runtime_error("N is before START");int r=int(p.size())-1;if(int(seeds.size())<r)throw runtime_error("insufficient initial terms");Poly a=seeds;a.resize(min(int(a.size()),N-start+1));
 for(int t=start+int(a.size());t<=N;){int end=min(N+1,t+4096);Poly den(end-t);for(int u=t;u<end;u++)den[u-t]=eval(p[r],u-r);Poly inv=batch_inverse(den);for(int u=t;u<end;u++){mint s=0;for(int j=0;j<r;j++)s+=eval(p[j],u-r)*a[u-r+j-start];a.push_back(-s*inv[u-t]);}t=end;}return a;
}
`},
rec_nth:{deps:['batch'],code:String.raw`mint recurrence_nth(u64 N,int start,const vector<Poly>& p,const Poly& seeds,u64 limit=MOD){
 if(N<u64(start)||N>=limit)throw runtime_error("recurrence index outside supported range");int r=int(p.size())-1;if(int(seeds.size())<r)throw runtime_error("insufficient initial terms");if(N-start<seeds.size())return seeds[N-start];
 Poly ring(r);for(int i=0;i<r;i++)ring[(seeds.size()-r+i)%r]=seeds[seeds.size()-r+i];
 for(int t=start+int(seeds.size());t<=int(N);){int end=int(min(N+1,u64(t)+4096));Poly den(end-t);for(int u=t;u<end;u++)den[u-t]=eval(p[r],u-r);Poly inv=batch_inverse(den);for(int u=t;u<end;u++){mint s=0;for(int j=0;j<r;j++)s+=eval(p[j],u-r)*ring[(u-r+j-start)%r];ring[(u-start)%r]=-s*inv[u-t];}t=end;}return ring[(N-start)%r];
}
`},
multipoint:{deps:['inv'],code:String.raw`Poly poly_rem(Poly a,const Poly& b){
 trim(a);if(b.size()==1)return {0};if(a.size()<b.size())return a;int k=int(a.size()-b.size()+1);Poly ar=a,br=b;reverse(ar.begin(),ar.end());reverse(br.begin(),br.end());ar.resize(k);Poly qr=mul(ar,fps_inv(br,k));qr.resize(k);reverse(qr.begin(),qr.end());Poly prod=mul(qr,b);a.resize(b.size()-1);for(size_t i=0;i<a.size();i++)a[i]-=prod[i];trim(a);return a;
}
struct Multipoint {
 int n,size;vector<Poly> tree;
 explicit Multipoint(const Poly& xs):n(int(xs.size())),size(1){while(size<n)size*=2;tree.resize(2*size);for(int i=0;i<size;i++)tree[size+i]=i<n?Poly{-xs[i],1}:Poly{1};for(int i=size-1;i;i--)tree[i]=mul(tree[2*i],tree[2*i+1]);}
 void dfs(int u,const Poly& a,Poly& out)const{if(u>=size){if(u-size<n)out[u-size]=a.empty()?mint(0):a[0];return;}dfs(u*2,poly_rem(a,tree[u*2]),out);dfs(u*2+1,poly_rem(a,tree[u*2+1]),out);}
 Poly evaluate(const Poly& p)const{Poly out(n);dfs(1,poly_rem(p,tree[1]),out);return out;}
};
Poly poly_shift_small(const Poly& p,mint c){Poly out(p.size()),power{1};for(size_t j=0;j<p.size();j++){for(size_t k=0;k<power.size();k++)out[k]+=p[j]*power[k];Poly next(power.size()+1);for(size_t k=0;k<power.size();k++){next[k]+=c*power[k];next[k+1]+=power[k];}power=next;}trim(out);return out;}
`},
bsgs:{deps:['multipoint','rec_nth'],code:String.raw`using PMatrix=vector<vector<Poly>>;
struct Block { PMatrix M;Poly den; };
PMatrix matrix_product(const PMatrix& A,const PMatrix& B){
 int r=int(A.size());PMatrix C(r,vector<Poly>(r,Poly{0}));for(int i=0;i<r;i++)for(int k=0;k<r;k++)for(int j=0;j<r;j++){Poly t=mul(A[i][k],B[k][j]);if(C[i][j].size()<t.size())C[i][j].resize(t.size());for(size_t x=0;x<t.size();x++)C[i][j][x]+=t[x];}for(auto& row:C)for(auto& p:row)trim(p);return C;
}
Block matrix_block(const vector<Poly>& p,int lo,int hi,int origin){
 int r=int(p.size())-1;if(hi-lo==1){Poly den=poly_shift_small(p[r],origin+lo);PMatrix M(r,vector<Poly>(r,Poly{0}));for(int j=0;j<r-1;j++)M[j][j+1]=den;for(int j=0;j<r;j++){M[r-1][j]=poly_shift_small(p[j],origin+lo);for(auto& x:M[r-1][j])x=-x;}return {M,den};}
 int mid=(lo+hi)/2;Block a=matrix_block(p,lo,mid,origin),b=matrix_block(p,mid,hi,origin);return {matrix_product(b.M,a.M),mul(a.den,b.den)};
}
mint recurrence_bsgs(u64 N,int start,const vector<Poly>& p,const Poly& seeds){
 if(N<u64(start)||N>=MOD)throw runtime_error("P-recursive BSGS requires START <= N < MOD");int r=int(p.size())-1;if(r<1||r>4)throw runtime_error("BSGS supports order 1..4");if(N-start<seeds.size())return seeds[N-start];u64 steps=N-(start+seeds.size()-1);if(steps<4096)return recurrence_nth(N,start,p,seeds);
 int degree=0;for(auto& a:p)degree=max(degree,int(a.size())-1);int B=max(1,int(sqrt(double(steps)/max(1,degree)))),blocks=int(steps/B);int origin=start+int(seeds.size())-r;
 Block block=matrix_block(p,0,B,origin);Poly xs(blocks);for(int i=0;i<blocks;i++)xs[i]=1LL*i*B;Multipoint points(xs);Poly denInv=batch_inverse(points.evaluate(block.den));vector<vector<Poly>> entries(r,vector<Poly>(r));for(int i=0;i<r;i++)for(int j=0;j<r;j++)entries[i][j]=points.evaluate(block.M[i][j]);
 Poly state(seeds.end()-r,seeds.end());for(int k=0;k<blocks;k++){Poly next(r);for(int i=0;i<r;i++)for(int j=0;j<r;j++)next[i]+=entries[i][j][k]*state[j];for(auto& x:next)x*=denInv[k];state=next;}
 int tail=int(steps-u64(blocks)*B);Poly den(tail);for(int t=0;t<tail;t++)den[t]=eval(p[r],origin+blocks*B+t);Poly inv=batch_inverse(den);for(int t=0;t<tail;t++){mint next=0;for(int j=0;j<r;j++)next-=eval(p[j],origin+blocks*B+t)*state[j];for(int j=0;j<r-1;j++)state[j]=state[j+1];state[r-1]=next*inv[t];}return state.back();
}
`},
algebraic:{deps:['inv'],code:String.raw`Poly algebraic_series(const vector<Poly>& p,mint initial,int n){
 if(p.size()!=3)throw runtime_error("quadratic algebraic equation required");mint residual=p[0][0]+p[1][0]*initial+p[2][0]*initial*initial;if(residual.v)throw runtime_error("invalid initial branch");if(!(p[1][0]+mint(2)*p[2][0]*initial).v)throw runtime_error("singular algebraic branch at x=0");Poly y{initial};
 while(int(y.size())<n){int m=min(n,int(y.size())*2);Poly yy=mul(y,y),value=mul(p[2],yy),linear=mul(p[1],y);value.resize(m);linear.resize(m);for(int i=0;i<m;i++)value[i]+=linear[i]+(i<int(p[0].size())?p[0][i]:mint(0));Poly derivative=mul(p[2],y);derivative.resize(m);for(int i=0;i<m;i++)derivative[i]=mint(2)*derivative[i]+(i<int(p[1].size())?p[1][i]:mint(0));Poly correction=mul(value,fps_inv(derivative,m));y.resize(m);for(int i=0;i<m;i++)y[i]-=correction[i];}return y;
}
`}
};
const lit=x=>String(O.residue(x)),poly=p=>'{'+p.map(lit).join(',')+'}',matrix=p=>'{'+p.map(poly).join(',')+'}';
// Normalize Q(0)=1 before using the series over the output field.
// Exact monic normalization may put a denominator divisible by MOD
// into every literal, even if P/Q is field-ready after rescaling.
function rationalData(plan){
 if(!plan?.P?.length||!plan.Q?.length)throw Error('有理型母関数の係数を確認できません。');
 const mod=BigInt(O.MOD),q0=E.q(plan.Q[0]);
 if(q0.zero())throw Error('有理型母関数の分母の定数項が 0 です。');
 const unit=q0.a%mod!==0n&&q0.b%mod!==0n;
 let inv=1n;
 if(unit){
  // Keep the usual field normalization when Q(0) is already a unit.
  let a=O.residue(q0);
  for(let k=mod-2n;k;k>>=1n,a=a*a%mod)if(k&1n)inv=inv*a%mod;
 }
 const coeffs=xs=>{
  const v=xs.map(x=>unit?O.residue(x)*inv%mod:O.residue(E.q(x).div(q0)));
  while(v.length>1&&!v[v.length-1])v.pop();
  return v;
 };
 let P,Q;
 try{P=coeffs(plan.P);Q=coeffs(plan.Q);}
 catch(e){if(unit)throw e;throw Error('有理型母関数を分母の定数項 1 に正規化しても、法 998244353 で係数を表せません。');}
// A characteristic-zero recurrence may lose order after reduction.
 const taps=[];for(let i=1;i<Q.length;++i)if(Q[i])taps.push([i,mod-Q[i]]);
 return {P,Q,taps};
}
const literal=v=>'{'+v.join(',')+'}';
function finitePrefix(P){return 'Poly a='+literal(P)+';a.resize(N+1);return a;';}
// Emit only the nonzero lags; for small orders unroll the hot loop. This
// also avoids shipping NTT code in a sparse rational prefix snippet.
function sparsePrefix(P,taps){
 const init='Poly a='+literal(P)+';a.resize(N+1);';
 if(!taps.length)return init+'return a;';
 const term=([k,w])=>w===1n?'a[n-'+k+']':'mint('+w+')*a[n-'+k+']';
 if(taps.length<=6){
  const d=taps[taps.length-1][0];
  return init+'int n=1;for(;n<'+d+'&&n<=N;++n){'+taps.map(t=>'if(n>='+t[0]+')a[n]+='+term(t)+';').join('')+'}for(;n<=N;++n){'+taps.map(t=>'a[n]+='+term(t)+';').join('')+'}return a;';
 }
 return init+'const int lag[]='+literal(taps.map(t=>t[0]))+'; const mint weight[]='+literal(taps.map(t=>t[1]))+';for(int n=1;n<=N;++n){for(int j=0;j<'+taps.length+'&&lag[j]<=n;++j)a[n]+=weight[j]*a[n-lag[j]];}return a;';
}
function rationalValueDomain(plan){
 const mod=BigInt(O.MOD),b=plan.B.map(O.residue);
 while(b.length>1&&b.at(-1)===0n)b.pop();
 const zero=b.every(x=>x===0n);
 let firstPole=null;
 if(!b[0])firstPole=0n;
 else if(b.length===2){
  let inv=1n,x=b[1];for(let k=mod-2n;k;k>>=1n,x=x*x%mod)if(k&1n)inv=inv*x%mod;
  firstPole=(mod-b[0])*inv%mod;
 }
 return {zero,firstPole,poleAt(n){const x=BigInt(n)%mod;return b.reduceRight((v,c)=>(v*x+c)%mod,0n)===0n;}};
}
function ratioLiterals(plan,domain=rationalValueDomain(plan)){
 if(domain.zero)throw Error('法 998244353 で分母が零多項式のため、C++ は生成できません。');
 return 'static const Poly A='+poly(plan.A)+',B='+poly(plan.B)+';';
}
// A fitted exact candidate may exist even though its emitted literals
// cannot be represented in the chosen field. Use the actual plan literals,
// not raw observations or pointwise cancellation after evaluating a term.
function sampleFieldIssue(result){
 const plan=result?.mode==='samples'?result.fast:null;
 if(!plan)return null;
 let c=[],seeds=[];
 switch(plan.kind){
  case 'polynomial':c=plan.p;break;
  case 'quasipolynomial':c=plan.branches?.flat();break;
  case 'piecewise-polynomial':c=[...(plan.left||[]),...(plan.right||[])];break;
  case 'eventual-periodic':seeds=[...(plan.seeds||[]),...(plan.tail||[])];break;
  case 'sparse-exponential-values':c=[plan.constant,...(plan.terms||[]).map(t=>t.coefficient)];break;
  case 'p-recursive':c=plan.p?.flat();seeds=plan.seeds;break;
  case 'rational-values':c=[...(plan.A||[]),...(plan.B||[])];break;
  case 'rational':try{rationalData(plan);return null;}catch(e){return e.message;}
  case 'stride-recurrence':c=[...(plan.P||[]),...(plan.Q||[])];seeds=plan.seeds;break;
 }
 const mod=BigInt(O.MOD),bad=a=>a?.some(x=>typeof x?.b==='bigint'&&x.b%mod===0n);
 if(bad(c))return 'この候補の係数の分母が 998244353 の倍数で、この法の C++ は生成できません。';
 if(bad(seeds))return 'この候補が参照する値または初期値の分母が 998244353 の倍数で、この法の C++ は生成できません。';
 return null;
}
// FPS Newton only works for a nonsingular root of F(0,G(0)).
// Check the exact same field and branch as algebraic_series before
// offering C++ whose runtime would reject even the constant coefficient.
function algebraicFieldIssue(result){
 const plan=result?.fast;
 if(plan?.kind!=='algebraic')return null;
 const p=plan.polynomials;
 if(!Array.isArray(p)||p.length!==3||p.some(row=>!Array.isArray(row)||!row.length))
  return '代数的母関数の係数を確認できないため、C++ は生成できません。';
 let a,b,c,i;
 try{[a,b,c]=p.map(row=>row.map(O.residue)[0]);i=O.residue(plan.initial);}
 catch{return '代数的母関数の係数か初期値の分母が 998244353 の倍数のため、この C++ は生成できません。';}
 const mod=BigInt(O.MOD);
 if((a+b*i+c*i*i)%mod!==0n)
  return '法 998244353 で初期値が代数方程式を満たさないため、この C++ は生成できません。';
 if((b+2n*c*i)%mod===0n)
  return '法 998244353 で x = 0 の初期値における G の偏微分が 0 のため、FPS Newton 法では C++ を生成できません。';
 return null;
}
// An explicitly fitted prime-field model has integral coefficient representatives.
function constantFieldLags(result){
 const plan=result.fast;if(!result.modulus||plan?.kind!=='p-recursive'||
  !plan.p.every(row=>row.length===1)||plan.order<1||plan.seeds.length<plan.order)return null;
 const p=BigInt(result.modulus), reduce=x=>(x%p+p)%p, lead=reduce(plan.p.at(-1)[0].a);
 if(!lead)return null;
 let inv=1n;for(let a=lead,e=p-2n;e;e>>=1n,a=a*a%p)if(e&1n)inv=inv*a%p;
 return plan.p.slice(0,-1).map(row=>reduce(-row[0].a*inv));
}
function generate(result,target='nth'){
 const mod=result.modulus??998244353;
 const custom=mod!==998244353;
 if(result.modulus&&!result.fast)throw Error(result.sampleNotice);
 if(custom&&(!Number.isInteger(mod)||mod<2||mod>2147483647||result.fast?.kind!=='p-recursive'))throw Error('指定した法に対応しない計算法です。');
 const recPoly=custom?row=>'{'+row.map(c=>String(c.a)).join(',')+'}':poly;
 const recMatrix=rows=>'{'+rows.map(recPoly).join(',')+'}';
 const plan=result.fast;if(!plan)throw Error('この式に対応する高速計算方法はまだ検出できません。探索上限・項数を増やすか、厳密計算モードを使ってください。');
 const fieldIssue=sampleFieldIssue(result)||algebraicFieldIssue(result);if(fieldIssue)throw Error(fieldIssue);
 const strided=plan.kind==='stride-recurrence',linear=constantFieldLags(result);
 if(strided){
  if(target!=='nth')throw Error('等間隔の部分列候補は、指定添字1点のC++生成だけに対応します。');
  if(O.residue(plan.Q[0])===0n)throw Error('最高ラグの係数が法 998244353 で 0 のため、C++を生成できません。');
  for(const seed of plan.seeds)O.residue(seed);
 }
 let used=new Set(),definitions=[],serial=0;function need(name){if(used.has(name))return;for(let x of units[name].deps)need(x);used.add(name)}need('mod');
 function series(p){let id='series_'+serial++,body='';
  if(p.kind==='polynomial')body='const Poly p='+poly(p.p)+'; Poly a(N+1);for(int n=0;n<=N;n++)a[n]=eval(p,n);return a;';
  else if(p.kind==='quasipolynomial'){
   body='static const Poly rows[]='+matrix(p.branches)+';Poly a(N+1);for(int n=0;n<=N;++n)a[n]=eval(rows[n%'+p.period+'],n);return a;';
  }
  else if(p.kind==='piecewise-polynomial'){
   body='static const Poly left='+poly(p.left)+',right='+poly(p.right)+';Poly a(N+1);for(int i=0;i<=N;++i){int n='+p.start+'+i;a[i]=eval(n<'+p.threshold+'?left:right,n);}return a;';
  }
  else if(p.kind==='eventual-periodic'){
   const l=p.seeds.length;body='static const Poly head='+poly(p.seeds)+',tail='+poly(p.tail)+';Poly a(N+1);for(int n=0;n<=N;++n){a[n]=n<'+l+'?head[n]:tail[(n-'+l+')%'+p.period+'];}return a;';
  }
  else if(p.kind==='sparse-exponential-values'){
   const k=p.terms.length;
   const base=poly(p.terms.map(t=>t.base)),coef=poly(p.terms.map(t=>t.coefficient));
   body='static const mint base[]='+base+',coef[]='+coef+';mint power[]='+poly(p.terms.map(()=>1))+';Poly a(N+1);for(int n=0;n<=N;++n){a[n]='+lit(p.constant)+';for(int j=0;j<'+k+';++j){a[n]+=coef[j]*power[j];power[j]*=base[j];}}return a;';
  }
  else if(p.kind==='rational-values'){
   // Batch inverse with one exponentiation. Reject any zero denominator
   // in the requested prefix, even if the numerator vanishes modulo MOD.
   const domain=rationalValueDomain(p);
   if(!domain.zero&&domain.firstPole===0n)throw Error('法 998244353 で n = 0 の分母が 0 のため、0 から始まる列の C++ は生成できません。単項出力を選んでください。');
   const guard=domain.firstPole===null?'':'if(N>='+domain.firstPole+')throw runtime_error("noninvertible denominator modulo 998244353 in prefix");';
   body=ratioLiterals(p,domain)+guard+'Poly a(N+1),den(N+1);mint prod=1;for(int n=0;n<=N;++n){den[n]=eval(B,n);if(!den[n].v)throw runtime_error("noninvertible denominator modulo 998244353 in prefix");prod*=den[n];a[n]=prod;}mint inv=prod.inv();for(int n=N;n>=0;--n){a[n]=eval(A,n)*inv*(n?a[n-1]:mint(1));inv*=den[n];}return a;';
  }
  else if(p.kind==='rational'){
   const {P,Q,taps}=rationalData(p);body=taps.length?sparsePrefix(P,taps):finitePrefix(P);
   if(taps.length>24){
    need('inv');
    body='int padded=1,lg=0;while(padded<N+1){padded*=2;++lg;}if(1ULL*(N+1)*min(N,'+taps.length+')<=8ULL*padded*max(1,lg)){'+body+'}Poly P='+literal(P)+',Q='+literal(Q)+';P.resize(min(P.size(),size_t(N)+1));Q.resize(min(Q.size(),size_t(N)+1));Poly a=mul(P,fps_inv(Q,N+1));a.resize(N+1);return a;';
   }
  }
  else if(p.kind==='known-recurrence'){need('rec_prefix');body='return recurrence_prefix(N,0,'+matrix(p.p)+','+poly(p.init)+');'}
  else if(p.kind==='bell'){need('exp');need('factorials');body='Poly fac,ifac;factorial_tables(N,fac,ifac);Poly f=ifac;f[0]=0;Poly a=fps_exp(f,N+1);for(int n=0;n<=N;n++)a[n]*=fac[n];return a;'}
  else if(p.kind==='bernoulli'){need('inv');need('factorials');body='Poly fac,ifac;factorial_tables(N+1,fac,ifac);Poly f(N+1);for(int n=0;n<=N;n++)f[n]=ifac[n+1];Poly a=fps_inv(f,N+1);for(int n=0;n<=N;n++)a[n]*=fac[n];return a;'}
  else if(p.kind==='euler'){need('inv');need('factorials');body='Poly fac,ifac;factorial_tables(N,fac,ifac);for(int n=1;n<=N;n+=2)ifac[n]=0;Poly a=fps_inv(ifac,N+1);for(int n=0;n<=N;n++)a[n]*=fac[n];return a;'}
  else if(p.kind==='partition'){need('partitions');body='return partition_numbers(N);'}
  else if(p.kind==='algebraic'){need('algebraic');body='return algebraic_series('+matrix(p.polynomials)+','+lit(p.initial)+',N+1);'}
  else if(p.kind==='scale'){let child=series(p.child);body='Poly a='+child+'(N);for(auto& x:a)x*=mint('+lit(p.scale)+');return a;'}
  else if(p.kind==='prefix'){let child=series(p.child);body='Poly a='+child+'(N);for(int n=1;n<=N;n++)a[n]+=a[n-1];return a;'}
  else if(p.kind==='binomial-transform'){let child=series(p.child);need('ntt');need('factorials');body='Poly a='+child+'(N),fac,ifac;factorial_tables(N,fac,ifac);for(int n=0;n<=N;n++)a[n]*=ifac[n];a=mul(a,ifac);a.resize(N+1);for(int n=0;n<=N;n++)a[n]*=fac[n];return a;'}
  else if(['add','subtract','hadamard','convolution','binomial-convolution'].includes(p.kind)){let left=series(p.left),right=series(p.right);body='Poly a='+left+'(N),b='+right+'(N);';if(['add','subtract','hadamard'].includes(p.kind))body+='for(int n=0;n<=N;n++)a[n]'+({add:'+=',subtract:'-=',hadamard:'*='}[p.kind])+'b[n];return a;';else{need('ntt');if(p.kind==='binomial-convolution'){need('factorials');body+='Poly fac,ifac;factorial_tables(N,fac,ifac);for(int n=0;n<=N;n++){a[n]*=ifac[n];b[n]*=ifac[n];}'}body+='a=mul(a,b);a.resize(N+1);';if(p.kind==='binomial-convolution')body+='for(int n=0;n<=N;n++)a[n]*=fac[n];';body+='return a;'}}else throw Error('未対応の生成プラン: '+p.kind);
  definitions.push('Poly '+id+'(int N){ '+body+' }');return id;
 }
 let wrapper='',start=plan.start||0;
 if(target==='nth'){
  if(plan.kind==='polynomial')wrapper='mint coefficient(u64 N){return eval(Poly'+poly(plan.p)+',mint(N%MOD));}';
  else if(plan.kind==='quasipolynomial')wrapper='mint coefficient(u64 N){static const Poly rows[]='+matrix(plan.branches)+';return eval(rows[N%'+plan.period+'],mint(N%MOD));}';
  else if(plan.kind==='piecewise-polynomial')wrapper='mint coefficient(u64 N){'+(start?'if(N<'+start+'ULL)throw runtime_error("N is before START");':'')+'static const Poly left='+poly(plan.left)+',right='+poly(plan.right)+';return eval(N<'+plan.threshold+'ULL?left:right,mint(N%MOD));}';
  else if(plan.kind==='eventual-periodic')wrapper='mint coefficient(u64 N){if(N<'+start+'ULL)throw runtime_error("N is before START");static const Poly head='+poly(plan.seeds)+',tail='+poly(plan.tail)+';return N<'+plan.begin+'ULL?head[N-'+start+'ULL]:tail[(N-'+plan.begin+'ULL)%'+plan.period+'];}';
  else if(plan.kind==='sparse-exponential-values'){
   const k=plan.terms.length,base=poly(plan.terms.map(t=>t.base)),coef=poly(plan.terms.map(t=>t.coefficient));
   wrapper='mint coefficient(u64 N){'+(start?'if(N<'+start+'ULL)throw runtime_error("N is before START");':'')+'static const mint base[]='+base+',coef[]='+coef+';mint ans='+lit(plan.constant)+';for(int j=0;j<'+k+';++j)ans+=coef[j]*base[j].pow(N-'+start+'ULL);return ans;}';
  }
  else if(plan.kind==='rational-values')wrapper='mint coefficient(u64 N){'+ratioLiterals(plan)+'mint x(N%MOD);return eval(A,x)/eval(B,x);}';
  else if(plan.kind==='rational'||strided){
   const {P,Q,taps}=rationalData(plan),d=Q.length-1;
   const domain=strided?'if(n%'+plan.stride+'ULL)throw runtime_error("n is outside the sampled stride");n/='+plan.stride+'ULL;':'';
   const pre='mint coefficient(u64 n){'+(start?'if(n<'+start+'ULL)throw runtime_error("N is before START");n-='+start+'ULL;':'')+domain;
   if(!d)wrapper=pre+'static const Poly a='+literal(P)+';return n<a.size()?a[n]:mint(0);}';
   else if(d===1){
    const ratio=taps[0][1],seed=P.slice();
    for(let i=1;i<seed.length;++i)seed[i]=(seed[i]+ratio*seed[i-1])%998244353n;
    wrapper=pre+'static const Poly seed='+literal(seed)+';if(n<seed.size())return seed[n];return seed.back()*mint('+ratio+').pow(n-(seed.size()-1));}';
   }else{
    need('bostan');
    // Bound temporary storage and choose direct work only near the origin.
    const cutoff=Math.max(1,Math.min(4096,Math.floor(12*d*d/taps.length)));
    const id='direct_prefix_'+serial++;
    definitions.push('Poly '+id+'(int N){'+sparsePrefix(P,taps)+'}');
    wrapper=pre+'if(n<='+cutoff+'ULL)return '+id+'(int(n)).back();return bostan_mori(Poly'+literal(P)+',Poly'+literal(Q)+',n);}';
   }
  }
  else if(linear){need('linear_nth');wrapper='mint coefficient(u64 N){if(N<'+start+'ULL)throw runtime_error("N is before START");static const Poly initial='+recPoly(plan.seeds)+',lags='+literal(linear)+';return linear_nth(N-'+start+'ULL,initial,lags);}';}
  else if(plan.kind==='p-recursive'){let bsgs=!custom&&plan.order<=4;need(bsgs?'bsgs':'rec_nth');wrapper='mint coefficient(u64 N){const vector<Poly> p='+recMatrix(plan.p)+';const Poly initial='+recPoly(plan.seeds)+';return '+(bsgs?'recurrence_bsgs':'recurrence_nth')+'(N,'+start+',p,initial'+(custom?',2147483647ULL':'')+');}';}
  else {let s=series(plan);wrapper='mint coefficient(u64 N){if(N>=(1ULL<<21))throw runtime_error("this FPS method requires N < 2^21");return '+s+'(int(N))[N];}';}
 }else{
  if(linear){need('linear_prefix');wrapper='Poly coefficients(int N){prefix_limit(N);if(N<'+start+')throw runtime_error("N is before START");static const Poly initial='+recPoly(plan.seeds)+',lags='+literal(linear)+';return linear_prefix(N-'+start+',initial,lags);}';}
  else if(plan.kind==='p-recursive'){need('rec_prefix');wrapper='Poly coefficients(int N){return recurrence_prefix(N,'+start+','+recMatrix(plan.p)+','+recPoly(plan.seeds)+');}';}
  else {let s=series(plan);wrapper='Poly coefficients(int N){prefix_limit(N);if(N<'+start+')throw runtime_error("N is before START");return '+s+'(N-'+start+');}';}
 }
 const algebraicCheck=plan.kind==='algebraic'?result.gf?.validation:null;
 const heldout=algebraicCheck?.holdout??(result.search?.holdout||8);let comment='// C++17, self-contained, modulo '+mod+'. No Boost / ACL required.\n// Input: '+String(result.source).replace(/[\r\n\u2028\u2029]/g,' ').replace(/[\\]+\s*$/,'')+'\n// '+(plan.proven?'Certified from identities / known recurrence relations.':'WARNING: GUESSED — NOT MATHEMATICALLY PROVEN. Inferred from finite samples; '+heldout+' held-out terms checked.')+'\n// Method: '+plan.method+'\n// '+(target==='nth'?'coefficient(N) returns a(N).':'coefficients(N)[i] returns a(START+i), START='+start+'.')+'\n// Cost: '+(target==='nth'?plan.nthComplexity:plan.prefixComplexity)+' field operations.\n';
 if(plan.kind==='rational'){
  const {Q,taps}=rationalData(plan);
  comment+='// Dispatch: '+(target==='nth'?(Q.length<=2?'finite numerator / geometric tail.':'direct recurrence near the origin, otherwise Bostan-Mori.'):(taps.length<=24?'sparse denominator recurrence, O((N+1)(1+#lags)) work.':'short prefix: direct recurrence; large prefix: Newton FPS inversion.'))+'\n';
 }
 if(plan.kind==='partition')comment+='// Euler pentagonal offsets: small N via O(N sqrt(N)) recurrence; large N via O(M(N)) FPS inversion.\n';
 if(!plan.proven)comment+='// Inferred using '+(algebraicCheck?.train??result.search?.train??(result.g?result.g.train:Math.max(0,(result.count||0)-8)))+' training terms; '+heldout+' held-out terms.\n';
 if(linear)comment+='// Fixed-coefficient prime-field recurrence: '+(target==='nth'?'direct near the initial window, otherwise exponentiation modulo the characteristic polynomial. No n < MOD restriction.':'division-free forward iteration.')+'\n';
 else if(plan.kind==='p-recursive'){
  const limit=target==='prefix'?'2^21':custom?'2147483647':'MOD';
  comment+='// Requires START <= N < '+limit+'. Singular denominators beyond embedded seeds throw.\n';
 }
 if(plan.kind==='rational-values')comment+='// Reduced rational function A(n)/B(n), not an ordinary generating function.\n// Requires B(n) != 0 modulo 998244353 at each requested index.\n';
 if(strided)comment+='// Domain: N = '+start+' + '+plan.stride+'*k for k >= 0. Other indices throw.\n';
 if(!['stride-recurrence','rational','rational-values','polynomial','quasipolynomial','piecewise-polynomial','eventual-periodic','sparse-exponential-values','p-recursive'].includes(plan.kind))comment+='// Computes the prefix through N. It is not a logarithmic-time N-th coefficient method.\n';
 let main=target==='nth'?'cout<<coefficient(u64(N)).v<<"\\n";':'if(N>=(1LL<<21))throw runtime_error("prefix requires N < 2^21");auto a=coefficients(int(N));for(size_t i=0;i<a.size();i++)cout<<('+start+'+i)<<" "<<a[i].v<<"\\n";';
 return comment+[...used].map(k=>custom&&k==='mod'?units.mod.code.replaceAll('998244353',String(mod)):units[k].code).join('\n')+'\n'+definitions.join('\n')+'\n'+wrapper+'\n\n#ifndef SIGMA_NO_MAIN\nint main(){try{long long N;if(!(cin>>N)||N<0)throw runtime_error("N must be nonnegative");'+main+'}catch(const exception& e){cerr<<e.what()<<"\\n";return 1;}}\n#endif\n';
}
function library(names){let used=new Set();function add(k){if(used.has(k))return;for(let dep of units[k].deps)add(dep);used.add(k)}for(let name of names)add(name);return [...used].map(k=>units[k].code).join('\n')}
root.SigmaFastCPP={generate,library,rationalData,constantFieldLags,rationalValueDomain,sampleFieldIssue,algebraicFieldIssue};if(typeof module!=='undefined')module.exports=root.SigmaFastCPP;
})(typeof globalThis!=='undefined'?globalThis:this);

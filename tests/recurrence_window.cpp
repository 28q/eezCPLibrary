#include "../fast/fps/RecurrenceWindow.hpp"
#include "../daily/convolution/ntt998.hpp"
#include <cassert>
#include <random>
using namespace eez::daily::ntt998;
using F=mint;using V=std::vector<F>;
F dot(const V&a,const V&b){F z=0;for(size_t i=0;i<a.size();++i)z+=a[i]*b[i];return z;}
F power(F x,__uint128_t p){F a=1;for(;p;p>>=1,x*=x)if(p&1)a*=x;return a;}
V direct(const V& c,const V& a,int k,int m){
 V r=a;int d=c.size();
 for(int i=d;i<k+m;++i){F v=0;for(int j=0;j<d;++j)v+=c[j]*r[i-j-1];r.push_back(v);}
 return {r.begin()+k,r.begin()+k+m};
}
V kit(const V& c,const V&a,std::uint64_t k,int m){
 const int d=c.size();V p(d),x(d);
 p[0]=1;if(d==1)x[0]=c[0];else x[1]=1;
 auto mul=[&](const V& y,const V& z){
  V r(2*d-1);for(int i=0;i<d;++i)for(int j=0;j<d;++j)r[i+j]+=y[i]*z[j];
  for(int i=2*d-2;i>=d;--i)for(int j=0;j<d;++j)r[i-j-1]+=r[i]*c[j];
  r.resize(d);return r;
 };
 for(;k;k>>=1,x=mul(x,x))if(k&1)p=mul(p,x);
 V z;
 for(int i=0;i<m;++i){
  z.push_back(dot(p,a));
  auto h=p.back();
  for(int j=d-1;j>0;--j)p[j]=p[j-1]+h*c[d-1-j];
  p[0]=h*c.back();
 }
 return z;
}

int main(){
 std::mt19937 rng(541302);
 auto tr=[](V&v,bool inv){if(inv)detail::transform<true>(v);else detail::transform<false>(v);};
 for(int tc=0;tc<800;++tc){
  int d=1+rng()%29,m=rng()%45;
  std::uint64_t k=tc%3==0?UINT64_MAX-rng()%12:tc%3==1?rng()%15:rng()%510;
  V c(d),w(m);
  for(auto&v:c)v=rng()%7;
  for(auto&v:w)v=rng()%998244353;
  if(tc%10==0)std::fill(c.begin(),c.end(),F(0));
  eez::fast::RecurrenceWindow<F,decltype(tr)> plan(c,k,m,tr);
  auto dual=plan.transpose(w);
  for(int i=0;i<3;++i){
   V a(d);for(auto&v:a)v=rng()%998244353;
   auto out=plan.apply(a);assert(out==kit(c,a,k,m));
   if(k<512)assert(out==direct(c,a,int(k),m));
   assert(dot(out,w)==dot(a,dual));
  }
 }
 eez::fast::RecurrenceWindow<F,decltype(tr)> one({F(3)},UINT64_MAX,100,tr);
 auto a=one.apply({F(7)});
 for(int i=0;i<100;++i)assert(a[i]==F(7)*power(F(3),__uint128_t(UINT64_MAX)+i));
 int bad=0;
 try{(void)one.apply({});}catch(const std::invalid_argument&){++bad;}
 try{(void)one.transpose(V(99));}catch(const std::invalid_argument&){++bad;}
 try{(void)eez::fast::RecurrenceWindow<F,decltype(tr)>({},1,1,tr);}catch(const std::invalid_argument&){++bad;}
 auto broken=[](V&v,bool){v.clear();};
 try{(void)eez::fast::RecurrenceWindow<F,decltype(broken)>({1},200,10,broken);}
 catch(const std::invalid_argument&){++bad;}
 assert(bad==4);
}

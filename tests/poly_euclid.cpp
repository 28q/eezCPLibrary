#include "../fast/fps/PolyEuclid.hpp"
#include <algorithm>
#include <cassert>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <random>
#include <vector>
using namespace std;
template<int p>struct Z{
 int v;Z(int x):v((x%p+p)%p){}
 Z operator+(Z x)const{return v+x.v;}Z operator-(Z x)const{return v-x.v;}Z operator*(Z x)const{return v*x.v;}bool operator==(Z x)const{return v==x.v;}
 Z inv()const{assert(v);for(int i=1;i<p;++i)if(v*i%p==1)return i;abort();}
};
template<class F>using P=vector<F>;
template<class F>void trim(P<F>& a){while(!a.empty()&&a.back()==F(0))a.pop_back();}
template<class F>P<F> raw(const P<F>& a,const P<F>& b){if(a.empty()||b.empty())return{};P<F>c(a.size()+b.size()-1,F(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return c;}
template<class F>P<F> sub(P<F>a,const P<F>&b){if(a.size()<b.size())a.resize(b.size(),F(0));for(size_t i=0;i<b.size();++i)a[i]=a[i]-b[i];trim(a);return a;}
template<class F>pair<P<F>,P<F>> divide(P<F>a,P<F>b){
 trim(a);trim(b);assert(!b.empty());if(a.size()<b.size())return{{},a};
 int k=a.size()-b.size();P<F> q(k+1,F(0));auto kappa=b.back().inv();
 for(int i=k;i>=0;--i){
  q[i]=a.back()*kappa;for(size_t j=0;j<b.size();++j)a[i+j]=a[i+j]-q[i]*b[j];a.pop_back();
 }
 trim(a);trim(q);return{q,a};
}
template<class F>struct EG{P<F>gcd,x,y;};
template<class F>EG<F> euclid(P<F>a,P<F>b){
 trim(a);trim(b);if(a.empty()&&b.empty())return {};
 P<F>x{F(1)},y{},u{},v{F(1)};
 while(!b.empty()){auto [q,r]=divide(a,b);a=b;b=r;auto A=sub(x,raw(q,u)),B=sub(y,raw(q,v));x=u;y=v;u=A;v=B;}
 auto d=a.back().inv();for(auto* w:{&a,&x,&y})for(auto& z:*w)z=z*d;return{a,x,y};
}
template<int p>void run(mt19937& rng){
 using F=Z<p>;auto conv=[](const P<F>& a,const P<F>&b){return raw(a,b);};eez::fast::PolyEuclid<F,decltype(conv)> d(conv);
 auto create=[&](int n){P<F>a(n,F(0));for(auto& x:a)x=F(rng()%p);return a;};
 for(int trial=0;trial<1200;++trial){
  auto a=create(trial<1080?rng()%23+1:rng()%240+80),b=create(trial<1080?rng()%23+1:rng()%230+80);
  if(trial%9==0){auto z=create(3);z[2]=F(1);a=raw(a,z);b=raw(b,z);}
  auto m=b;trim(m);
  if(!m.empty())assert(d.divide(a,b)==divide(a,b));
  auto s=d.extended(a,b);auto g=euclid(a,b).gcd;
  assert(s.gcd==g&&sub(raw(a,s.x),sub(g,raw(b,s.y))).empty());auto x=s.x,y=s.y;trim(x);trim(y);assert(s.x==x&&s.y==y);
  if(!m.empty()){
   auto v=d.inverse(a,b);assert(bool(v)==(g==P<F>{F(1)}));
   if(v){assert(v->size()<m.size());assert(divide(sub(raw(a,*v),P<F>{F(1)}),m).second.empty());}
  }
 }
 for(int trial=0;trial<3200;++trial){
  int n=1+rng()%8,u=rng()%n,v=rng()%(n-u);v=min(v,3);
  auto a=create(2*n+1),m=create(n+1);m[n]=F(1);
  if(trial%3==0){m.assign(n+1,F(0));m[n]=F(1);}
  optional<pair<P<F>,P<F>>> want;int cap=1;
  for(int i=0;i<=v;++i){
   for(int k=0;k<cap;++k){
    P<F>q(i+1,F(1));int j=k;for(int h=0;h<i;++h){q[h]=F(j%p);j/=p;}
    if(euclid(m,q).gcd!=P<F>{F(1)})continue;
    auto r=divide(raw(a,q),m).second;
    if(r.size()>size_t(u+1)||euclid(r,q).gcd!=P<F>{F(1)})continue;
    assert(!want);want=pair{r,q};
   }
   cap*=p;
  }
  assert(d.reconstruct(a,m,u,v)==want);
 }
 for(int j=0;j<110;++j){
  auto m=create(180+j%29),a=create(40+j%13),q=create(47+j%23);
  m.back()=q.back()=F(1);trim(a);
  auto z=euclid(q,m);
  if(z.gcd!=P<F>{F(1)}||euclid(a,q).gcd!=P<F>{F(1)})continue;
  auto v=divide(raw(a,z.x),m).second;
  auto got=d.reconstruct(v,m,54,70);assert(got&&got->first==a&&got->second==q);
 }
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.template operator()<invalid_argument>([&]{d.divide({F(1)},{});});
 fail.template operator()<invalid_argument>([&]{d.inverse({F(0)},{});});
 fail.template operator()<invalid_argument>([&]{d.reconstruct({F(0)},{F(1),F(1)},1,1);});
}
int main(){mt19937 g(67108855);run<2>(g);run<3>(g);run<7>(g);cout<<"passed\n";}

#include "../fast/fps/EulerProduct.hpp"
#include <cassert>
#include <cstdint>
#include <stdexcept>
#include <iostream>
#include <random>
#include <vector>
template<int P>struct F{
 int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return i;std::abort();}
};
template<class Z>std::vector<Z> full(const std::vector<Z>&a,const std::vector<Z>&b){
 if(a.empty()||b.empty())return {};
 std::vector<Z> c(a.size()+b.size()-1,Z(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return c;
}
template<int P>void test(std::mt19937& g){
 using Z=F<P>;using V=std::vector<Z>;using C=decltype(&full<Z>);using D=eez::fast::EulerProduct<Z,C>;using Factor=typename D::Factor;
 for(int trial=0;trial<550;++trial){
  int n=g()%std::min(P,trial%15?45:120),k=g()%7;std::vector<Factor> factors;
  for(int i=0;i<k;++i)factors.push_back({int(g()%(n+5))+1,g()%4?uint64_t(g()%8):UINT64_MAX,Z(g()%P)});
  auto mul=[&](const V&a,const V&b){auto c=full(a,b);c.resize(n+1,Z(0));return c;};
  V all(n+1,Z(0));all[0]=Z(1);std::vector<V> log,usage;
  for(auto [w,c,a]:factors){
   V u(n+1,Z(0)),du(n+1,Z(0));
   for(int j=1;j<=n/w&&uint64_t(j)<=c;++j){u[j*w]=Z(1);du[j*w]=Z(j);}
   V p(n+1,Z(0)),s=p,l=p,q=p;p[0]=s[0]=Z(1);
   Z b(1);
   for(int j=1;j<=n/w;++j){
    p=mul(p,u);b=b*(a-Z(j-1))*Z(j).inv();auto v=Z(j).inv()*Z(j%2?1:-1);
    for(int x=0;x<=n;++x){s[x]=s[x]+b*p[x];l[x]=l[x]+v*p[x];}
   }
   for(int j=1;j<=n;++j){
    auto z=du[j];for(int s=w;s<=j&&uint64_t(s/w)<=c;s+=w)z=z-q[j-s];q[j]=z;
   }
   for(auto&x:q)x=x*a;
   all=mul(all,s);log.push_back(l);usage.push_back(q);
  }
  D d(n,factors,&full<Z>);assert(d.coefficients()==all);
  V reward(n+1,Z(0));for(auto&x:reward)x=g()%P;
  auto r=d.pullback(reward);assert(r.size()==factors.size());
  for(int i=0;i<k;++i){auto l=mul(all,log[i]),u=mul(all,usage[i]);Z a(0),b(0);for(int j=0;j<=n;++j){a=a+reward[j]*l[j];b=b+reward[j]*u[j];}assert(r[i].multiplicity==a&&r[i].usage==b);}
  auto f=D::factorize(all,&full<Z>);
  assert(f.size()==all.size()&&f[0]==Z(0));
  std::vector<Factor> e;for(int i=1;i<=n;++i)e.push_back({i,UINT64_MAX,f[i]});
  assert(D(n,e,&full<Z>).coefficients()==all);
 }
}
void errors(){
 using Z=F<17>;using D=eez::fast::EulerProduct<Z,decltype(&full<Z>)>;
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<std::invalid_argument>([]{D d(-1,{},&full<Z>);});
 fail.operator()<std::invalid_argument>([]{D d(0,{{0,0,Z(0)}},&full<Z>);});
 fail.operator()<std::invalid_argument>([]{(void)D::factorize({},&full<Z>);});
 fail.operator()<std::invalid_argument>([]{(void)D::factorize({Z(2)},&full<Z>);});
 fail.operator()<std::invalid_argument>([]{D d(0,{},&full<Z>);(void)d.pullback({});});
 fail.operator()<std::domain_error>([]{D d(17,{},&full<Z>);});
 fail.operator()<std::length_error>([]{D d(INT32_MAX,{},&full<Z>);});
 auto bad=[](const std::vector<Z>&,const std::vector<Z>&){return std::vector<Z>{};};
 using E=eez::fast::EulerProduct<Z,decltype(bad)>;
 fail.operator()<std::invalid_argument>([&]{E d(10,{{1,1,Z(1)}},bad);});
}
int main(){errors();std::mt19937 g(785514);test<2>(g);test<3>(g);test<17>(g);test<257>(g);std::cout<<"passed\n";}

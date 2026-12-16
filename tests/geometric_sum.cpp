#include "../fast/fps/GeometricSum.hpp"
#include <cassert>
#include <cstdint>
#include <random>
#include <vector>
#include <iostream>
template<int P>struct F{
 int a;F()=delete;F(int x):a((x%P+P)%P){} F operator+(F y)const{return a+y.a;} F operator-(F y)const{return a-y.a;} F operator*(F y)const{return a*y.a;} bool operator==(F y)const{return a==y.a;} F inv()const{assert(a);for(int i=1;i<P;++i)if(a*i%P==1)return i;std::abort();}
};
template<int P>void test(std::mt19937_64& g){
 using Z=F<P>;using G=eez::fast::GeometricSum<Z>;using V=std::vector<Z>;
 auto eval=[](const V& a,Z x){Z v(0);for(auto i=a.rbegin();i!=a.rend();++i)v=v*x+*i;return v;};
 auto conv=[](const V& a,const V& b){V c(a.size()+b.size()-1,Z(0));for(size_t i=0;i<a.size();++i)for(size_t j=0;j<b.size();++j)c[i+j]=c[i+j]+a[i]*b[j];return c;};
 auto pow=[](Z x,uint64_t a){Z r(1);for(;a;a>>=1,x=x*x)if(a&1)r=r*x;return r;};
 auto pref=[&](const V& a,Z r,uint64_t n){
 if(r==Z(0))return n?a.front():Z(0);
 uint64_t period=P*(P-1),rest=n%period;Z part(0),all(0),f(1);
 for(uint64_t i=0;i<period;++i){auto t=f*eval(a,Z(i%P));all=all+t;if(i<rest)part=part+t;f=f*r;}
 return all*Z((n/period)%P)+part;};
 for(int j=0;j<250;++j){
  int n=1+g()%std::min(P-1,130);V a(n,Z(0)),s(n,Z(0));for(auto&x:a)x=g()%P;
  for(int i=0;i<n;++i)s[i]=eval(a,Z(i));
  Z r(g()%P),h(g()%P);G f(r,s);
  for(auto k:{uint64_t(0),uint64_t(1),uint64_t(UINT64_MAX),uint64_t(g())})assert(f.prefix(k)==pref(a,r,k));
  if(!(r==Z(1)&&h==Z(0))){
   auto b=G::antidifference(r,h,a,conv);
   assert(b.size()==a.size()+1);
   for(int i=0;i<P;++i)assert(r*eval(b,Z(i)+h)-eval(b,Z(i))==eval(a,Z(i)));
   if(r==Z(1))assert(b.front()==Z(0));
   else{assert(b.back()==Z(0));assert(f.limit()==Z(0)-G::antidifference(r,Z(1),a,conv).front());}
  }
  int d=g()%std::min(P-1,120);V mon(d+1,Z(0));mon[d]=Z(1);auto u=G::power(r,d);auto k=g();
  assert(u.prefix(k)==pref(mon,r,k));assert(u.prefix(7)-u.prefix(6)==pow(r,6)*pow(Z(6),d));
 }
}
void invalids(){
 using Z=F<137>;using G=eez::fast::GeometricSum<Z>;
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<std::invalid_argument>([]{G g(Z(1),{});});
 fail.operator()<std::invalid_argument>([]{(void)G::power(Z(1),-1);});
 fail.operator()<std::domain_error>([]{G g(Z(2),std::vector<Z>(137,Z(0)));});
 fail.operator()<std::domain_error>([]{G g(Z(1),{Z(0)});(void)g.limit();});
 auto bad=[](const auto&,const auto&){return std::vector<Z>{};};
 fail.operator()<std::domain_error>([&]{(void)G::antidifference(Z(1),Z(0),{Z(1)},bad);});
 fail.operator()<std::invalid_argument>([&]{(void)G::antidifference(Z(1),Z(1),std::vector<Z>(100,Z(1)),bad);});
}
int main(){invalids();std::mt19937_64 g(8230493);test<2>(g);test<3>(g);test<11>(g);test<137>(g);std::cout<<"passed\n";}

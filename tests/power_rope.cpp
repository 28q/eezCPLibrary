#include "../fast/data-structure/PowerRope.hpp"
#include <cstdint>
struct Aff {
 static constexpr std::uint64_t p=998244353;
 struct T{std::uint64_t a,b;T()=delete;T(std::uint64_t x,std::uint64_t y):a(x),b(y){}bool operator==(const T&)const=default;};
 static T id(){return {1,0};}
 static T op(const T& x,const T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}
};
#include <algorithm>
#include <cassert>
#include <iostream>
#include <random>
#include <vector>
using R=eez::fast::PowerRope<Aff>;using T=Aff::T;
using V=std::vector<T>;using U=std::uint64_t;
T naive(const V& a,int l,int r){T t=Aff::id();for(int i=l;i<r;++i)t=Aff::op(t,a[i]);return t;}
int main(){
 std::mt19937_64 g(9876421);
 for(int q=0;q<950;++q){
  struct H{R r;V v;};std::vector<H> hs(1);
  for(int it=0;it<260;++it){
   const auto& old=hs[g()%hs.size()]; R r=old.r;V v=old.v;
   int l=g()%(v.size()+1),t=g()%(v.size()+1);if(l>t)std::swap(l,t);
   T x{g()%Aff::p,g()%Aff::p};const auto& o=hs[g()%hs.size()];
   int cmd=g()%9;
   if(cmd==0){V y(g()%35,x);for(T& e:y)e=T(g()%13,g()%13);r=R(y);v=y;}
   if(cmd==1){int k=g()%60;r=R::run(x,k);v.assign(k,x);}
   if(cmd==2&&v.size()+o.v.size()<210){r=r.concat(o.r);v.insert(v.end(),o.v.begin(),o.v.end());}
   if(cmd==3){r=r.slice(l,t);v=V(v.begin()+l,v.begin()+t);}
   if(cmd==4){r=r.reversed();std::reverse(v.begin(),v.end());}
   if(cmd==5){int k=g()%8;while(k*v.size()>=210)--k;r=r.repeat(k);V src=v;v.clear();while(k--)v.insert(v.end(),src.begin(),src.end());}
   if(cmd==6&&v.size()-t+l+o.v.size()<210){r=r.replace(l,t,o.r);v.erase(v.begin()+l,v.begin()+t);v.insert(v.begin()+l,o.v.begin(),o.v.end());}
   if(cmd==7){r=r.assign(l,t,x);std::fill(v.begin()+l,v.begin()+t,x);}
   if(cmd==8){assert(r.fold(l,t)==naive(v,l,t));r=r.replace(l,t,r.slice(l,t));}
   assert(r.size()==v.size()&&r.fold(0,r.size())==naive(v,0,v.size()));
   for(int j=0;j<4;++j){int a=g()%(v.size()+1),b=g()%(v.size()+1);if(a>b)std::swap(a,b);assert(r.fold(a,b)==naive(v,a,b));}
   assert(old.r.fold(0,old.r.size())==naive(old.v,0,old.v.size()));
   hs.push_back({std::move(r),std::move(v)});
  }
 }
 const U M=UINT64_MAX;
 auto a=R::run({1,1},M);
 assert(a.size()==M&&a.fold(0,M)==T(1,M%Aff::p)&&a.fold(M-19,M)==T(1,19));
 assert(a.repeat(0).size()==0&&a.repeat(1).size()==M);
 auto b=a.assign(M-20,M,{3,2}).reversed().slice(0,22);
 V v(20,T(3,2));v.push_back(T(1,1));v.push_back(T(1,1));
 assert(b.size()==22&&b.fold(0,22)==naive(v,0,22));
 auto c=R(V{{2,3},{1,5}}).repeat(M/2);
 assert(c.size()==M-1&&c.fold(M-5,M-1)==naive(V{{2,3},{1,5},{2,3},{1,5}},0,4));
 assert(c.reversed().fold(0,2)==naive(V{{1,5},{2,3}},0,2));
 auto d=c.concat(R::run({0,7},1));assert(d.size()==M&&d.fold(0,M)==T(0,7));
 auto e=d.replace(3,M-1,d.slice(M-2,M));assert(e.size()==6);
 assert(e.fold(0,6)==naive(V{{2,3},{1,5},{2,3},{1,5},{0,7},{0,7}},0,6));
 auto fail=[]<class E>(auto f){try{f();assert(false);}catch(const E&){}};
 fail.operator()<std::length_error>([&]{a.concat(R::run({1,0},1));});
 fail.operator()<std::length_error>([&]{a.repeat(2);});
 fail.operator()<std::length_error>([&]{a.replace(3,4,R::run({1,0},2));});
 fail.operator()<std::out_of_range>([&]{a.slice(M,0);});
 fail.operator()<std::out_of_range>([&]{R().assign(0,1,{1,0});});
 std::cout<<"passed\n";
}

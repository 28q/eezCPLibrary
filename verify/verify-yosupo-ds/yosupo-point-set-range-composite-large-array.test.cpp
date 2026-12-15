#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_composite_large_array"
#define LARGE
#include "../../fast/data-structure/PowerRope.hpp"
#include <cstdint>
struct Aff {
 static constexpr std::uint64_t p=998244353;
 struct T{std::uint64_t a,b;T()=delete;T(std::uint64_t x,std::uint64_t y):a(x),b(y){}bool operator==(const T&)const=default;};
 static T id(){return {1,0};}
 static T op(const T& x,const T& y){return {x.a*y.a%p,(x.b*y.a+y.b)%p};}
};
#include <iostream>
#include <vector>
int main(){
 std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
 using R=eez::fast::PowerRope<Aff>;using U=std::uint64_t;
 U n,q;std::cin>>n>>q;
#ifdef LARGE
 auto r=R::run(Aff::id(),n);
#else
 std::vector<Aff::T> a; a.reserve(n);
 for(U i=0;i<n;++i){U x,y;std::cin>>x>>y;a.emplace_back(x,y);}
 R r(a);
#endif
 while(q--){int cmd;U l,h,x,y;std::cin>>cmd>>l;
  if(cmd==0){
#ifdef LARGE
   h=l+1;
#else
   std::cin>>h;
#endif
   std::cin>>x>>y;r=r.assign(l,h,{x,y});
  }else{std::cin>>h>>x;auto z=r.fold(l,h);std::cout<<(z.a*x+z.b)%Aff::p<<'\n';}
 }
}

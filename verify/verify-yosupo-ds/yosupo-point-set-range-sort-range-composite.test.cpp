#define PROBLEM "https://judge.yosupo.jp/problem/point_set_range_sort_range_composite"
#include "../../fast/data-structure/RangeStableSort.hpp"
#include <iostream>
struct Ops{
 static constexpr std::int64_t mod=998244353;
 struct value_type{std::int64_t a,b;};
 value_type identity()const{return {1,0};}
 value_type combine(value_type a,value_type b)const{return {b.a*a.a%mod,(b.a*a.b+b.b)%mod};}
};
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);
 int n,q;if(!(std::cin>>n>>q))return 0;
 using X=eez::fast::RangeStableSort<Ops>;
 std::vector<X::Item> x(n);for(auto& [p,f]:x)std::cin>>p>>f.a>>f.b;
 X s(x,{});
 for(int t,r,l;q--;){std::cin>>t>>l;if(t==0){std::int64_t p;Ops::value_type f;std::cin>>p>>f.a>>f.b;s.set(l,p,f);}else{std::cin>>r;if(t==1){std::int64_t c;std::cin>>c;auto [a,b]=s.fold(l,r);std::cout<<(a*c+b)%Ops::mod<<'\n';}else s.sort(l,r,t==3);}}
}

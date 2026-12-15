#define PROBLEM "https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum"
#include "../../fast/data-structure/TravelBeats.hpp"
#include <iostream>
int main(){
 std::cin.tie(nullptr)->sync_with_stdio(false);int n,q;if(!(std::cin>>n>>q))return 0;
 std::vector<std::int64_t> a(n);for(auto& x:a)std::cin>>x;eez::fast::TravelBeats f(a);
 for(int t,l,r;q--;){std::cin>>t>>l>>r;if(t==3){std::cout<<static_cast<long long>(f.stats(l,r).sum)<<'\n';continue;}
 std::int64_t v;std::cin>>v;if(t==0)f.chmin(l,r,v);else if(t==1)f.chmax(l,r,v);else f.add(l,r,v);}
}

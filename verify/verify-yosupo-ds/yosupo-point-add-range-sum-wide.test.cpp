#define PROBLEM "https://judge.yosupo.jp/problem/point_add_range_sum"
#include "../../fast/data-structure/WidePrefixSum.hpp"
#include <cstdint>
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<std::uint64_t> a(n);
    for(auto& x:a) std::cin>>x;
    eez::fast::WidePrefixSum<std::uint64_t> ds(a);
    while(q--) {
        int type,k;
        std::cin>>type>>k;
        if(type==0){std::uint64_t x;std::cin>>x;ds.add(k,x);}
        else{int r;std::cin>>r;std::cout<<ds.sum(k,r)<<'\n';}
    }
}

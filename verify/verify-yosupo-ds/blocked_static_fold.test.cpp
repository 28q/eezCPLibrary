#define PROBLEM "https://judge.yosupo.jp/problem/static_range_sum"
#include "../../daily/data-structure/BlockedStaticFold.hpp"
#include <cstdint>
#include <functional>
#include <iostream>

int main(){
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n,q;
    if(!(std::cin>>n>>q)) return 0;
    std::vector<std::uint64_t> a(n);
    for(auto& x:a) std::cin>>x;
    const eez::daily::BlockedStaticFold idx(std::move(a),std::plus<std::uint64_t>{});
    while(q--){
        std::size_t l,r;
        std::cin>>l>>r;
        std::cout<<idx.fold(l,r).value_or(0)<<'\n';
    }
}

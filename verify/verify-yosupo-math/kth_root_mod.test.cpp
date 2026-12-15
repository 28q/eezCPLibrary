#define PROBLEM "https://judge.yosupo.jp/problem/kth_root_mod"
#include <cstdint>
#include <iostream>
#include "../../daily/math/PrimeKthRootCosets.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin>>t)) return 0;
    while (t--) {
        std::uint64_t k,a,p;
        std::cin>>k>>a>>p;
        const auto roots=eez::daily::PrimeKthRootCosets(p).roots(k,a);
        if (roots) std::cout<<roots->representative()<<'\n';
        else std::cout<<"-1\n";
    }
}

#define PROBLEM "https://judge.yosupo.jp/problem/stirling_number_of_the_first_kind_small_p_large_n"
#include "../../daily/math/SmallPrimeStirling.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    unsigned t,p;
    if (!(std::cin>>t>>p)) return 0;
    const eez::daily::SmallPrimeStirling plan(p,eez::daily::StirlingPrimeTables::first);
    for (unsigned i=0;i<t;++i) {
        std::uint64_t n,k;
        std::cin>>n>>k;
        std::cout<<plan.signed_first(n,k)<<'\n';
    }
}

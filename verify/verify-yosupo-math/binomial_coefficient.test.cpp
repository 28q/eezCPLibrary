#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient"
#include <iostream>
#include "../../daily/math/CompositeBinomial.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::uint64_t m;
    if (!(std::cin >> t >> m)) return 0;
    const eez::daily::CompositeBinomial plan(m);
    while (t--) {
        std::uint64_t n, k;
        std::cin >> n >> k;
        std::cout << plan.choose(n, k) << '\n';
    }
}

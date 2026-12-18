#define PROBLEM "https://judge.yosupo.jp/problem/binomial_coefficient_prime_mod"

#include "../../daily/math/PrimeCombinatorics.hpp"
#include <algorithm>
#include <cstdint>
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    std::uint32_t p;
    if (!(std::cin >> t >> p)) return 0;
    std::vector<std::pair<std::uint32_t, std::uint32_t>> q(t);
    std::uint32_t max_n = 0;
    for (auto& [n, k] : q) {
        std::cin >> n >> k;
        max_n = std::max(max_n, n);
    }
    const eez::daily::PrimeCombinatorics c(p, max_n);
    for (auto [n, k] : q) std::cout << c.choose(n, k) << '\n';
}

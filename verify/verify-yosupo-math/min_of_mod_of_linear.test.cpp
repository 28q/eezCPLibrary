#define PROBLEM "https://judge.yosupo.jp/problem/min_of_mod_of_linear"
#include <iostream>
#include "../../daily/math/AffineResidueIndex.hpp"

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        std::uint64_t n, m, a, b;
        std::cin >> n >> m >> a >> b;
        std::cout << *eez::daily::AffineResidueIndex(n, m, a, b).minimum() << '\n';
    }
}

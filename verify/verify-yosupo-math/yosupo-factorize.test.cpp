#define PROBLEM "https://judge.yosupo.jp/problem/factorize"
#include "../../daily/math/Factor64.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t n;
        std::cin >> n;
        const auto p = eez::daily::factorize_64(n);
        std::cout << p.size();
        for (auto x : p) std::cout << ' ' << x;
        std::cout << '\n';
    }
}

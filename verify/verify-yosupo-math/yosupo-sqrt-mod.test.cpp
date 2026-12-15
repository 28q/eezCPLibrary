#define PROBLEM "https://judge.yosupo.jp/problem/sqrt_mod"
#include "../../daily/math/ModularSquareRoots.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t a, p;
        std::cin >> a >> p;
        if (const auto r = eez::daily::modular_sqrt_prime(a, p)) std::cout << *r << '\n';
        else std::cout << "-1\n";
    }
}

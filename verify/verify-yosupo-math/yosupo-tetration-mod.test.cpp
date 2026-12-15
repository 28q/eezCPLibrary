#define PROBLEM "https://judge.yosupo.jp/problem/tetration_mod"
#include "../../daily/math/PowerTower.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t a, height, m;
        std::cin >> a >> height >> m;
        const eez::daily::PowerTowerModulus plan(m);
        std::cout << eez::daily::tetration_mod(a, height, plan) << '\n';
    }
}

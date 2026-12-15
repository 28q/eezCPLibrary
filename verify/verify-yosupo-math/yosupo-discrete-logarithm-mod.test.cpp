#define PROBLEM "https://judge.yosupo.jp/problem/discrete_logarithm_mod"
#include "../../daily/math/ModularPowerOrbit.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t a, y, m;
        std::cin >> a >> y >> m;
        const eez::daily::ModularPowerOrbit orbit(a, m);
        if (const auto r = orbit.occurrences(y)) std::cout << r->first << '\n';
        else std::cout << "-1\n";
    }
}

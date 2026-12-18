#define PROBLEM "https://judge.yosupo.jp/problem/primitive_root"
#include "../../daily/math/Factor64.hpp"
#include "../../daily/math/ModularOrder.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int q;
    if (!(std::cin >> q)) return 0;
    while (q--) {
        std::uint64_t p;
        std::cin >> p;
        const eez::daily::ModularOrder plan(p, {p}, eez::daily::factorize_64(p - 1));
        std::cout << plan.primitive_root().value() << '\n';
    }
}

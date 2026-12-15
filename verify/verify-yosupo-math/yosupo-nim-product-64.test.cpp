#define PROBLEM "https://judge.yosupo.jp/problem/nim_product_64"
#include "../../daily/math/Nimber64.hpp"
#include <cstdint>
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int t;
    if (!(std::cin >> t)) return 0;
    while (t--) {
        std::uint64_t a, b;
        std::cin >> a >> b;
        std::cout << eez::daily::nim_product_64(a, b) << '\n';
    }
}

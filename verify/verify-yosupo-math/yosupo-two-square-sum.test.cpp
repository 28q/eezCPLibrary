#define PROBLEM "https://judge.yosupo.jp/problem/two_square_sum"
#include "../../daily/math/SumTwoSquares.hpp"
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
        const eez::daily::SumTwoSquares index(n);
        const auto list = index.enumerate(eez::daily::TwoSquareOrder::ordered);
        std::cout << list.size() << '\n';
        for (const auto& [x, y] : list) std::cout << x << ' ' << y << '\n';
    }
}

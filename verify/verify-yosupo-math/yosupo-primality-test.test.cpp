#define PROBLEM "https://judge.yosupo.jp/problem/primality_test"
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
        std::cout << (eez::daily::is_prime_64(n) ? "Yes\n" : "No\n");
    }
}

#define PROBLEM "https://judge.yosupo.jp/problem/partition_function"
#include "../../daily/math/IntegerPartitions.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    using M = eez::daily::ModInt<998244353>;
    auto p = eez::daily::partition_numbers(n,M{0},M{1});
    for (std::size_t i=0; i<=n; ++i) std::cout << (i ? " " : "") << p[i];
    std::cout << '\n';
}

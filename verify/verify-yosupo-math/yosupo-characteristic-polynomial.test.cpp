#define PROBLEM "https://judge.yosupo.jp/problem/characteristic_polynomial"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/linear-algebra/Hessenberg.hpp"
#include <cstddef>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    using M = eez::daily::ntt998::mint;
    std::vector<M> a(n * n);
    for (auto& x : a) {
        int t;
        std::cin >> t;
        x = t;
    }
    const auto p = eez::daily::characteristic_polynomial<M>(n, a, 0, 1, [](M x) { return x.inv(); });
    for (std::size_t i = 0; i < p.size(); ++i) std::cout << p[i].val() << (i + 1 == p.size() ? '\n' : ' ');
}

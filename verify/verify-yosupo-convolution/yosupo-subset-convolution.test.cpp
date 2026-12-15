#define PROBLEM "https://judge.yosupo.jp/problem/subset_convolution"

#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/convolution/subset_convolution.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n;
    if (!(std::cin >> n)) return 0;
    using eez::daily::ntt998::mint;
    std::vector<mint> a(1 << n), b(a.size());
    for (auto* v : {&a, &b}) for (auto& x : *v) {
        int y;
        std::cin >> y;
        x = y;
    }
    auto c = eez::daily::subset_convolution(a, b);
    for (std::size_t i = 0; i < c.size(); ++i)
        std::cout << c[i].val() << (i + 1 == c.size() ? '\n' : ' ');
}

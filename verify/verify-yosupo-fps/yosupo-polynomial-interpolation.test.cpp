#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_interpolation"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/PolynomialPointTree.hpp"
#include <iostream>
#include <span>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily;
    using ntt998::mint;
    int n, x;
    if (!(std::cin >> n)) return 0;
    std::vector<mint> p(n), y(n);
    for (auto& e : p) { std::cin >> x; e = x; }
    for (auto& e : y) { std::cin >> x; e = x; }
    const PolynomialPointTree tree(std::span<const mint>(p), mint(0), mint(1), ntt998::convolution);
    const auto result = tree.interpolate(y, [](mint a) { return a.inv(); });
    for (std::size_t i = 0; i < result.size(); ++i)
        std::cout << result[i].val() << (i + 1 == result.size() ? '\n' : ' ');
}

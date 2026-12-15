#define PROBLEM "https://judge.yosupo.jp/problem/multipoint_evaluation"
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
    int m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<mint> c(n), p(m);
    for (auto& e : c) { std::cin >> x; e = x; }
    for (auto& e : p) { std::cin >> x; e = x; }
    const PolynomialPointTree tree(std::span<const mint>(p), mint(0), mint(1), ntt998::convolution);
    const auto result = tree.evaluate(c);
    for (std::size_t i = 0; i < result.size(); ++i)
        std::cout << result[i].val() << (i + 1 == result.size() ? '\n' : ' ');
}

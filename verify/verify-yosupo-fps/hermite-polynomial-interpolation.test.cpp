#define PROBLEM "https://judge.yosupo.jp/problem/polynomial_interpolation"
#include "../../daily/convolution/ntt998.hpp"
#include "../../daily/fps/HermitePointTree.hpp"
#include <iostream>
#include <span>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    using namespace eez::daily;
    using ntt998::mint;
    using Tree=HermitePointTree<mint,decltype(&ntt998::convolution)>;
    int n, x;
    if (!(std::cin >> n)) return 0;
    std::vector<mint> y(n);
    std::vector<Tree::Point> p(n,Tree::Point{mint(0),1});
    for (auto& e : p) { std::cin >> x; e.x = x; }
    for (auto& e : y) { std::cin >> x; e = x; }
    const Tree tree(p, mint(0), mint(1), ntt998::convolution);
    const auto result = tree.interpolate(y, [](mint a) { return a.inv(); });
    for (std::size_t i = 0; i < result.size(); ++i)
        std::cout << result[i].val() << (i + 1 == result.size() ? '\n' : ' ');
}

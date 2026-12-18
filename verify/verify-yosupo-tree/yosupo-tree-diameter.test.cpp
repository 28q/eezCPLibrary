#define PROBLEM "https://judge.yosupo.jp/problem/tree_diameter"
#include <iostream>
#include "../../daily/tree/TreeDiameter.hpp"
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n; std::cin >> n;
    std::vector<eez::daily::TreeLengthEdge> e(n - 1);
    for (auto& [u, v, w] : e) std::cin >> u >> v >> w;
    auto ans = eez::daily::tree_diameter(n, e);
    std::cout << ans.length << ' ' << ans.path.size() << '\n';
    for (int v : ans.path) std::cout << v << ' ';
    std::cout << '\n';
}

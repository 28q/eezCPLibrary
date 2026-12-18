#define PROBLEM "https://judge.yosupo.jp/problem/cartesian_tree"
#include "../../daily/data-structure/CartesianTree.hpp"
#include <iostream>
#include <vector>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    std::size_t n;
    if (!(std::cin >> n)) return 0;
    std::vector<long long> a(n);
    for (auto& x : a) std::cin >> x;
    auto tree = eez::daily::cartesian_tree(a);
    for (std::size_t i = 0; i < n; ++i)
        std::cout << (i == tree.root ? i : tree.parent[i]) << (i + 1 == n ? '\n' : ' ');
}

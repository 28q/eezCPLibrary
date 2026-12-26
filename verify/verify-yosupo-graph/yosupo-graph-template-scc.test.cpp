#define PROBLEM "https://judge.yosupo.jp/problem/scc"
#include "../../daily/graph/GraphAlgorithms.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    auto g = eez::daily::DirectedGraph<int>::read(std::cin, n, m, false, 0);
    auto r = eez::daily::strongly_connected_components(g);
    std::cout << r.groups.size() << '\n';
    for (const auto& group : r.groups) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}

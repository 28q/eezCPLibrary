#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"
#include "../../daily/graph/GraphAlgorithms.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    auto g = eez::daily::UndirectedGraph<>::read(std::cin, n, m, true, 0);
    auto r = eez::daily::kruskal_forest(g);
    long long total = 0;
    for (int id : r.edge_ids) total += g.edge(id).cost;
    std::cout << total << '\n';
    for (std::size_t i = 0; i < r.edge_ids.size(); ++i) {
        if (i) std::cout << ' ';
        std::cout << r.edge_ids[i];
    }
    std::cout << '\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"
#include <iostream>
#include "../../daily/graph/KruskalForest.hpp"
int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n, m; std::cin >> n >> m;
    std::vector<eez::daily::KruskalEdge> e(m);
    for (auto& [u, v, w] : e) std::cin >> u >> v >> w;
    auto forest = eez::daily::kruskal_forest(n, e);
    std::int64_t weight = 0;
    for (int id : forest.edge_ids) weight += e[id].weight;
    std::cout << weight << '\n';
    for (int id : forest.edge_ids) std::cout << id << ' ';
    std::cout << '\n';
}

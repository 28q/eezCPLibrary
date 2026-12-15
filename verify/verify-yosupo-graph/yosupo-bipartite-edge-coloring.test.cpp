#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_edge_coloring"
#include "../../daily/graph/BipartiteEdgeColoring.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l, r, m;
    if (!(std::cin >> l >> r >> m)) return 0;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    const auto result = eez::daily::color_bipartite_edges(l, r, edges);
    std::cout << result.colors << '\n';
    for (int c : result.edge_colors) std::cout << c << '\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/minimum_steiner_tree"
#include "../../daily/graph/SteinerIndex.hpp"
#include <cstdint>
#include <iostream>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    using eez::daily::SteinerIndex;
    std::vector<SteinerIndex::Arc> arcs;
    arcs.reserve(std::size_t(m) * 2);
    for (int i = 0; i < m; ++i) {
        int u, v;
        std::uint64_t w;
        std::cin >> u >> v >> w;
        arcs.push_back({u, v, w});
        arcs.push_back({v, u, w});
    }
    int k;
    std::cin >> k;
    std::vector<int> terminals(k);
    for (int& v : terminals) std::cin >> v;
    const SteinerIndex index(n, arcs, terminals);
    const auto tree = index.tree(terminals.front(), index.full_mask()).value();
    // This verifier's constraints guarantee that the optimal cost fits in uint64_t.
    std::cout << static_cast<std::uint64_t>(tree.cost) << ' ' << tree.edges.size() << '\n';
    for (std::size_t i = 0; i < tree.edges.size(); ++i)
        std::cout << tree.edges[i] / 2 << (i + 1 == tree.edges.size() ? '\n' : ' ');
    if (tree.edges.empty()) std::cout << '\n';
}

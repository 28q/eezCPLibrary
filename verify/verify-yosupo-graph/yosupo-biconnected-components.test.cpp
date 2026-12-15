#define PROBLEM "https://judge.yosupo.jp/problem/biconnected_components"
#include "../../daily/graph/BlockCutForest.hpp"
#include <iostream>
#include <utility>
#include <vector>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<int, int>> edges(m);
    for (auto& [u, v] : edges) std::cin >> u >> v;
    const eez::daily::BlockCutForest forest(n, edges);
    std::cout << forest.blocks().size() << '\n';
    for (const auto& block : forest.blocks()) {
        std::cout << block.size();
        for (int v : block) std::cout << ' ' << v;
        std::cout << '\n';
    }
}

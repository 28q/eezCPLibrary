#define PROBLEM "https://judge.yosupo.jp/problem/two_edge_connected_components"
#include "../../daily/graph/Lowlink.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin >> n >> m)) return 0;
    std::vector<std::pair<int,int>> edges(m);
    for (auto& [u,v] : edges) std::cin >> u >> v;
    const eez::daily::Lowlink g(n,edges);
    std::cout << g.groups.size() << '\n';
    for (const auto& group : g.groups) {
        std::cout << group.size();
        for (int v : group) std::cout << ' ' << v;
        std::cout << '\n';
    }
}

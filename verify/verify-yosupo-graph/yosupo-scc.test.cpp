#define PROBLEM "https://judge.yosupo.jp/problem/scc"
#include "../../daily/graph/StronglyConnectedComponents.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n,m; std::cin>>n>>m;
    std::vector<std::vector<int>> g(n);
    while (m--) { int u,v; std::cin>>u>>v; g[u].push_back(v); }
    auto s=eez::daily::strongly_connected_components(g);
    std::cout<<s.groups.size()<<'\n';
    for (auto& row:s.groups) {
        std::cout<<row.size(); for (int v:row) std::cout<<' '<<v;
        std::cout<<'\n';
    }
}

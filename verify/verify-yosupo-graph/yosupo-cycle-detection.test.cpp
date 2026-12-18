#define PROBLEM "https://judge.yosupo.jp/problem/cycle_detection"
#include "../../daily/graph/TopologicalSort.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n,m; std::cin>>n>>m;
    std::vector<std::vector<int>> g(n), ids(n);
    for(int i=0;i<m;++i) { int u,v; std::cin>>u>>v; g[u].push_back(v); ids[u].push_back(i); }
    auto cycle=eez::daily::topological_sort(g).cycle;
    if (cycle.empty()) { std::cout<<"-1\n"; return 0; }
    std::cout<<cycle.size()<<'\n';
    for (std::size_t i=0;i<cycle.size();++i) {
        int u=cycle[i], v=cycle[(i+1)%cycle.size()];
        auto pos=std::find(g[u].begin(),g[u].end(),v)-g[u].begin();
        std::cout<<ids[u][pos]<<'\n';
    }
}

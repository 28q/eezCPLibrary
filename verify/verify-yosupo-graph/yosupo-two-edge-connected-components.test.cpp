#define PROBLEM "https://judge.yosupo.jp/problem/two_edge_connected_components"
#include "../../daily/graph/IncrementalBridgeForest.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    eez::daily::IncrementalBridgeForest graph(n);
    for(int i=0;i<m;++i) {
        int a,b;
        std::cin>>a>>b;
        graph.add_edge(a,b);
    }
    std::vector<std::vector<int>> groups(n);
    int count=0;
    for(int v=0;v<n;++v) {
        auto& g=groups[graph.two_edge_component(v)];
        if(g.empty()) ++count;
        g.push_back(v);
    }
    std::cout<<count<<'\n';
    for(const auto& g:groups) if(!g.empty()) {
        std::cout<<g.size();
        for(int v:g) std::cout<<' '<<v;
        std::cout<<'\n';
    }
}

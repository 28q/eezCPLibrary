#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"
#include "../../daily/graph/ShortestPath.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false); std::cin.tie(nullptr);
    int n,m,s,t; std::cin>>n>>m>>s>>t;
    eez::daily::WeightedDigraph g(n);
    while (m--) { int u,v; std::int64_t c; std::cin>>u>>v>>c; g[u].push_back({v,c}); }
    auto r=eez::daily::dijkstra(g,s);
    if (!r.dist[t]) { std::cout<<"-1\n"; return 0; }
    auto vs=r.path(t); std::cout<<*r.dist[t]<<' '<<vs.size()-1<<'\n';
    for (std::size_t i=1;i<vs.size();++i) std::cout<<vs[i-1]<<' '<<vs[i]<<'\n';
}

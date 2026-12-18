#define PROBLEM "https://judge.yosupo.jp/problem/minimum_steiner_tree"
#include "../../daily/graph/SmallTerminalSteinerForest.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m,k;
    if(!(std::cin>>n>>m)) return 0;
    std::vector<eez::daily::SteinerForestEdge> edges(m);
    for(auto& [u,v,w]:edges) std::cin>>u>>v>>w;
    std::cin>>k;
    std::vector<int> t(k);
    for(int& u:t) std::cin>>u;
    std::vector<std::pair<int,int>> demand;
    for(int i=1;i<k;++i) demand.emplace_back(t[0],t[i]);
    const auto ans=eez::daily::minimum_small_terminal_steiner_forest(n,edges,demand);
    std::cout<<ans->weight<<' '<<ans->edges.size()<<'\n';
    for(auto i:ans->edges) std::cout<<i<<' ';
    std::cout<<'\n';
}

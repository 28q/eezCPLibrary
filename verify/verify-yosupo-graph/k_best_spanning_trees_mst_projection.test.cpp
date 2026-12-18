#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"
#include "../../daily/graph/KBestSpanningTrees.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<eez::daily::KruskalEdge> arcs(m);
    for (auto& [u,v,w]:arcs) std::cin>>u>>v>>w;
    const auto results=eez::daily::k_best_spanning_trees(n,arcs,1);
    std::cout<<results.at(0).weight<<'\n';
    for (auto id:results[0].edges) std::cout<<id<<' ';
    std::cout<<'\n';
}

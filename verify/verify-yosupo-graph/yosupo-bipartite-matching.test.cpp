#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"
#include "../../daily/graph/BipartiteMatchingAnalysis.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l,r,m;
    if (!(std::cin>>l>>r>>m)) return 0;
    std::vector<std::pair<int,int>> edges(m);
    for (auto& [u,v]:edges) std::cin>>u>>v;
    auto answer=eez::daily::analyze_bipartite_matching(l,r,edges);
    std::cout<<answer.matching.size()<<'\n';
    for (int id:answer.matching) {
        auto [u,v]=edges[id];
        std::cout<<u<<' '<<v<<'\n';
    }
}

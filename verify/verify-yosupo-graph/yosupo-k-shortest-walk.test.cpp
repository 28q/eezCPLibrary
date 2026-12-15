#define PROBLEM "https://judge.yosupo.jp/problem/k_shortest_walk"
#include "../../daily/graph/KShortestWalk.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m,s,t,k;
    if (!(std::cin>>n>>m>>s>>t>>k)) return 0;
    std::vector<eez::daily::KShortestWalk::Edge> edges(m);
    for(auto& e:edges) std::cin>>e.from>>e.to>>e.weight;
    eez::daily::KShortestWalk index(n,std::move(edges),t);
    auto walks=index.enumerate(s);
    for(int i=0;i<k;++i) {
        auto w=walks.next();
        if(w) std::cout<<w->cost<<'\n';
        else std::cout<<"-1\n";
    }
}

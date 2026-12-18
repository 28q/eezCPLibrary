#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"
#include "../../daily/graph/CanonicalShortestRoutes.hpp"
#include <iostream>
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m,s,t;
    if (!(std::cin>>n>>m>>s>>t)) return 0;
    std::vector<eez::daily::CanonicalRouteArc> e(m);
    for (auto& x:e) std::cin>>x.from>>x.to>>x.weight;
    const eez::daily::CanonicalShortestRoutes index(n,e,t);
    const auto a=index.route(s);
    if (!a) { std::cout<<-1<<'\n';return 0; }
    std::cout<<a->metric.weight<<' '<<a->metric.hops<<'\n';
    for (auto i:a->edges) std::cout<<e[i].from<<' '<<e[i].to<<'\n';
}

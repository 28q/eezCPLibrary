#define PROBLEM "https://judge.yosupo.jp/problem/shortest_path"
#include "../../daily/graph/ParetoShortestPaths.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m,s,t;
    if (!(std::cin>>n>>m>>s>>t)) return 0;
    std::vector<eez::daily::ParetoPathEdge> e(m);
    for (auto& a:e) { std::cin>>a.from>>a.to>>a.cost; a.resource=0; }
    const eez::daily::ParetoShortestPaths index(n,e,s,0);
    const auto best=index.best_with_budget(t,0);
    if (!best) { std::cout<<-1<<'\n'; return 0; }
    const auto path=index.route(best->handle);
    std::cout<<path.cost<<' '<<path.edges.size()<<'\n';
    for (auto id:path.edges) std::cout<<e[id].from<<' '<<e[id].to<<'\n';
}

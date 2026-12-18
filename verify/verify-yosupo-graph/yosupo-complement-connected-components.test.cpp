#define PROBLEM "https://judge.yosupo.jp/problem/connected_components_of_complement_graph"
#include "../../daily/graph/ComplementGraph.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<std::pair<int,int>> edges(m);
    for (auto& [u,v]:edges) std::cin>>u>>v;
    auto c=eez::daily::ComplementGraph(n,edges).components();
    std::cout<<c.groups.size()<<'\n';
    for (const auto& group:c.groups) {
        std::cout<<group.size();
        for (int v:group) std::cout<<' '<<v;
        std::cout<<'\n';
    }
}

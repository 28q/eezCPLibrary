#define PROBLEM "https://judge.yosupo.jp/problem/chromatic_number"
#include "../../daily/graph/ExactGraphColoring.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<std::pair<int,int>> edges(m);
    for (auto& [u,v]:edges) std::cin>>u>>v;
    std::cout<<eez::daily::exact_graph_coloring(n,edges).color_count<<'\n';
}

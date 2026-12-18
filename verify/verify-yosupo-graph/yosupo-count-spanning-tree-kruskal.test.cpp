#define PROBLEM "https://judge.yosupo.jp/problem/counting_spanning_tree_undirected"
#include "../../daily/graph/MinimumSpanningForestCount.hpp"
#include "../../daily/math/ModInt.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m;
    if (!(std::cin>>n>>m)) return 0;
    std::vector<eez::daily::KruskalEdge> edges(m);
    for (auto& e:edges) { std::cin>>e.u>>e.v; e.weight=0; }
    using Field=eez::daily::ModInt<998244353>;
    const auto result=eez::daily::count_minimum_spanning_forests<Field>(n,edges);
    std::cout<<(result.components==1 ? result.count.value() : 0)<<'\n';
}

#define PROBLEM "https://judge.yosupo.jp/problem/bipartite_independent_set"
#include "../../daily/graph/BipartiteWeightedVertexCover.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l,r,m;
    if(!(std::cin>>l>>r>>m)) return 0;
    const std::vector<long long> ll(l,1),rr(r,1);
    std::vector<std::pair<int,int>> e(m);
    for(auto& [a,b]:e) std::cin>>a>>b;
    const auto x=eez::daily::minimum_weight_bipartite_vertex_cover(ll,rr,e);
    std::cout<<x.independent_weight<<'\n';
    for(int v:x.left_independent) std::cout<<v<<' ';
    for(int v:x.right_independent) std::cout<<l+v<<' ';
    std::cout<<'\n';
}

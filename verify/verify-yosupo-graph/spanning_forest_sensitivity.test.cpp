#define PROBLEM "https://judge.yosupo.jp/problem/minimum_spanning_tree"
#include <iostream>
#include "../../daily/graph/SpanningForestSensitivity.hpp"
int main(){
    using F=eez::daily::SpanningForestSensitivity;
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n,m;
    if(!(std::cin>>n>>m)) return 0;
    std::vector<F::Edge> es(m);
    for(auto& [u,v,w]:es) std::cin>>u>>v>>w;
    const F f(n,es);
    std::cout<<static_cast<std::int64_t>(f.cost())<<'\n';
    for(int e:f.forest()) std::cout<<e<<' ';
    std::cout<<'\n';
}

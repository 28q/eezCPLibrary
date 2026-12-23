// Local sample/constructed-case adapter: https://atcoder.jp/contests/abc233/tasks/abc233_f
// Official constraints imply sum s*(s-1)/2 <= 499500 < 500000. No online verdict.
#include "daily/algorithm/LeafRoutedEdgeSwaps.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
int main() {
    std::ios::sync_with_stdio(false);std::cin.tie(nullptr);
    int n;if(!(std::cin>>n))return 1;
    std::vector<int> p(n),q(n);for(int& x:p)std::cin>>x;std::iota(q.begin(),q.end(),1);
    int m;std::cin>>m;std::vector<std::pair<int,int>> e(m);
    for(auto& [u,v]:e){std::cin>>u>>v;--u;--v;}
    auto h=eez::daily::LeafRoutedEdgeSwaps::build(p,q,e);
    if(!h){std::cout<<"-1\n";return 0;}
    assert(h->count()<=h->component_bound() && h->component_bound()<=500000);
    std::cout<<h->count()<<'\n';bool first=true;
    h->for_each_edge([&](std::size_t id){if(!first)std::cout<<' ';std::cout<<id+1;first=false;});
    std::cout<<'\n';
}

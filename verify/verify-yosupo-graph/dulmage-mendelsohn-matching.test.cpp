#define PROBLEM "https://judge.yosupo.jp/problem/bipartitematching"
#include "../../daily/graph/DulmageMendelsohn.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int l,r,m;
    if(!(std::cin>>l>>r>>m)) return 0;
    std::vector<std::pair<int,int>> e(m);
    for(auto& [a,b]:e) std::cin>>a>>b;
    const auto x=eez::daily::dulmage_mendelsohn(l,r,e);
    std::cout<<x.matching.size()<<'\n';
    for(int id:x.matching) std::cout<<e[id].first<<' '<<e[id].second<<'\n';
}

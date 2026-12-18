#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"
#include "../../daily/tree/TreePathLift.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    auto unit=[](char,char) { return char(0); };
    using Lift=eez::daily::TreePathLift<char,decltype(unit)>;
    std::vector<Lift::Edge> edges(n-1);
    for (auto& e:edges) std::cin>>e.a>>e.b;
    Lift tree(n,edges,0,unit);
    while (q--) {
        int s,t,k;
        std::cin>>s>>t>>k;
        std::cout<<tree.kth_on_path(s,t,k)<<'\n';
    }
}

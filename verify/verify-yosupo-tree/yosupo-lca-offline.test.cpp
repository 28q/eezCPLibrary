#define PROBLEM "https://judge.yosupo.jp/problem/lca"
#include "../../daily/tree/OfflineLCA.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<int> parent(n,-1);
    for (int i=1;i<n;++i) std::cin>>parent[i];
    std::vector<std::pair<int,int>> query(q);
    for (auto& [a,b]:query) std::cin>>a>>b;
    for (int a:eez::daily::offline_lca(parent,query)) std::cout<<a<<'\n';
}

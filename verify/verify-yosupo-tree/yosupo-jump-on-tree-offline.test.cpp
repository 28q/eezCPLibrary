#define PROBLEM "https://judge.yosupo.jp/problem/jump_on_tree"
#include "../../daily/tree/OfflineTreePathPositions.hpp"
#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,q;
    if (!(std::cin>>n>>q)) return 0;
    std::vector<std::vector<int>> adj(n);
    for (int i=1;i<n;++i) {
        int u,v;
        std::cin>>u>>v; adj[u].push_back(v); adj[v].push_back(u);
    }
    std::vector<int> parent(n,-1), todo{0};
    for (std::size_t i=0;i<todo.size();++i) {
        const int u=todo[i];
        for (int v:adj[u]) if (v!=parent[u]) { parent[v]=u; todo.push_back(v); }
    }
    std::vector<eez::daily::TreePathPositionQuery> qs(q);
    for (auto& [a,b,k]:qs) std::cin>>a>>b>>k;
    for (int v:eez::daily::offline_tree_path_positions(parent,qs)) std::cout<<v<<'\n';
}

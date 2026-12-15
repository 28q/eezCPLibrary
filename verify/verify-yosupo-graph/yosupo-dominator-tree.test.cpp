#define PROBLEM "https://judge.yosupo.jp/problem/dominatortree"
#include "../../daily/graph/DominatorTree.hpp"

#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n,m,s;
    if (!(std::cin>>n>>m>>s)) return 0;
    std::vector<std::vector<int>> graph(n);
    for(int i=0;i<m;++i) {
        int a,b;
        std::cin>>a>>b;
        graph[a].push_back(b);
    }
    auto idom=eez::daily::dominator_tree(graph,s);
    for(int v=0;v<n;++v) std::cout<<idom[v]<<(v+1==n?'\n':' ');
}

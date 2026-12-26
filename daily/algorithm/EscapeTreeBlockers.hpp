#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EscapeTreeBlockers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EscapeTreeBlockers.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>

namespace eez::daily {
inline std::vector<int> escape_tree_blockers(std::span<const int> parent) {
    transport_detail::Tree tree(parent);int n=tree.n;
    std::vector<int> leaf(n,-1),d(n);std::queue<int> q;
    for(int i=0;i<n;++i)if(tree.child[i].size()+(parent[i]!=-1)<=1){leaf[i]=i;q.push(i);}
    auto visit=[&](int u,int v){if(v>=0&&leaf[v]==-1){d[v]=d[u]+1;leaf[v]=leaf[u];q.push(v);}};
    while(!q.empty()){int u=q.front();q.pop();visit(u,parent[u]);for(int v:tree.child[u])visit(u,v);}
    std::vector<int> chosen; q.push(tree.root);
    while(!q.empty()){
        int u=q.front();q.pop();
        if(d[u]<=tree.depth[u]){chosen.push_back(leaf[u]);continue;}
        for(int v:tree.child[u])q.push(v);
    }
    return chosen;
}
} // namespace eez::daily

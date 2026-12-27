#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/detail/TransportRootIndex.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/detail/TransportRootIndex.hpp.html
#include "TransportPreorder.hpp"
#include <bit>

namespace eez::daily::transport_detail {
// Rooted order, subtree intervals, LCA and upward jumps in a single index.
struct RootIndex {
    Tree tree;Preorder po;std::vector<std::vector<int>> up;
    explicit RootIndex(std::span<const int> p):tree(p),po(tree){
        up.emplace_back(p.begin(),p.end());up[0][tree.root]=tree.root;
        for(int j=1;j<static_cast<int>(std::bit_width(unsigned(tree.n)));++j){
            const auto& prev=up.back();std::vector<int> a(tree.n);
            for(int i=0;i<tree.n;++i)a[i]=prev[prev[i]];
            up.push_back(std::move(a));
        }
    }
    int jump(int u,int k)const{for(int j=0;k;++j,k>>=1)if(k&1)u=up[j][u];return u;}
    int lca(int a,int b)const{if(po.contains(a,b))return a;if(po.contains(b,a))return b;
        for(int i=size(up.size());i-->0;)if(!po.contains(up[i][a],b))a=up[i][a];
        return up[0][a];}
    int distance(int a,int b)const{int p=lca(a,b);return (tree.depth[a]-tree.depth[p])+(tree.depth[b]-tree.depth[p]);}
};
} // namespace eez::daily::transport_detail

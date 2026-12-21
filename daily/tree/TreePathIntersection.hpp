#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathIntersection.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathIntersection.hpp.html
#include "TreePathLift.hpp"
#include <array>
#include <cstdint>
#include <optional>
#include <utility>

namespace eez::daily {

// Endpoints are ordered along a -> b. A common singleton is returned twice.
template<class T,class Op>
std::optional<std::pair<int,int>> tree_path_intersection(
    const TreePathLift<T,Op>& tree,int a,int b,int c,int d) {
    const int r=tree.root(a);
    if (r!=tree.root(b) || r!=tree.root(c) || r!=tree.root(d)) return std::nullopt;
    auto dist=[&](int x,int y) {
        return std::int64_t(tree.depth(x))+tree.depth(y)-2LL*tree.depth(tree.lca(x,y));
    };
    const auto ab=dist(a,b),cd=dist(c,d);
    std::array<int,10> candidate{a,b,c,d};
    int k=4;
    for (int i=0;i<4;++i)
        for (int j=i+1;j<4;++j) candidate[k++]=tree.lca(candidate[i],candidate[j]);
    int from=-1,to=-1;
    std::int64_t lo=0,hi=0;
    for (int v:candidate) {
        const auto av=dist(a,v);
        if (av+dist(v,b)!=ab || dist(c,v)+dist(v,d)!=cd) continue;
        if (from==-1 || av<lo) { from=v; lo=av; }
        if (to==-1 || av>hi) { to=v; hi=av; }
    }
    if (from==-1) return std::nullopt;
    return std::pair{from,to};
}
}  // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TemporaryTreeShortcutWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TemporaryTreeShortcutWalk.hpp.html
#include "../tree/HeavyLightDecomposition.hpp"
#include <cstdint>

namespace eez::daily {
inline bool temporary_tree_shortcut_walk(const HeavyLightDecomposition& tree,int x,int y,int a,int b,std::uint64_t k) {
    if(x==y) throw std::invalid_argument("distinct shortcut endpoints required");
    auto d=[&](int u,int v)->std::uint64_t {
        int p=tree.lca(u,v);
        return static_cast<unsigned>(tree.depth(u)-tree.depth(p))+
               static_cast<std::uint64_t>(tree.depth(v)-tree.depth(p));
    };
    auto fits=[&](std::uint64_t z){return z<=k && (k-z)%2==0;};
    auto direct=d(a,b), f=d(a,x)+1+d(y,b), r=d(a,y)+1+d(x,b);
    return fits(direct) || fits(f) || fits(r);
}
} // namespace eez::daily

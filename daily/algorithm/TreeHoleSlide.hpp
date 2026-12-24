#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeHoleSlide.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeHoleSlide.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
// Swap the sole blank (-1) with one neighbor; repeated nonblank labels are allowed.
inline std::optional<std::vector<int>> tree_hole_slide(std::span<const int> parent,
        std::span<const int> p,std::span<const int> q) {
    using namespace transport_detail;
    Tree t(parent); check(p.size()==parent.size() && q.size()==p.size());
    auto hole=[](auto a){ auto it=std::find(a.begin(),a.end(),-1);
        check(it!=a.end() && std::find(it+1,a.end(),-1)==a.end()); return int(it-a.begin()); };
    int x=hole(p),y=hole(q); std::vector<int> a,b;
    while(x!=y) {
        if(t.depth[x]>=t.depth[y]) {a.push_back(x);x=parent[x];}
        else {b.push_back(y);y=parent[y];}
    }
    a.push_back(x);a.insert(a.end(),b.rbegin(),b.rend());
    std::vector<int> res(p.begin(),p.end());
    for(std::size_t i=1;i<a.size();++i) std::swap(res[a[i-1]],res[a[i]]);
    if(!std::equal(res.begin(),res.end(),q.begin())) return std::nullopt;
    return a; // blank positions including its starting vertex
}
}

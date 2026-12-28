#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PoweredCitiesAfterLineRetirements.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct PoweredCitiesAfterLineRetirements {
    static std::vector<int> counts(int cities,int plants,const std::vector<std::pair<int,int>>& edges,const std::vector<int>& removals){
        using transport_detail::check;check(cities>=0&&plants>=0&&std::int64_t(cities)+plants<=std::numeric_limits<int>::max()&&cities<std::numeric_limits<int>::max());
        int n=cities+plants,m=transport_detail::size(edges.size());for(auto[u,v]:edges)check(u>=0&&v>=0&&u<n&&v<n);
        std::vector<bool> gone(m);for(int i:removals){check(i>=0&&i<m&&!gone[i]);gone[i]=true;}
        UnionFind uf(cities+1);auto link=[&](int i){auto[u,v]=edges[i];uf.merge(std::min(u,cities),std::min(v,cities));};
        for(int i=0;i<m;++i)if(!gone[i])link(i);
        std::vector<int> out(removals.size());for(std::size_t i=out.size();i-->0;){out[i]=uf.size(cities)-1;link(removals[i]);}return out;
    }
};
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationClosuresForPrefixReach.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StationClosuresForPrefixReach.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <utility>

namespace eez::daily {
struct StationClosuresForPrefixReach {
    using Edge=std::pair<int,int>;
    static std::vector<int> minimum(int n,std::span<const Edge> roads){
        using transport_detail::check;check(n>=0);std::vector<std::vector<int>>g(n);for(auto[a,b]:roads){check(0<=a&&a<n&&0<=b&&b<n);g[a].push_back(b);g[b].push_back(a);}
        std::vector<int> result(n,-1);std::vector<bool> boundary(n);int outside=0;UnionFind uf(n);
        for(int u=0;u<n;++u){if(boundary[u])--outside;
            for(int v:g[u]){if(v<=u)uf.merge(u,v);else if(!boundary[v]){boundary[v]=true;++outside;}}
            if(uf.size(0)==u+1)result[u]=outside;}
        return result;
    }
};
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneWayRingOrientationCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneWayRingOrientationCost.hpp.html
#include "detail/TransportTree.hpp"
#include <array>

namespace eez::daily {
struct OneWayRingOrientationCost {
    struct Road{int from,to;std::uint32_t cost;};struct Plan{std::uint64_t cost=0;std::vector<int> reverse;};
    static Plan minimum(int n,std::span<const Road> roads){
        using transport_detail::check;check(n>=3&&roads.size()==std::size_t(n));std::vector<std::array<int,2>> adj(n);std::vector<int>deg(n);
        for(int i=0;i<n;++i){auto e=roads[i];check(0<=e.from&&e.from<n&&0<=e.to&&e.to<n&&e.from!=e.to);for(int x:{e.from,e.to}){check(deg[x]<2);adj[x][deg[x]++]=i;}}
        for(int d:deg)check(d==2);
        int u=0,prev=-1;Plan a,b;for(int i=0;i<n;++i){check(i==0||u!=0);int id=adj[u][0]==prev?adj[u][1]:adj[u][0];auto e=roads[id];Plan& bad=e.from==u?b:a;
            bad.cost+=e.cost;bad.reverse.push_back(id);u=e.from==u?e.to:e.from;prev=id;}
        check(u==0);return a.cost<=b.cost?a:b;
    }
};
} // namespace eez::daily

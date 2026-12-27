#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BestAdditionalServiceDepot.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BestAdditionalServiceDepot.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <optional>

namespace eez::daily {
struct BestAdditionalServiceDepot {
    struct Road{int u,v;std::uint32_t length;};struct Plan{int station;std::int64_t radius;};
    static std::optional<Plan> choose(int n,const std::vector<Road>& roads,const std::vector<int>& existing) {
        using namespace transport_detail;check(n>0);WeightedDigraph g(n);
        for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,w});g[v].push_back({u,w});}for(int v:existing)check(v>=0&&v<n);
        auto base=dijkstra(g,existing).dist;std::optional<Plan>best;
        for(int c=0;c<n;++c){auto d=dijkstra(g,c).dist;std::int64_t radius=0;bool ok=true;for(int v=0;v<n;++v){
                if(base[v]&&(!d[v]||*base[v]<*d[v]))d[v]=base[v];
                if(!d[v]){ok=false;break;}radius=std::max(radius,*d[v]);}
            if(ok&&(!best||radius<best->radius))best=Plan{c,radius};}
        return best;
    }
};
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroFareRoadForDeliveryList.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroFareRoadForDeliveryList.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct FreeRoadCandidate{int from,to;std::uint32_t length;};
inline std::optional<std::pair<std::uint64_t,int>> zero_fare_road_for_delivery_list(int n,const std::vector<FreeRoadCandidate>& roads,const std::vector<std::pair<int,int>>& trips){
    using namespace transport_detail;check(n>=0);int m=size(roads.size());const U inf=std::numeric_limits<U>::max();
    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);for(auto[a,b,w]:roads){check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}
    for(auto[a,b]:trips)check(a>=0 && a<n && b>=0 && b<n);
    std::vector<std::vector<U>> d(n,std::vector<U>(n,inf));using Q=std::pair<U,int>;
    for(int s=0;s<n;++s){auto& row=d[s];row[s]=0;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;q.emplace(0,s);
        while(!q.empty()){auto[z,v]=q.top();q.pop();if(z!=row[v])continue;for(auto[u,w]:g[v])if(z+w<row[u]){row[u]=z+w;q.emplace(z+w,u);}}}
    for(auto[s,t]:trips)if(d[s][t]==inf)return std::nullopt;
    std::optional<std::pair<U,int>> best;
    for(int i=-1;i<m;++i){U cost=0;bool over=false;for(auto[s,t]:trips){U val=d[s][t];if(i>=0){auto[a,b,w]=roads[i];if(d[s][a]!=inf && d[b][t]!=inf)val=std::min(val,d[s][a]+d[b][t]);
                if(d[s][b]!=inf && d[a][t]!=inf)val=std::min(val,d[s][b]+d[a][t]);}
            if(val>inf-cost){over=true;break;}cost+=val;if(best && cost>=best->first)break;}
        if(!over && (!best || cost<best->first))best=std::pair{cost,i};}
    if(!best)throw std::overflow_error("delivery total");
    return best;
}
} // namespace eez::daily

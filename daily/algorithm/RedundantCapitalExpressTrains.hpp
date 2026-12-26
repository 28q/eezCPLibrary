#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RedundantCapitalExpressTrains.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RedundantCapitalExpressTrains.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct ExpressRoad{int a,b;std::uint32_t weight;};
inline std::vector<int> redundant_capital_express_trains(int n,const std::vector<ExpressRoad>&roads,const std::vector<std::pair<int,std::uint32_t>>&trains,int capital){
    using namespace transport_detail;check(capital>=0&&capital<n);int k=size(trains.size());
    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.weight);g[e.a].emplace_back(e.b,e.weight);g[e.b].emplace_back(e.a,e.weight);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);d[capital]=0;using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;q.emplace(0,capital);
    auto relax=[&](int v,U val){if(val<d[v]){d[v]=val;q.emplace(val,v);}};
    for(auto[v,w]:trains){check(v>=0&&v<n);relax(v,w);}while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[u,w]:g[v])relax(u,x+w);}
    std::vector<bool>covered(n);covered[capital]=true;for(auto[a,b,w]:roads){if(d[a]!=hi&&d[a]+w==d[b])covered[b]=true;if(d[b]!=hi&&d[b]+w==d[a])covered[a]=true;}
    std::vector<int>removed;for(int i=0;i<k;++i){auto[v,w]=trains[i];if(!covered[v]&&w==d[v])covered[v]=true;else removed.push_back(i);}return removed;
}
} // namespace eez::daily

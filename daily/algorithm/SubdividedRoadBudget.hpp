#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubdividedRoadBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubdividedRoadBudget.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct SubdividedRoad {int u,v;std::uint32_t stops;};
inline std::uint64_t subdivided_road_budget(int n,std::span<const SubdividedRoad> roads,int s,std::uint64_t budget){
    using namespace transport_detail;check(s>=0&&s<n);size(roads.size());
    std::vector<std::vector<std::pair<int,U>>> adj(n);
    for(auto [u,v,k]:roads){check(u>=0&&u<n&&v>=0&&v<n&&u!=v);adj[u].emplace_back(v,U(k)+1);adj[v].emplace_back(u,U(k)+1);}
    constexpr U inf=std::numeric_limits<U>::max();using P=std::pair<U,int>;
    std::priority_queue<P,std::vector<P>,std::greater<>> q;std::vector<U>d(n,inf);d[s]=0;q.emplace(0,s);
    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;
        for(auto [v,w]:adj[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}
    U count=0;for(U x:d)count+=x!=inf&&x<=budget;
    for(auto [u,v,k]:roads){
        auto reach=[&](int i)->U{return d[i]!=inf&&d[i]<=budget?std::min<U>(k,budget-d[i]):0;};
        count+=std::min<U>(k,reach(u)+reach(v));
    }return count;
}
} // namespace eez::daily

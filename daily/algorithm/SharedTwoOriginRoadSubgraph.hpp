#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedTwoOriginRoadSubgraph.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct PurchasedRouteArc{int from,to;std::uint32_t cost;};
inline std::optional<std::pair<std::uint64_t,int>> shared_two_origin_road_subgraph(int n,const std::vector<PurchasedRouteArc>& roads,int s,int t,int goal){
    using namespace transport_detail;check(s>=0 && s<n && t>=0 && t<n && goal>=0 && goal<n);using E=std::pair<int,std::uint32_t>;
    std::vector<std::vector<E>> forw(n),rev(n);for(auto[a,b,c]:roads){check(a>=0 && a<n && b>=0 && b<n);forw[a].emplace_back(b,c);rev[b].emplace_back(a,c);}
    const U inf=std::numeric_limits<U>::max();auto run=[&](int start,const auto& g){std::vector<U> d(n,inf);using Q=std::pair<U,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;
        d[start]=0;q.emplace(0,start);while(!q.empty()){auto [x,v]=q.top();q.pop();if(d[v]!=x)continue;for(auto[u,w]:g[v])if(x+w<d[u]){d[u]=x+w;q.emplace(d[u],u);}}
        return d;};
    auto a=run(s,forw),b=run(t,forw),c=run(goal,rev);std::optional<std::pair<U,int>> ans;
    for(int v=0;v<n;++v)if(a[v]!=inf && b[v]!=inf && c[v]!=inf && a[v]<=inf-b[v] && a[v]+b[v]<=inf-c[v]){
        std::pair<U,int> candidate{a[v]+b[v]+c[v],v};if(!ans || candidate<*ans)ans=candidate;}
    return ans;
}
} // namespace eez::daily

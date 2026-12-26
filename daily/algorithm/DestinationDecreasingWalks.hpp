#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DestinationDecreasingWalks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DestinationDecreasingWalks.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <numeric>
#include <queue>
#include <utility>

namespace eez::daily {
struct DistanceWalkRoad{int u,v;std::uint32_t w;};
inline std::uint32_t destination_decreasing_walks(int n,std::span<const DistanceWalkRoad> roads,int s,int t,std::uint32_t mod){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n&&mod>0);
    std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);
    for(auto [a,b,w]:roads){check(a>=0&&a<n&&b>=0&&b<n&&w>0);g[a].emplace_back(b,w);g[b].emplace_back(a,w);}
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<>> q;
    std::vector<U>d(n,std::numeric_limits<U>::max());d[t]=0;q.emplace(0,t);std::vector<int> order;
    while(!q.empty()){auto [x,u]=q.top();q.pop();if(x!=d[u])continue;order.push_back(u);
        for(auto [v,w]:g[u])if(x+w<d[v]){d[v]=x+w;q.emplace(d[v],v);}}
    std::vector<std::uint32_t> ways(n);ways[t]=1%mod;
    for(int u:order)for(auto [v,w]:g[u]){(void)w;if(d[v]<d[u])ways[u]=(U(ways[u])+ways[v])%mod;}
    return ways[s];
}
} // namespace eez::daily

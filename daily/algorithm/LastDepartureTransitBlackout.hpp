#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDepartureTransitBlackout.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDepartureTransitBlackout.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
struct LastDepartureTransitBlackout {
    struct Road {int u,v;std::uint32_t bus,walk;};
    static std::vector<std::int64_t> times(int n,const std::vector<Road>& roads,int goal,std::int64_t deadline,std::int64_t begin,std::int64_t end) {
        using namespace transport_detail;check(n>0&&goal>=0&&goal<n&&deadline>=0&&begin>=0&&begin<end);
        struct Link{int u;std::uint32_t b,w;};std::vector<std::vector<Link>>g(n);
        for(auto [u,v,b,w]:roads){check(0<=u&&u<n&&0<=v&&v<n&&b>0&&w>0);g[u].push_back({v,b,w});g[v].push_back({u,b,w});}
        std::vector<std::int64_t>d(n,-1);d[goal]=deadline;std::priority_queue<std::pair<std::int64_t,int>>q;q.emplace(deadline,goal);
        while(!q.empty()){auto [t,v]=q.top();q.pop();if(d[v]!=t)continue;for(auto [u,b,w]:g[v]){
            auto start=t-b;if(start<end)start=std::min(t,begin)-b;start=std::max(start,t-w);if(start>d[u]){d[u]=start;q.emplace(start,u);}}}
        return d;
    }
};
} // namespace eez::daily

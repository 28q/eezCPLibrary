#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactNearestBeaconPaint.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactNearestBeaconPaint.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<int>> exact_nearest_beacons(int n,std::span<const std::pair<int,int>> roads,
                                   std::span<const std::pair<int,int>> requirements){
    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>>g(n);
    for(auto [a,b]:roads){check(a>=0&&a<n&&b>=0&&b<n);g[a].push_back(b);g[b].push_back(a);}
    auto bfs=[&](const std::vector<int>& seeds){std::vector<int>d(n,-1);std::queue<int>q;
        for(int s:seeds){q.push(s);d[s]=0;}
        while(!q.empty()){int u=q.front();q.pop();for(int v:g[u])if(d[v]<0){d[v]=d[u]+1;q.push(v);}}
        return d;};
    std::vector<int> black(n,1),seeds;
    for(auto [s,k]:requirements){check(s>=0&&s<n&&k>=0);auto d=bfs({s});
        for(int i=0;i<n;++i)if(d[i]>=0&&d[i]<k)black[i]=0;}
    for(int i=0;i<n;++i)if(black[i])seeds.push_back(i);
    if(seeds.empty())return {};
    auto nearest=bfs(seeds);for(auto [s,k]:requirements)if(nearest[s]!=k)return {};
    return black;
}
} // namespace eez::daily

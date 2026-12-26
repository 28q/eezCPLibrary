#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationBeaconRemainingReach.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StationBeaconRemainingReach.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
inline std::vector<int> station_beacon_remaining_reach(int n,const std::vector<std::pair<int,int>>& edges,const std::vector<std::pair<int,int>>& sources){
    using transport_detail::check;check(n>=0);std::vector<std::vector<int>> g(n);
    for(auto [v,w]:edges){check(v>=0 && v<n && w>=0 && w<n);g[v].push_back(w);g[w].push_back(v);}
    std::vector<int> best(n,-1);std::priority_queue<std::pair<int,int>> q;
    for(auto [s,h]:sources){check(s>=0 && s<n && h>=0);if(h>best[s]){best[s]=h;q.emplace(h,s);}}
    while(!q.empty()){auto [h,v]=q.top();q.pop();if(best[v]!=h || h==0)continue;
        for(int u:g[v])if(best[u]<h-1){best[u]=h-1;q.emplace(h-1,u);}
    }return best;
}
} // namespace eez::daily

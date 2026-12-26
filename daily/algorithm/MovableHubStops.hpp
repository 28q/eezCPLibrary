#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MovableHubStops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MovableHubStops.hpp.html
#include "detail/TransportTree.hpp"
#include <queue>
#include <utility>

namespace eez::daily {
inline std::vector<int> movable_hub_stops(int n,std::span<const std::pair<int,int>> edges,
                                          std::span<const int> loose,int s,int t) {
    auto valid=[&](int v){return 0<=v && v<n;};
    transport_detail::check(valid(s) && valid(t)); std::vector<std::vector<int>> adj(n);
    for(auto [a,b]:edges) {transport_detail::check(valid(a)&&valid(b));adj[a].push_back(b);adj[b].push_back(a);}
    for(int v:loose) transport_detail::check(valid(v));
    auto bfs=[&](int u){
        std::vector<int> d(n,n);std::queue<int> q;d[u]=0;q.push(u);
        while(!q.empty()){int v=q.front();q.pop();for(int w:adj[v])if(d[w]==n){d[w]=d[v]+1;q.push(w);}}
        return d;
    };
    auto a=bfs(s),b=bfs(t);int da=n,db=n;
    for(int v:loose) {if(a[v]<n) da=std::min(da,a[v]+1);if(b[v]<n) db=std::min(db,b[v]+1);}
    std::vector<int> ans(n);
    for(int i=0;i<n;++i) {
        auto walk=static_cast<std::int64_t>(std::min(a[i],da))+std::min(b[i],db);
        ans[i]=static_cast<int>(std::min<std::int64_t>(a[t],walk));
        if(ans[i]==n) ans[i]=-1;
    }
    return ans;
}
} // namespace eez::daily

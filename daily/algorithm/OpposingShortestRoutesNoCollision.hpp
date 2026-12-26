#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OpposingShortestRoutesNoCollision.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OpposingShortestRoutesNoCollision.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct OpposingTripRoad{int u,v;std::uint32_t length;};
inline std::uint32_t opposing_shortest_routes_no_collision(int n,const std::vector<OpposingTripRoad>& roads,int a,int b,std::uint32_t mod){
    using namespace transport_detail;check(a>=0 && a<n && b>=0 && b<n && a!=b && mod>0);
    using E=std::pair<int,std::uint32_t>;using Q=std::pair<U,int>;
    std::vector<std::vector<E>> g(n);for(auto[u,v,w]:roads){check(u>=0 && u<n && v>=0 && v<n && w>0);g[u].emplace_back(v,w);g[v].emplace_back(u,w);}
    const U inf=std::numeric_limits<U>::max();
    auto run=[&](int start){std::vector<U>d(n,inf),ways(n);std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;d[start]=0;ways[start]=1%mod;q.emplace(0,start);
        while(!q.empty()){auto [dist,u]=q.top();q.pop();if(d[u]!=dist)continue;
            for(auto[v,w]:g[u]){U next=dist+w;if(next<d[v]){d[v]=next;ways[v]=ways[u];q.emplace(next,v);}else if(next==d[v])ways[v]=(ways[v]+ways[u])%mod;}}
        return std::pair{std::move(d),std::move(ways)};};
    auto [da,wa]=run(a);if(da[b]==inf)return 0;auto [db,wb]=run(b);
    U D=da[b],ans=wa[b]*wa[b]%mod;
    auto exclude=[&](U count){count%=mod;U x=count*count%mod;ans=(ans+mod-x)%mod;};
    for(int v=0;v<n;++v)if(da[v]!=inf && da[v]==db[v] && da[v]*2==D)exclude(wa[v]*wb[v]);
    auto edge=[&](int u,int v,U w){if(da[u]>=D || db[v]>=D || w>D-da[u])return;
        if(db[v]==D-da[u]-w && da[u]*2<D && db[v]*2<D)exclude(wa[u]*wb[v]);};
    for(auto[u,v,w]:roads){edge(u,v,w);edge(v,u,w);}
    return static_cast<std::uint32_t>(ans);
}
} // namespace eez::daily

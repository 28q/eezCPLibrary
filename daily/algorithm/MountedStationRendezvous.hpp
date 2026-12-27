#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MountedStationRendezvous.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MountedStationRendezvous.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <functional>
#include <optional>
#include <queue>
#include <tuple>
#include <utility>

namespace eez::daily {
struct MountedRoad{int a,b;std::uint32_t time;};
inline std::optional<std::pair<std::uint64_t,int>> mounted_station_rendezvous(const std::vector<int>& horse,const std::vector<MountedRoad>& roads,int a,int b){
    using namespace transport_detail;int n=size(horse.size());bits(horse);check(a>=0 && a<n && b>=0 && b<n);std::vector<std::vector<std::pair<int,std::uint32_t>>> g(n);
    for(auto[x,y,w]:roads){check(x>=0 && x<n && y>=0 && y<n && w%2==0);g[x].emplace_back(y,w);g[y].emplace_back(x,w);}
    const U inf=std::numeric_limits<U>::max();auto walk=[&](int s){std::vector<std::array<U,2>> d(n,{inf,inf});std::vector<std::array<int,2>> pickup(n,{-1,-1});using Q=std::tuple<U,int,int>;std::priority_queue<Q,std::vector<Q>,std::greater<Q>> q;
        d[s][horse[s]]=0;if(horse[s])pickup[s][1]=s;q.emplace(0,s,horse[s]);while(!q.empty()){auto[z,v,h]=q.top();q.pop();if(z!=d[v][h])continue;
            for(auto[u,w]:g[v]){int next=h||horse[u];U cost=h?w/2:w;if(z<=inf-cost && z+cost<d[u][next]){d[u][next]=z+cost;pickup[u][next]=h?pickup[v][1]:(horse[u]?u:-1);q.emplace(z+cost,u,next);}}}
        std::vector<std::pair<U,int>> best(n);for(int v=0;v<n;++v){int h=d[v][1]<d[v][0];best[v]={d[v][h],pickup[v][h]};}return best;};
    auto x=walk(a),y=walk(b);std::optional<std::pair<U,int>> ans;for(int v=0;v<n;++v){auto z=std::max(x[v].first,y[v].first);if(z!=inf && (!ans || z<ans->first)){int shared=x[v].second;ans=std::pair{z,shared>=0 && shared==y[v].second?shared:v};}}return ans;
}
} // namespace eez::daily

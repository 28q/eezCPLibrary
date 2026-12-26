#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RechargingStationCapacity.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RechargingStationCapacity.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include "../tree/OfflineLCA.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <tuple>
#include <utility>

namespace eez::daily {
struct RechargeRoad{int a,b;std::uint32_t length;};
inline std::vector<std::optional<std::uint64_t>> recharging_station_capacity(int n,const std::vector<RechargeRoad>&roads,const std::vector<int>&stations,const std::vector<std::pair<int,int>>&missions){
    using namespace transport_detail;check(n>=0);int k=size(stations.size());if(k>std::numeric_limits<int>::max()/2)throw std::length_error("station merge tree");
    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.length);g[e.b].emplace_back(e.a,e.length);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);std::vector<int>owner(n,-1),id(n,-1);using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>pq;
    for(int i=0;i<k;++i){int v=stations[i];check(v>=0&&v<n&&id[v]<0);id[v]=owner[v]=i;d[v]=0;pq.emplace(0,v);}
    while(!pq.empty()){auto[x,v]=pq.top();pq.pop();if(x!=d[v])continue;for(auto[w,len]:g[v])if(x+len<d[w]){
            d[w]=x+len;owner[w]=owner[v];pq.emplace(d[w],w);}}
    std::vector<std::tuple<U,int,int>>cut;for(auto[a,b,w]:roads)if(owner[a]>=0&&owner[a]!=owner[b])cut.emplace_back(d[a]+w+d[b],owner[a],owner[b]);
    std::sort(cut.begin(),cut.end());UnionFind uf(k);std::vector<int>head(k),parent(k,-1);std::vector<U>level(k,0);for(int i=0;i<k;++i)head[i]=i;
    for(auto[w,a,b]:cut){a=uf.leader(a);b=uf.leader(b);if(a==b)continue;int key=size(parent.size());parent[head[a]]=parent[head[b]]=key;parent.push_back(-1);level.push_back(w);uf.merge(a,b);head[uf.leader(a)]=key;}
    std::vector<std::pair<int,int>>queries;for(auto[a,b]:missions){check(a>=0&&a<n&&b>=0&&b<n&&id[a]>=0&&id[b]>=0);queries.emplace_back(id[a],id[b]);}
    auto lca=offline_lca(parent,queries);std::vector<std::optional<U>>ans;ans.reserve(lca.size());for(int v:lca)ans.push_back(v<0?std::nullopt:std::optional<U>(level[v]));
    return ans;
}
} // namespace eez::daily

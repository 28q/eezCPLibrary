#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborBroadcastLabelHistory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborBroadcastLabelHistory.hpp.html
#include "detail/TransportTree.hpp"
#include <cmath>
#include <utility>

namespace eez::daily {
struct NeighborLabelHistory{std::vector<std::int64_t> transmitted,final;};
inline NeighborLabelHistory neighbor_broadcast_label_history(const std::vector<std::int64_t>& initial,const std::vector<std::pair<int,int>>& roads,const std::vector<int>& sources){
    using namespace transport_detail;int n=size(initial.size()),m=size(roads.size()),q=size(sources.size());
    std::vector<std::vector<int>> g(n),heavy_neighbors(n);for(auto[a,b]:roads){check(a>=0 && a<n && b>=0 && b<n);if(a!=b){g[a].push_back(b);g[b].push_back(a);}}
    auto threshold=static_cast<std::size_t>(std::ceil(std::sqrt(2.0*m+1)));for(auto& row:g){std::sort(row.begin(),row.end());row.erase(std::unique(row.begin(),row.end()),row.end());}
    for(int v=0;v<n;++v)for(int u:g[v])if(g[u].size()>=threshold)heavy_neighbors[v].push_back(u);
    using Stamp=std::pair<int,std::int64_t>;std::vector<Stamp> own(n),sent(n,{-2,0});for(int v=0;v<n;++v)own[v]={-1,initial[v]};
    auto get=[&](int v){auto z=own[v];for(int u:heavy_neighbors[v])if(sent[u].first>z.first)z=sent[u];return z.second;};
    NeighborLabelHistory ans;for(int i=0;i<q;++i){int v=sources[i];check(v>=0 && v<n);auto a=get(v);ans.transmitted.push_back(a);
        if(g[v].size()>=threshold)sent[v]={i,a};else for(int u:g[v])own[u]={i,a};}
    for(int v=0;v<n;++v)ans.final.push_back(get(v));
    return ans;
}
} // namespace eez::daily

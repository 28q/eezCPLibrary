#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactCountStationLampEdgeFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactCountStationLampEdgeFlips.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::vector<int>> exact_count_station_lamp_edge_flips(int n,const std::vector<std::pair<int,int>>& edges,int k){
    using namespace transport_detail;check(n>=0 && k>=0 && k<=n);int m=size(edges.size());std::vector<std::vector<std::pair<int,int>>> g(n);
    for(int i=0;i<m;++i){auto[a,b]=edges[i];check(a>=0 && a<n && b>=0 && b<n);g[a].emplace_back(b,i);g[b].emplace_back(a,i);}
    if(k%2)return std::nullopt;
    std::vector<int> p(n,-1),edge(n,-1),ops;std::vector<char> flip(n);
    for(int s=0;s<n;++s)if(p[s]<0){std::vector<int> q{s};p[s]=s;
        for(std::size_t i=0;i<q.size();++i)for(auto[u,j]:g[q[i]])if(p[u]<0){p[u]=q[i];edge[u]=j;q.push_back(u);}
        int take=std::min(k,2*(size(q.size())/2));k-=take;for(int i=0;i<take;++i)flip[q[i]]=1;
        for(auto it=q.rbegin();it!=q.rend();++it)if(*it!=s && flip[*it]){ops.push_back(edge[*it]);flip[p[*it]]^=1;}}
    if(k)return std::nullopt;
    return ops;
}
} // namespace eez::daily

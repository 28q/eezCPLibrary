#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TargetShortestRoadSigns.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TargetShortestRoadSigns.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <functional>
#include <utility>

namespace eez::daily {
struct AdjustableRoad { int u,v; std::uint32_t fare; };
inline std::optional<std::vector<std::uint64_t>> fit_shortest_road_length(int n,std::span<const AdjustableRoad>roads,int s,int t,std::uint32_t target){
    using namespace transport_detail;check(n>0&&s>=0&&s<n&&t>=0&&t<n);
    int m=size(roads.size());U high=U(target)+1;std::vector<U>w;std::vector<std::vector<std::pair<int,int>>>g(n);
    for(int i=0;i<m;++i){auto [u,v,c]=roads[i];check(u>=0&&u<n&&v>=0&&v<n);g[u].push_back({v,i});g[v].push_back({u,i});w.push_back(c?U(c):high);}
    auto dist=[&](){using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
        std::vector<U>d(n,high);d[s]=0;q.emplace(0,s);while(!q.empty()){auto [v,u]=q.top();q.pop();
            if(v!=d[u])continue;
            if(u==t)break;
            for(auto [z,id]:g[u])if(v+w[id]<d[z]){d[z]=v+w[id];q.emplace(d[z],z);}}
        return d[t];};
    auto first=dist();if(first<target)return {};if(first==target)return w;
    for(int i=0;i<m;++i)if(!roads[i].fare){w[i]=1;auto d=dist();if(d<=target){w[i]+=U(target)-d;return w;}}
    return {};
}
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedRoadDiscoverySweeps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedRoadDiscoverySweeps.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
inline int ordered_road_discovery_sweeps(int n,const std::vector<std::pair<int,int>>& roads,int start){
    using namespace transport_detail;
    check(0<=start && start<n && size(roads.size())==n-1);
    std::vector<std::vector<std::pair<int,int>>> g(n);
    for(int i=0;i<n-1;++i){auto [u,v]=roads[i];check(u>=0 && u<n && v>=0 && v<n && u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}
    std::vector<int> prev(n,-2),turn(n,1),q{start};prev[start]=-1;
    int answer=0;for(std::size_t i=0;i<q.size();++i){int u=q[i];for(auto[v,id]:g[u])if(prev[v]==-2){
        prev[v]=id;turn[v]=turn[u]+(id<prev[u]);answer=std::max(answer,turn[v]);q.push_back(v);
    }}
    check(size(q.size())==n);return answer;
}
} // namespace eez::daily

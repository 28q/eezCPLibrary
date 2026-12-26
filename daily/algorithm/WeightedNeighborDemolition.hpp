#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedNeighborDemolition.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedNeighborDemolition.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct NeighborDemolitionResult{std::uint64_t peak;std::vector<int>order;};
inline NeighborDemolitionResult weighted_neighbor_demolition(const std::vector<std::uint32_t>&weight,const std::vector<std::pair<int,int>>&edges){
    using namespace transport_detail;int n=size(weight.size());size(edges.size());std::vector<std::vector<int>>g(n);std::vector<U>d(n);
    for(auto[a,b]:edges){check(a>=0&&a<n&&b>=0&&b<n&&a!=b);g[a].push_back(b);g[b].push_back(a);d[a]+=weight[b];d[b]+=weight[a];}
    using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;for(int v=0;v<n;++v)q.emplace(d[v],v);
    std::vector<bool>removed(n);NeighborDemolitionResult r{0,{}};while(!q.empty()){auto[x,v]=q.top();q.pop();if(removed[v]||d[v]!=x)continue;
        removed[v]=true;r.peak=std::max(r.peak,x);r.order.push_back(v);for(int w:g[v])if(!removed[w]){d[w]-=weight[v];q.emplace(d[w],w);}}
    return r;
}
} // namespace eez::daily

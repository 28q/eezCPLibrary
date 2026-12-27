#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneCycleNetworkSimpleItineraries.hpp.html
#include "detail/TransportTree.hpp"
#include "../data-structure/UnionFind.hpp"
#include <set>
#include <utility>

namespace eez::daily {
struct OneCycleItineraries{std::uint64_t total;std::vector<int> branch_size;};
inline OneCycleItineraries one_cycle_network_simple_itineraries(int n,const std::vector<std::pair<int,int>>& edges){
    using namespace transport_detail;check(n>=3 && edges.size()==static_cast<std::size_t>(n));UnionFind uf(n);std::vector<std::vector<int>> g(n);std::set<std::pair<int,int>> once;
    for(auto[a,b]:edges){check(a>=0 && a<n && b>=0 && b<n && a!=b);check(once.emplace(std::min(a,b),std::max(a,b)).second);uf.merge(a,b);g[a].push_back(b);g[b].push_back(a);}
    std::vector<int> degree(n),count(n,1),q;for(int v=0;v<n;++v){check(uf.leader(v)==uf.leader(0));degree[v]=size(g[v].size());if(degree[v]==1)q.push_back(v);}
    for(std::size_t i=0;i<q.size();++i){int v=q[i];degree[v]=0;for(int u:g[v])if(degree[u]){count[u]+=count[v];if(--degree[u]==1)q.push_back(u);}count[v]=0;}
    U ans=U(n)*(n-1);for(int s:count)if(s)ans-=U(s)*(s-1)/2;
    return {ans,std::move(count)};
}
} // namespace eez::daily

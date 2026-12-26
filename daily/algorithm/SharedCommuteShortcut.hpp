#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedCommuteShortcut.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedCommuteShortcut.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/ShortestPath.hpp"
#include <numeric>
#include <utility>

namespace eez::daily {
struct CommuteRoad{int u,v;std::uint32_t length;};
inline std::pair<std::uint64_t,int> shared_commute_shortcut(std::span<const std::uint32_t>demand,std::span<const CommuteRoad>roads,int home,std::uint32_t time){
    using namespace transport_detail;int n=size(demand.size());check(home>=0&&home<n);WeightedDigraph g(n);
    for(auto [u,v,w]:roads){check(u>=0&&u<n&&v>=0&&v<n&&w>0);g[u].push_back({v,w});g[v].push_back({u,w});}
    auto d=dijkstra(g,home).dist;std::vector<int> order;std::vector<U> mass(demand.begin(),demand.end());
    for(int i=0;i<n;++i){check(d[i]||!demand[i]);if(d[i])order.push_back(i);}
    std::sort(order.begin(),order.end(),[&](int a,int b){return *d[a]>*d[b];});std::pair<U,int>ans{0,0};
    for(int u:order){if(U(*d[u])>time){U cut=U(*d[u])-time;if(mass[u]>std::numeric_limits<U>::max()/cut)throw std::overflow_error("commute savings");
            U value=mass[u]*cut;if(value>ans.first||(value==ans.first&&u<ans.second))ans={value,u};}
        if(u==home)continue;
        int parent=n;for(auto [v,w]:g[u])if(d[v]&&*d[u]-w==*d[v])parent=std::min(parent,v);
        mass[parent]+=mass[u];}
    return ans;
}
} // namespace eez::daily

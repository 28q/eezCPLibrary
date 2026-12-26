#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumTreeMetricItinerary.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumTreeMetricItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>

namespace eez::daily {
struct TreeMetricRoad{int u,v;std::uint32_t weight;};
inline std::uint64_t maximum_tree_metric_itinerary(int n,std::span<const TreeMetricRoad>e){
    using namespace transport_detail;check(n>=0&&e.size()==std::size_t(n?n-1:0));if(n<=1)return 0;
    std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<n-1;++i){auto [u,v,w]=e[i];(void)w;
        check(u>=0&&u<n&&v>=0&&v<n&&u!=v);g[u].emplace_back(v,i);g[v].emplace_back(u,i);}
    std::vector<int>parent(n,-2),via(n,-1),order{0},sz(n,1),maxchild(n);parent[0]=-1;
    for(std::size_t ix=0;ix<order.size();++ix){int u=order[ix];for(auto [v,i]:g[u])if(parent[v]==-2){parent[v]=u;via[v]=i;order.push_back(v);}}
    check(order.size()==std::size_t(n));int cut=-1;for(int j=n-1;j>0;--j){int v=order[j],u=parent[v];sz[u]+=sz[v];
        maxchild[u]=std::max(maxchild[u],sz[v]);if(sz[v]==n-sz[v])cut=via[v];}
    if(cut<0){int center=0;while(std::max(maxchild[center],n-sz[center])>n/2)++center;
        cut=g[center].front().second;for(auto [v,id]:g[center]){(void)v;if(e[id].weight<e[cut].weight)cut=id;}}
    U val=0;for(int v=1;v<n;++v){int id=via[v];U uses=2*U(std::min(sz[v],n-sz[v]))-(id==cut);
        val=add(val,uses*e[id].weight);}return val;
}
} // namespace eez::daily

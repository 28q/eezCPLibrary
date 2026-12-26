#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumWeightShortestPathTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumWeightShortestPathTree.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct RouteTreeRoad{int a,b;std::uint32_t length;};
struct CheapestShortestTree{std::uint64_t weight;std::vector<int>parent_edge;};
inline std::optional<CheapestShortestTree> minimum_weight_shortest_path_tree(int n,const std::vector<RouteTreeRoad>&roads,int capital){
    using namespace transport_detail;check(capital>=0&&capital<n);int m=size(roads.size());std::vector<std::vector<std::pair<int,int>>>g(n);
    for(int i=0;i<m;++i){auto e=roads[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n&&e.length);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}
    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    std::vector<U>d(n,hi);CheapestShortestTree r{0,std::vector<int>(n,-1)};d[capital]=0;q.emplace(0,capital);while(!q.empty()){
        auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,id]:g[v]){U val=x+roads[id].length;int old=r.parent_edge[w];
            if(val<d[w]){d[w]=val;r.parent_edge[w]=id;q.emplace(val,w);}
            else if(val==d[w]&&(old<0||std::pair(roads[id].length,id)<std::pair(roads[old].length,old)))r.parent_edge[w]=id;}}
    for(int i=0;i<n;++i)if(i!=capital){int id=r.parent_edge[i];if(id<0)return std::nullopt;r.weight+=roads[id].length;}
    return r;
}
} // namespace eez::daily

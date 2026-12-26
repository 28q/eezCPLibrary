#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepairOnlyOneShortestRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepairOnlyOneShortestRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct RepairableRouteEdge{int a,b;bool open;};
struct RouteRepairPlan{std::vector<int>route;std::vector<std::pair<int,bool>>edits;};
inline std::optional<RouteRepairPlan> repair_only_one_shortest_route(int n,const std::vector<RepairableRouteEdge>&road,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);int m=size(road.size());std::vector<std::vector<std::pair<int,int>>>g(n);
    for(int i=0;i<m;++i){auto e=road[i];check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,i);g[e.b].emplace_back(e.a,i);}
    std::vector<int>d(n,-1),q{s},saved(n,-1),last(n,-1);d[s]=saved[s]=0;
    for(std::size_t i=0;i<q.size();++i){int v=q[i];for(auto[w,id]:g[v]){
        if(d[w]<0){d[w]=d[v]+1;q.push_back(w);}int score=saved[v]+road[id].open;if(d[w]==d[v]+1&&score>saved[w]){saved[w]=score;last[w]=id;}}}
    if(d[t]<0)return std::nullopt;
    RouteRepairPlan r;std::vector<bool>on(m);for(int v=t;v!=s;){int id=last[v];on[id]=true;r.route.push_back(id);auto e=road[id];v=e.a==v?e.b:e.a;}
    std::reverse(r.route.begin(),r.route.end());for(int i=0;i<m;++i)if(on[i]!=road[i].open)r.edits.emplace_back(i,on[i]);return r;
}
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimumAcyclicRoadCalendar.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimumAcyclicRoadCalendar.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
inline std::optional<std::pair<int,std::vector<int>>> minimum_acyclic_road_calendar(int n,const std::vector<std::pair<int,int>>& arcs){
    using namespace transport_detail;check(n>=0);std::vector<std::vector<int>> g(n);std::vector<std::size_t> deg(n);bool loop=false;
    for(auto[a,b]:arcs){check(a>=0 && a<n && b>=0 && b<n);loop|=a==b;g[a].push_back(b);++deg[b];}
    if(loop)return std::nullopt;
    std::vector<int> q;for(int v=0;v<n;++v)if(!deg[v])q.push_back(v);
    for(std::size_t i=0;i<q.size();++i)for(int u:g[q[i]])if(--deg[u]==0)q.push_back(u);
    int days=arcs.empty()?0:q.size()==static_cast<std::size_t>(n)?1:2;std::vector<int> schedule;for(auto[a,b]:arcs)schedule.push_back(days==2 && a>b);
    return std::make_pair(days,std::move(schedule));
}
} // namespace eez::daily

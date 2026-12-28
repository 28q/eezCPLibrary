#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeastEdgeSimpleRoadCycle.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/Lowlink.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct LeastEdgeSimpleRoadCycle {
    struct Road{int u,v;std::int32_t weight;};struct Plan{std::int32_t weight;std::vector<int>vertices,edges;};
    static std::optional<Plan> find(int n,std::span<const Road> roads){
        using namespace transport_detail;check(n>=0);int m=size(roads.size());std::vector<std::pair<int,int>>e;
        std::vector<std::vector<std::pair<int,int>>>g(n);for(int i=0;i<m;++i){auto[u,v,w]=roads[i];(void)w;check(0<=u&&u<n&&0<=v&&v<n&&u!=v);
            g[u].emplace_back(v,i);g[v].emplace_back(u,i);if(u>v)std::swap(u,v);e.emplace_back(u,v);}
        auto sorted=e;std::sort(sorted.begin(),sorted.end());check(std::adjacent_find(sorted.begin(),sorted.end())==sorted.end());Lowlink low(n,e);
        int best=-1;for(int i=0;i<m;++i)if(!low.is_bridge[i]&&(best<0||roads[i].weight<roads[best].weight))best=i;
        if(best<0)return {};
        auto[s,t]=e[best];std::vector<int>par(n,-1),edge(n),q{s};par[s]=s;for(std::size_t j=0;j<q.size()&&par[t]<0;++j)for(auto[v,id]:g[q[j]])if(id!=best&&par[v]<0){par[v]=q[j];edge[v]=id;q.push_back(v);}
        Plan a{roads[best].weight,{}, {}};for(int v=t;v!=s;v=par[v]){a.vertices.push_back(v);a.edges.push_back(edge[v]);}a.vertices.push_back(s);a.edges.push_back(best);
        return a;
    }
};
} // namespace eez::daily

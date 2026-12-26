#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MostUnavoidableRoadsBetweenStations.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/Lowlink.hpp"
#include <utility>

namespace eez::daily {
struct UnavoidableRoadTrip{int from,to;std::vector<std::size_t> required;};
inline UnavoidableRoadTrip most_unavoidable_roads_between_stations(int n,const std::vector<std::pair<int,int>>& edges){
    using namespace transport_detail;check(n>0);Lowlink low(n,edges);int k=size(low.groups.size());
    std::vector<std::vector<std::pair<int,std::size_t>>> g(k);for(auto[a,b,i]:low.bridge_forest){g[a].emplace_back(b,i);g[b].emplace_back(a,i);}
    std::vector<int> p;std::vector<std::size_t> used(k);
    auto far=[&](int s){p.assign(k,-1);p[s]=s;std::vector<int> q{s};for(std::size_t j=0;j<q.size();++j)for(auto[u,i]:g[q[j]])if(p[u]<0){p[u]=q[j];used[u]=i;q.push_back(u);}
        check(q.size()==low.groups.size());return q.back();};
    int a=far(0),b=far(a);UnavoidableRoadTrip ans{low.groups[a].front(),low.groups[b].front(),{}};
    if(a==b && n>1)ans.to=low.groups[a][1];
    for(int v=b;v!=a;v=p[v])ans.required.push_back(used[v]);
    std::reverse(ans.required.begin(),ans.required.end());return ans;
}
} // namespace eez::daily

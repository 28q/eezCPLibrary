#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MandatoryShortestRoadDiscounts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MandatoryShortestRoadDiscounts.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct MandatoryRoad{int from,to;std::uint32_t weight;};
struct MandatoryRoadClass{bool required=false;std::optional<std::uint32_t>discount;};
inline std::vector<MandatoryRoadClass> mandatory_shortest_road_discounts(int n,const std::vector<MandatoryRoad>&road,int s,int t){
    using namespace transport_detail;check(s>=0&&s<n&&t>=0&&t<n);size(road.size());using E=std::pair<int,std::uint32_t>;
    std::vector<std::vector<E>>g(n),rev(n);for(auto e:road){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.weight);g[e.from].emplace_back(e.to,e.weight);rev[e.to].emplace_back(e.from,e.weight);}
    constexpr U hi=std::numeric_limits<U>::max();using P=std::pair<U,int>;auto shortest=[&](auto&graph,int src){
        std::vector<U>d(n,hi);std::priority_queue<P,std::vector<P>,std::greater<P>>q;d[src]=0;q.emplace(0,src);
        while(!q.empty()){auto[x,v]=q.top();q.pop();if(x!=d[v])continue;for(auto[w,c]:graph[v])if(x+c<d[w]){d[w]=x+c;q.emplace(d[w],w);}}return d;};
    auto d=shortest(g,s),h=shortest(rev,t);std::vector<MandatoryRoadClass>r(road.size());if(d[t]==hi)return r;
    std::vector<U>x=d;std::sort(x.begin(),x.end());x.erase(std::unique(x.begin(),x.end()),x.end());std::vector<int>level(n),diff(x.size());
    for(int v=0;v<n;++v)level[v]=static_cast<int>(std::lower_bound(x.begin(),x.end(),d[v])-x.begin());
    for(auto e:road)if(d[e.from]!=hi&&h[e.to]!=hi&&d[e.from]+e.weight+h[e.to]==d[t]){++diff[level[e.from]];--diff[level[e.to]];}
    for(std::size_t i=1;i<diff.size();++i)diff[i]+=diff[i-1];
    for(std::size_t i=0;i<road.size();++i){auto e=road[i];if(d[e.from]==hi||h[e.to]==hi)continue;U via=d[e.from]+e.weight+h[e.to];
        if(via==d[t]&&diff[level[e.from]]==1){r[i].required=true;continue;}
        U cut=via-d[t]+1;if(cut<e.weight)r[i].discount=static_cast<std::uint32_t>(cut);}
    return r;
}
} // namespace eez::daily

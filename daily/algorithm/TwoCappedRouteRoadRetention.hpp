#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoCappedRouteRoadRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoCappedRouteRoadRetention.hpp.html
#include "detail/TransportHopMatrix.hpp"
#include <optional>

namespace eez::daily {
struct CappedCityJourney{int from,to,limit;};
inline std::optional<int> two_capped_route_road_retention(int n,const std::vector<std::pair<int,int>>&roads,CappedCityJourney p,CappedCityJourney q,std::size_t max_cells=12000000){
    using namespace transport_detail;for(auto a:{p,q})check(a.from>=0&&a.from<n&&a.to>=0&&a.to<n&&a.limit>=0);
    auto d=hop_matrix(n,roads,false,max_cells);int m=size(roads.size());auto direct=[&](auto a){return d[a.from][a.to];};
    if(direct(p)<0||direct(q)<0||direct(p)>p.limit||direct(q)>q.limit)return std::nullopt;
    std::int64_t best=std::int64_t(direct(p))+direct(q);auto trial=[&](int i,int j,auto a)->std::int64_t{
        if(d[a.from][i]<0||d[j][a.to]<0)return std::numeric_limits<std::int64_t>::max();
        return std::int64_t(d[a.from][i])+d[i][j]+d[j][a.to];};
    for(int i=0;i<n;++i)for(int j=0;j<n;++j)if(d[i][j]>=0){auto x=trial(i,j,p);if(x>p.limit)continue;
        auto y=std::min(trial(i,j,q),trial(j,i,q));if(y<=q.limit)best=std::min(best,x+y-d[i][j]);}
    return m-static_cast<int>(best);
}
} // namespace eez::daily

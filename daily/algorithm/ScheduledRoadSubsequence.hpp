#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledRoadSubsequence.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledRoadSubsequence.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct ScheduledRoad{int from,to;std::int32_t cost;};
struct ScheduledSubpath{std::int64_t cost;std::vector<int>positions;};
inline std::optional<ScheduledSubpath> scheduled_road_subsequence(int n,const std::vector<ScheduledRoad>&edges,const std::vector<int>& permits,int source,int target){
    using namespace transport_detail;check(source>=0&&source<n&&target>=0&&target<n);int m=size(edges.size()),k=size(permits.size());
    for(auto e:edges)check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);
    constexpr auto hi=std::numeric_limits<std::int64_t>::max();std::vector<std::int64_t>d(n,hi);d[source]=0;
    std::vector<int>end(n,-1);std::vector<std::pair<int,int>>witness;for(int i=0;i<k;++i){int id=permits[i];check(id>=0&&id<m);auto e=edges[id];
        if(d[e.from]!=hi&&d[e.from]+e.cost<d[e.to]){auto cost=d[e.from]+e.cost;int prev=end[e.from];end[e.to]=size(witness.size());witness.emplace_back(i,prev);d[e.to]=cost;}}
    if(d[target]==hi)return std::nullopt;
    ScheduledSubpath out{d[target],{}};for(int j=end[target];j>=0;j=witness[j].second)out.positions.push_back(witness[j].first);
    std::reverse(out.positions.begin(),out.positions.end());return out;
}
} // namespace eez::daily

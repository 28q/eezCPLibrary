#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BlockedStationDepartureTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BlockedStationDepartureTimes.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct BlockedDepartureRoad{int a,b;std::uint32_t minutes;};
inline std::optional<std::uint64_t> blocked_station_departure_times(std::vector<std::vector<std::uint32_t>> banned,
    const std::vector<BlockedDepartureRoad>&roads,int src,int dest,std::uint32_t begin=0){
    using namespace transport_detail;int n=size(banned.size());check(src>=0&&src<n&&dest>=0&&dest<n);using R=std::pair<U,U>;
    std::vector<std::vector<R>>runs(n);for(int v=0;v<n;++v){auto&a=banned[v];std::sort(a.begin(),a.end());auto&r=runs[v];for(U t:a){
            if(r.empty()||r.back().second+1<t)r.emplace_back(t,t);else r.back().second=std::max(r.back().second,t);}}
    std::vector<std::vector<std::pair<int,std::uint32_t>>>g(n);for(auto e:roads){check(e.a>=0&&e.a<n&&e.b>=0&&e.b<n);g[e.a].emplace_back(e.b,e.minutes);g[e.b].emplace_back(e.a,e.minutes);}
    constexpr U hi=std::numeric_limits<U>::max();std::vector<U>d(n,hi);using P=std::pair<U,int>;std::priority_queue<P,std::vector<P>,std::greater<P>>q;
    d[src]=begin;q.emplace(begin,src);while(!q.empty()){auto[time,v]=q.top();q.pop();if(time!=d[v])continue;if(v==dest)return time;
        auto&r=runs[v];auto it=std::upper_bound(r.begin(),r.end(),R{time,hi});if(it!=r.begin()){--it;if(it->second>=time)time=it->second+1;}
        for(auto[w,c]:g[v])if(time+c<d[w]){d[w]=time+c;q.emplace(d[w],w);}}
    return std::nullopt;
}
} // namespace eez::daily

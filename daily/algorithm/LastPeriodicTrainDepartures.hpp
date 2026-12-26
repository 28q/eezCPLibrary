#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastPeriodicTrainDepartures.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastPeriodicTrainDepartures.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <utility>

namespace eez::daily {
struct RepeatingTrain{int from,to;std::uint32_t first,period,count,ride;};
inline std::vector<std::optional<std::uint64_t>> last_periodic_train_departures(int n,const std::vector<RepeatingTrain>& schedules,int target,
    std::uint64_t deadline=std::numeric_limits<std::uint64_t>::max()){
    using namespace transport_detail;check(target>=0&&target<n);std::vector<std::vector<RepeatingTrain>>in(n);
    for(auto e:schedules){check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n);if(e.count)in[e.to].push_back(e);}
    std::vector<std::optional<U>>d(n);d[target]=deadline;std::priority_queue<std::pair<U,int>>q;q.emplace(deadline,target);
    while(!q.empty()){auto [time,v]=q.top();q.pop();if(d[v]!=time)continue;
        for(auto e:in[v]){if(U(e.first)+e.ride>time)continue;
            U idx=e.period?std::min<U>(e.count-1,(time-e.ride-e.first)/e.period):0;
            U depart=U(e.first)+idx*e.period;if(!d[e.from]||*d[e.from]<depart){d[e.from]=depart;q.emplace(depart,e.from);}}}
    return d;
}
} // namespace eez::daily

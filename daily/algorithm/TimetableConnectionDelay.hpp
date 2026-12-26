#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimetableConnectionDelay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimetableConnectionDelay.hpp.html
#include "detail/TransportTree.hpp"
#include <tuple>

namespace eez::daily {
struct DelayProtectedTrip{int from,to;std::uint32_t departure,arrival,min_delay;};
inline std::vector<std::uint64_t> timetable_connection_delay(int n,const std::vector<DelayProtectedTrip>& trips){
    using namespace transport_detail;check(n>=0);std::vector<std::tuple<std::uint32_t,bool,std::size_t>> events;
    for(std::size_t i=0;i<trips.size();++i){auto e=trips[i];check(e.from>=0&&e.from<n&&e.to>=0&&e.to<n&&e.departure<e.arrival);
        events.emplace_back(e.departure,true,i);events.emplace_back(e.arrival,false,i);}
    std::sort(events.begin(),events.end());std::vector<U>latest(n),delay(trips.size());
    for(auto [t,depart,i]:events){auto e=trips[i];if(depart)delay[i]=std::max(U(t)+e.min_delay,latest[e.from])-t;
        else latest[e.to]=std::max(latest[e.to],U(t)+delay[i]);}
    return delay;
}
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TimedFerryConvoys.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TimedFerryConvoys.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
struct TimedFerryPlan {std::uint64_t finish=0;struct Trip {int end;std::uint64_t depart;};std::vector<Trip> trips;};
// All cars start at one bank; empty return; minimize last arrival then number of trips.
inline std::optional<TimedFerryPlan> timed_ferry_convoys(std::span<const std::uint64_t> arrivals,
        int capacity,std::uint64_t crossing){
    using namespace transport_detail;const int n=size(arrivals.size());check(capacity>=0);
    check(std::is_sorted(arrivals.begin(),arrivals.end()));TimedFerryPlan ans;if(n==0)return ans;if(!capacity)return std::nullopt;
    int end=1+(n-1)%capacity;U ready=0;
    for(;;){U depart=std::max(ready,arrivals[end-1]);ans.trips.push_back({end,depart});
        ans.finish=add(depart,crossing);if(end==n)break;
        ready=add(ans.finish,crossing);end+=capacity;
    }
    return ans;
}
}

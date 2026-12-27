#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDepotTimetableStocks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDepotTimetableStocks.hpp.html
#include "detail/TransportTree.hpp"
#include <array>
#include <utility>

namespace eez::daily {
struct TwoDepotTimetableStocks {
    struct Trip{int from;std::uint32_t depart,arrive;};
    static std::array<int,2> minimum(std::span<const Trip> trips,std::uint32_t turnaround){
        using namespace transport_detail;(void)size(trips.size());std::array<std::vector<std::pair<U,int>>,2> events;
        for(auto[from,d,a]:trips){check((from==0||from==1)&&a>d);events[from].emplace_back(d,1);events[1-from].emplace_back(U(a)+turnaround,-1);}
        std::array<int,2> ans{};for(int s=0;s<2;++s){auto&e=events[s];std::sort(e.begin(),e.end());int need=0;
            for(auto [tm,k]:e){(void)tm;need+=k;ans[s]=std::max(ans[s],need);}}
        return ans;
    }
};
} // namespace eez::daily

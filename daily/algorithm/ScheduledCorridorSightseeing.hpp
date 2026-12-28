#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ScheduledCorridorSightseeing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ScheduledCorridorSightseeing.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>

namespace eez::daily {
struct ScheduledCorridorSightseeing {
    struct Leg{std::uint32_t first,period,travel;};struct Plan{int stops;std::uint64_t arrival;};
    static std::optional<Plan> best(const std::vector<Leg>& legs,std::uint32_t visit,std::uint64_t deadline) {
        using namespace transport_detail;int n=size(legs.size());std::vector<std::optional<U>>dp(1,U{0});
        for(int i=0;i<n;++i){auto [first,f,tr]=legs[i];check(f>0);std::vector<std::optional<U>>next(std::size_t(i)+2);
            for(int j=0;j<=i;++j)if(dp[j])for(int take=0;take<2;++take){U v=*dp[j],stop=take?visit:0;if(stop>deadline-v)continue;v+=stop;
                U wait=v<first?first-v:(f-(v-first)%f)%f;if(wait>deadline-v)continue;v+=wait;if(tr>deadline-v)continue;v+=tr;
                auto& d=next[j+take];if(!d||v<*d)d=v;}
            dp.swap(next);}
        for(int j=n;;--j){if(dp[j])return Plan{j,*dp[j]};if(!j)break;}return std::nullopt;
    }
};
} // namespace eez::daily

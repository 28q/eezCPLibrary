#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamEfficiencyPerformance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TeamEfficiencyPerformance.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PerformanceWorker { std::uint32_t speed,efficiency; };
inline std::uint64_t maximum_team_performance(std::span<const PerformanceWorker> workers,std::uint32_t k) {
    if (!k) return 0;
    if (workers.size()>std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many workers");
    std::vector<PerformanceWorker> v(workers.begin(),workers.end());
    std::sort(v.begin(),v.end(),[](auto a,auto b){return a.efficiency>b.efficiency;});
    using U=std::uint64_t;
    std::priority_queue<std::uint32_t,std::vector<std::uint32_t>,std::greater<>> best;
    U sum=0,ans=0;
    for(auto [s,e]:v){
        best.push(s); sum+=s;
        if(best.size()>k){sum-=best.top();best.pop();}
        if(e && sum>std::numeric_limits<U>::max()/e) throw std::overflow_error("team performance");
        ans=std::max(ans,sum*e);
    }
    return ans;
}
} // namespace eez::daily

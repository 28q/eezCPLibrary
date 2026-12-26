#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedFifoServerDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedFifoServerDispatch.hpp.html
#include "detail/TransportTree.hpp"
#include <functional>
#include <queue>
#include <utility>

namespace eez::daily {
struct FifoServerAssignment {int server;std::uint64_t start;};
inline std::vector<FifoServerAssignment> weighted_fifo_dispatch(std::span<const int> weights,
                        std::span<const std::pair<std::uint32_t,std::uint32_t>> jobs) {
    using namespace transport_detail;
    check(!weights.empty());int n=size(weights.size());size(jobs.size());
    using Ready=std::pair<int,int>;using Busy=std::pair<U,int>;
    std::priority_queue<Ready,std::vector<Ready>,std::greater<>> ready;
    std::priority_queue<Busy,std::vector<Busy>,std::greater<>> busy;
    for(int i=0;i<n;++i)ready.emplace(weights[i],i);
    U now=0;std::uint32_t prior=0;
    std::vector<FifoServerAssignment> ans;ans.reserve(jobs.size());
    for(auto [arrival,duration]:jobs) {
        check(arrival>=prior);prior=arrival;
        now=std::max<U>(now,arrival);
        if(ready.empty())now=std::max(now,busy.top().first);
        while(!busy.empty()&&busy.top().first<=now){int v=busy.top().second;busy.pop();ready.emplace(weights[v],v);}
        int v=ready.top().second;ready.pop();ans.push_back({v,now});busy.emplace(now+duration,v);
    }
    return ans;
}
} // namespace eez::daily

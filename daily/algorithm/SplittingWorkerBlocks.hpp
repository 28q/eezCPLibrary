#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SplittingWorkerBlocks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SplittingWorkerBlocks.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t split_worker_finish(std::span<const std::uint32_t> durations,std::uint32_t split){
    std::priority_queue<std::uint64_t,std::vector<std::uint64_t>,std::greater<>> q(durations.begin(),durations.end());
    while(q.size()>1){q.pop();auto t=q.top();q.pop();if(t>std::numeric_limits<std::uint64_t>::max()-split)throw std::overflow_error("build time");q.push(t+split);}
    return q.empty()?0:q.top();
}
} // namespace eez::daily

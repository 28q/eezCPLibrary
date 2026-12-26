#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ActiveCohortRewards.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ActiveCohortRewards.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint64_t> active_cohort_rewards(std::uint32_t n,std::span<const std::uint32_t> toggles){
    using U=std::uint64_t;if(toggles.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("toggle count");
    std::vector<U> scores(n),start(n);std::vector<bool> active(n);U total=0,count=0;
    for(auto i:toggles){if(i>=n)throw std::out_of_range("participant");if(active[i]){scores[i]+=total-start[i];--count;}else{start[i]=total;++count;}active[i]=!active[i];total+=count;}
    for(std::size_t i=0;i<n;++i)if(active[i])scores[i]+=total-start[i];
    return scores;
}
} // namespace eez::daily

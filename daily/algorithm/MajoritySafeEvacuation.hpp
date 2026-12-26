#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajoritySafeEvacuation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MajoritySafeEvacuation.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
using EvacuationStep=std::pair<std::size_t,std::optional<std::size_t>>;
inline std::optional<std::vector<EvacuationStep>> majority_safe_evacuation(std::span<const std::uint32_t> counts){
    using U=std::uint64_t;using Node=std::pair<std::uint32_t,std::size_t>;
    std::vector<Node> initial;U left=0;
    for(std::size_t i=0;i<counts.size();++i)if(counts[i]){
        if(counts[i]>std::numeric_limits<U>::max()-left)throw std::overflow_error("evacuees");
        left+=counts[i];initial.emplace_back(counts[i],i);
    }
    std::priority_queue<Node> q(std::less<Node>{},std::move(initial));std::vector<EvacuationStep> plan;
    auto take=[&](){auto [cnt,id]=q.top();q.pop();if(--cnt)q.emplace(cnt,id);--left;return id;};
    auto bad=[&](){return !q.empty() && q.top().first>left/2;};
    while(left){EvacuationStep s{take(),std::nullopt};if(bad())s.second=take();if(bad())return std::nullopt;plan.push_back(s);}
    return plan;
}
} // namespace eez::daily

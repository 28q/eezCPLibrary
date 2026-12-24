#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LeftmostUphillIncrement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LeftmostUphillIncrement.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
// Repeatedly add 1 at the leftmost i with p[i]<p[i+1]. Locate one 1-based step.
inline std::optional<std::size_t> leftmost_uphill_increment(std::span<const int> p,std::uint64_t step){
    if(!step)return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::vector<std::pair<int,std::size_t>> runs;
    for(std::size_t j=0;j<p.size();++j){
        auto l=j;
        while(!runs.empty() && runs.back().first<p[j]){
            const auto [v,start]=runs.back();runs.pop_back();l=start;
            const int to=runs.empty()?p[j]:std::min(p[j],runs.back().first);
            const std::size_t width=j-l;
            const std::uint64_t delta=std::uint64_t(std::int64_t(to)-v)*width;
            if(step<=delta)return j-1-std::size_t((step-1)%width);
            step-=delta;
        }
        if(runs.empty() || runs.back().first>p[j])runs.emplace_back(p[j],l);
    }
    return std::nullopt;
}
}  // namespace eez::daily

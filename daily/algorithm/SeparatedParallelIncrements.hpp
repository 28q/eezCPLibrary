#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedParallelIncrements.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedParallelIncrements.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SeparatedIncrementAnswer {
    std::int64_t rounds;
    // Position i increments in 'length' consecutive round IDs modulo rounds.
    struct Arc{std::int64_t begin,length;};
    std::vector<Arc> per_index;
};
// In a round, increment a subset of indices by one, pairwise separation >= gap.
inline std::optional<SeparatedIncrementAnswer> separated_parallel_increments(
        std::span<const int> p,std::span<const int> q,std::size_t gap){
    if(p.size()!=q.size() || !gap)return std::nullopt;
    if(p.size()>std::size_t(std::numeric_limits<int>::max()))throw std::length_error("sequence too long");
    std::int64_t active=0,m=0;
    for(std::size_t i=0;i<p.size();++i){
        const auto d=std::int64_t(q[i])-p[i];if(d<0)return std::nullopt;
        if(i>=gap)active-=std::int64_t(q[i-gap])-p[i-gap];
        active+=d;m=std::max(m,active);
    }
    SeparatedIncrementAnswer out{m,{}};std::int64_t start=0;
    for(std::size_t i=0;i<p.size();++i){
        const auto d=std::int64_t(q[i])-p[i];out.per_index.push_back({start,d});
        if(m)start=d>=m-start?d-(m-start):start+d;
    }
    return out;
}
}  // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeCounterTransferPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeCounterTransferPlan.hpp.html
#include <algorithm>
#include <array>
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
inline std::optional<std::vector<std::uint8_t>> three_counter_transfers(std::array<std::uint32_t,3> initial,std::span<const std::pair<std::uint8_t,std::uint8_t>> pairs){
    if(pairs.size()>std::numeric_limits<std::uint32_t>::max())throw std::length_error("step count");
    for(auto [a,b]:pairs)if(a>=3||b>=3||a==b)throw std::invalid_argument("distinct pair in 0..2");
    std::array<std::uint64_t,3> c{initial[0],initial[1],initial[2]};std::vector<std::uint8_t> answer;answer.reserve(pairs.size());
    for(std::size_t i=0;i<pairs.size();++i){auto [a,b]=pairs[i];if(!c[a]&&!c[b])return std::nullopt;
        if(c[a]>c[b] || (c[a]==c[b]&&i+1<pairs.size()&&pairs[i+1].first!=a&&pairs[i+1].second!=a))std::swap(a,b);
        ++c[a];--c[b];answer.push_back(a);}
    return answer;
}
} // namespace eez::daily

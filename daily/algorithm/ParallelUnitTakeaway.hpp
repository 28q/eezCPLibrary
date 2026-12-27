#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelUnitTakeaway.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelUnitTakeaway.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::size_t>> parallel_unit_takeaway(std::span<const std::uint64_t> piles){
    std::vector<std::size_t> ids;for(std::size_t i=0;i<piles.size();++i)if(piles[i]&1)ids.push_back(i);if(ids.empty())return std::nullopt;return ids;
}
} // namespace eez::daily

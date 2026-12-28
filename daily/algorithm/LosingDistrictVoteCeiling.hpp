#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LosingDistrictVoteCeiling.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LosingDistrictVoteCeiling.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::vector<std::uint32_t>>
losing_district_vote_ceiling(std::span<const std::uint32_t> pop, std::size_t win_limit) {
  std::vector<std::size_t> idx(pop.size());
  std::iota(idx.begin(), idx.end(), std::size_t{0});
  std::sort(idx.begin(), idx.end(), [&](auto a, auto b) { return pop[a] > pop[b]; });
  std::vector<std::uint32_t> v(pop.size());
  std::uint64_t total = 0;
  for (std::size_t i = 0; i < idx.size(); ++i) {
    auto j = idx[i];
    if (!(pop[j] & 1)) {
      throw std::invalid_argument("positive odd population required");
    }
    v[j] = i < win_limit ? pop[j] : pop[j] / 2;
    total += v[j];
  }
  return {total, std::move(v)};
}
} // namespace eez::daily

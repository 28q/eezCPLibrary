// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestHalvingOrderStatistic.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestHalvingOrderStatistic.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct HalvedLength {
  std::uint32_t odd;
  int exponent;
};
inline HalvedLength longest_halving_order_statistic(const std::vector<int> &lengths,
                                                    std::uint64_t steps, std::uint64_t rank) {
  using U = std::uint64_t;
  struct More {
    bool operator()(HalvedLength a, HalvedLength b) const {
      int x = int(std::bit_width(a.odd)), y = int(std::bit_width(b.odd));
      if (a.exponent + x != b.exponent + y) {
        return a.exponent + x > b.exponent + y;
      }
      return (U(a.odd) << y) > (U(b.odd) << x);
    }
  };
  if (lengths.empty() || steps > std::numeric_limits<U>::max() - lengths.size() || !rank ||
      rank > U(lengths.size()) + steps) {
    throw std::invalid_argument("invalid cardinality or rank");
  }
  std::map<HalvedLength, U, More> bag;
  for (int v : lengths) {
    if (v <= 0) {
      throw std::invalid_argument("length must be positive");
    }
    auto u = std::uint32_t(v);
    int z = std::countr_zero(u);
    ++bag[{u >> z, z}];
  }
  while (steps) {
    auto it = bag.begin();
    auto key = it->first;
    auto n = std::min(it->second, steps);
    steps -= n;
    it->second -= n;
    if (!it->second) {
      bag.erase(it);
    }
    --key.exponent;
    bag[key] += 2 * n;
  }
  for (auto [x, n] : bag) {
    if (rank <= n) {
      return x;
    }
    rank -= n;
  }
  throw std::logic_error("rank not found");
}
} // namespace eez::daily

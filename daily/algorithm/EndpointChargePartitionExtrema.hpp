// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EndpointChargePartitionExtrema.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EndpointChargePartitionExtrema.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::int64_t, std::int64_t>>
endpoint_charge_partition_extrema(const std::vector<int> &a) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::vector<std::pair<I, I>> out;
  if (a.empty()) {
    return out;
  }
  std::vector<I> cut;
  for (std::size_t i = 1; i < a.size(); ++i) {
    cut.push_back(I(a[i - 1]) + a[i]);
  }
  std::sort(cut.begin(), cut.end());
  I lo = I(a.front()) + a.back(), hi = lo;
  out.emplace_back(lo, hi);
  for (std::size_t i = 0; i < cut.size(); ++i) {
    lo += cut[i];
    hi += cut[cut.size() - 1 - i];
    out.emplace_back(lo, hi);
  }
  return out;
}
} // namespace eez::daily

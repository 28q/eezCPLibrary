#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentAndMergeMinimumOr.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentAndMergeMinimumOr.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AndMergeOrPlan {
  std::uint32_t value;
  std::vector<int> ends;
};
// ends gives exclusive ends of nonempty groups, each collapsed by AND.
inline AndMergeOrPlan adjacent_and_merge_minimum_or(const std::vector<std::uint32_t> &a, int k) {
  if (k < 0) {
    throw std::invalid_argument("negative merge budget");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  int n = static_cast<int>(a.size());
  if (!n) {
    return {0, {}};
  }
  int need = std::max(1, n - k);
  const auto groups = [&](std::uint32_t forbid, std::vector<int> *out) {
    std::uint32_t v = forbid;
    int count = 0;
    for (int i = 0; i < n; ++i) {
      v &= a[i];
      if (!v) {
        ++count;
        v = forbid;
        if (out) {
          out->push_back(i + 1);
        }
      }
    }
    if (out && !out->empty()) {
      out->back() = n; // append the uncut suffix to a valid group
    }
    return count;
  };
  std::uint32_t mask = 0;
  for (int i = 31; i >= 0; --i) {
    auto cand = mask | (std::uint32_t{1} << i);
    if (groups(cand, nullptr) >= need) {
      mask = cand;
    }
  }
  std::vector<int> ends;
  groups(mask, &ends);
  std::uint32_t value = 0;
  int l = 0;
  for (auto r : ends) {
    std::uint32_t v = ~std::uint32_t{0};
    while (l < r) {
      v &= a[l++];
    }
    value |= v;
  }
  return {value, std::move(ends)};
}
} // namespace eez::daily

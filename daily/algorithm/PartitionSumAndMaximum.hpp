// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PartitionSumAndMaximum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PartitionSumAndMaximum.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PartitionAndResult {
  std::uint64_t value = 0;
  std::vector<int> ends;
};
inline PartitionAndResult partition_sum_and_maximum(const std::vector<int> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using U = std::uint64_t;
  int n = (int)a.size();
  if (k < 0 || k > n || (!k && n)) {
    throw std::invalid_argument("invalid number of blocks");
  }
  std::vector<U> s(n + 1);
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative entry");
    }
    s[i + 1] = s[i] + a[i];
  }
  if (!n) {
    return {};
  }
  std::vector<std::vector<int>> from(k + 1, std::vector<int>(n + 1, -1));
  auto can = [&](U mask) {
    for (auto &row : from) {
      std::fill(row.begin(), row.end(), -1);
    }
    from[0][0] = 0;
    for (int j = 1; j <= k; ++j) {
      for (int r = j; r <= n; ++r) {
        for (int l = j - 1; l < r; ++l) {
          if (from[j - 1][l] >= 0 && ((s[r] - s[l]) & mask) == mask) {
            from[j][r] = l;
            break;
          }
        }
      }
    }
    return from[k][n] >= 0;
  };
  PartitionAndResult out;
  for (int b = static_cast<int>(std::bit_width(s[n])) - 1; b >= 0; --b) {
    U t = out.value | (U(1) << b);
    if (can(t)) {
      out.value = t;
    }
  }
  can(out.value);
  int r = n;
  for (int j = k; j > 0; --j) {
    out.ends.push_back(r);
    r = from[j][r];
  }
  std::reverse(out.ends.begin(), out.ends.end());
  return out;
}
} // namespace eez::daily

// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LongestIncreasingParticipation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LongestIncreasingParticipation.hpp.html
#pragma once
#include "LongestIncreasingSubsequence.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IncreasingParticipation {
  int length;
  std::vector<int> kind, rank;
};
inline IncreasingParticipation longest_increasing_participation(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  IncreasingParticipation out{0, std::vector<int>(n), std::vector<int>(n)};
  if (!n) {
    return out;
  }
  auto left = longest_increasing_subsequence(a);
  std::vector<int> rev(a.rbegin(), a.rend());
  auto right = longest_increasing_subsequence(rev, LisOrder::strict, std::greater<int>{});
  out.length = int(left.indices.size());
  std::vector<int> per(out.length + 1);
  for (int i = 0; i < n; ++i) {
    int l = int(left.ending_length[i]), r = int(right.ending_length[n - 1 - i]);
    out.rank[i] = l;
    if (l + r - 1 == out.length) {
      out.kind[i] = 1;
      ++per[l];
    }
  }
  for (int i = 0; i < n; ++i) {
    if (out.kind[i] && per[out.rank[i]] == 1) {
      out.kind[i] = 2;
    }
  }
  return out;
}
} // namespace eez::daily

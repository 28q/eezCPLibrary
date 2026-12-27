// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPhaseSegmentAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPhaseSegmentAssignment.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PhaseSegmentAssignment {
  std::int64_t score;
  std::vector<int> ends;
};
inline std::optional<PhaseSegmentAssignment>
ordered_phase_segment_assignment(const std::vector<std::vector<int>> &scores) {
  using I = std::int64_t;
  if (scores.empty()) {
    return PhaseSegmentAssignment{0, {}};
  }
  auto size = scores[0].size();
  for (const auto &s : scores) {
    if (s.size() != size) {
      throw std::invalid_argument("unequal phase lengths");
    }
  }
  if (scores.size() > size) {
    return std::nullopt;
  }
  if (size > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int k = int(scores.size()), n = int(size);
  std::vector<std::vector<bool>> begin(k, std::vector<bool>(n));
  std::vector<std::optional<I>> dp(k);
  for (int i = 0; i < n; ++i) {
    for (int j = std::min(i, k - 1); j >= 0; --j) {
      std::optional<I> move = j ? dp[j - 1] : (i == 0 ? std::optional<I>(0) : std::nullopt);
      if (move && (!dp[j] || *move > *dp[j])) {
        dp[j] = move;
        begin[j][i] = true;
      }
      if (dp[j]) {
        *dp[j] += scores[j][i];
      }
    }
  }
  PhaseSegmentAssignment out{*dp[k - 1], std::vector<int>(k)};
  int j = k - 1;
  out.ends[j] = n;
  for (int i = n; i-- > 0 && j > 0;) {
    if (begin[j][i]) {
      --j;
      out.ends[j] = i;
    }
  }
  return out;
}
} // namespace eez::daily

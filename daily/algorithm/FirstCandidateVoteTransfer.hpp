// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstCandidateVoteTransfer.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstCandidateVoteTransfer.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<int> first_candidate_vote_transfer(const std::vector<int> &a, int undecided) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (undecided < 0) {
    throw std::invalid_argument("negative undecided");
  }
  if (a.empty()) {
    return {};
  }
  using I = std::int64_t;
  int n = (int)a.size(), winner = 0;
  I largest = -1;
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative votes");
    }
    I v = I(a[i]) + (i == 0 ? undecided : 0);
    if (v > largest) {
      largest = v;
      winner = i;
    }
  }
  I s = undecided;
  std::vector<int> out(n);
  for (int i = 0; i < n; ++i) {
    s += a[i];
    out[i] = i == winner ? 0 : i + (s < largest);
  }
  return out;
}
} // namespace eez::daily

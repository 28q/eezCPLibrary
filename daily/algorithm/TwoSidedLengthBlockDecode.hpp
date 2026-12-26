// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSidedLengthBlockDecode.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSidedLengthBlockDecode.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoSidedLengthBlock {
  int l, r, header;
};
inline std::optional<std::vector<TwoSidedLengthBlock>>
two_sided_length_block_decode(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = (int)a.size();
  std::vector<int> from(n + 1, -1), head(n + 1, -1);
  from[0] = 0;
  for (int i = 0; i < n; ++i) {
    if (a[i] <= 0) {
      continue;
    }
    if (from[i] >= 0 && a[i] < n - i) {
      int r = i + a[i] + 1;
      from[r] = i;
      head[r] = i;
    }
    if (a[i] <= i && from[i - a[i]] >= 0) {
      from[i + 1] = i - a[i];
      head[i + 1] = i;
    }
  }
  if (from[n] < 0) {
    return std::nullopt;
  }
  std::vector<TwoSidedLengthBlock> out;
  for (int r = n; r; r = from[r]) {
    out.push_back({from[r], r, head[r]});
  }
  std::reverse(out.begin(), out.end());
  return out;
}
} // namespace eez::daily

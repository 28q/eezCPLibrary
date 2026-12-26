// https://28q.github.io/eezCPLibrary/daily/algorithm/SignedDifferenceMonotonePath.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SignedDifferenceMonotonePath.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline int signed_difference_monotone_path(const Matrix &a, const Matrix &b) {
  auto s = detail::shape(a);
  auto [h, w] = s;
  if (s != detail::shape(b) || !h || !w) {
    throw std::invalid_argument("shape");
  }
  using L = std::int64_t;
  L maxd = 0;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      maxd = std::max<L>(maxd, std::abs(L(a[i][j]) - b[i][j]));
    }
  }
  if (maxd > 1000000 / (L(h) + w - 1)) {
    throw std::length_error("signed sum radius");
  }
  int B = static_cast<int>(maxd * (L(h) + w - 1)), words = (2 * B + 64) / 64;
  using U = std::uint64_t;
  std::vector<std::vector<U>> dp(w, std::vector<U>(words));
  std::vector<U> src(words);
  for (int r = 0; r < h; ++r) {
    for (int c = 0; c < w; ++c) {
      for (int k = 0; k < words; ++k) {
        src[k] = dp[c][k] | (c ? dp[c - 1][k] : 0);
      }
      if (!r && !c) {
        src[B / 64] = U(1) << (B % 64);
      }
      std::fill(dp[c].begin(), dp[c].end(), 0);
      int d = static_cast<int>(std::abs(L(a[r][c]) - b[r][c])), q = d / 64, k = d % 64;
      for (int j = 0; j < words; ++j) {
        U x = src[j];
        if (j + q < words) {
          dp[c][j + q] |= x << k;
        }
        if (k && j + q + 1 < words) {
          dp[c][j + q + 1] |= x >> (64 - k);
        }
        if (j >= q) {
          dp[c][j - q] |= x >> k;
        }
        if (k && j > q) {
          dp[c][j - q - 1] |= x << (64 - k);
        }
      }
    }
  }
  for (int v = 0; v <= B; ++v) {
    if (dp.back()[(B + v) / 64] >> ((B + v) % 64) & 1u) {
      return v;
    }
  }
  throw std::logic_error("reachable sum");
}
} // namespace eez::daily::board

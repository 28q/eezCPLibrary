// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MinimaxBlockXorCuts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MinimaxBlockXorCuts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>
#include <optional>
namespace eez::daily {
struct MinimaxXorCuts {
  std::uint32_t peak = 0;
  std::vector<int> ends;
};
inline std::optional<MinimaxXorCuts> minimax_block_xor_cuts(const std::vector<std::uint32_t> &a,
                                                            int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  int n = int(a.size());
  if (k < 0) {
    throw std::invalid_argument("negative K");
  }
  if (k > n || (n && !k)) {
    return std::nullopt;
  }
  constexpr std::uint64_t inf = std::uint64_t(1) << 32;
  std::vector<std::uint32_t> p(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] ^ a[i];
  }
  std::vector<std::vector<int>> from(k + 1, std::vector<int>(n + 1, -1));
  std::vector<std::uint64_t> dp(n + 1, inf);
  dp[0] = 0;
  for (int b = 1; b <= k; ++b) {
    std::vector<std::uint64_t> nx(n + 1, inf);
    for (int r = b; r <= n; ++r) {
      for (int l = b - 1; l < r; ++l) {
        auto score = std::max<std::uint64_t>(dp[l], p[r] ^ p[l]);
        if (score < nx[r]) {
          nx[r] = score;
          from[b][r] = l;
        }
      }
    }
    dp.swap(nx);
  }
  MinimaxXorCuts res{std::uint32_t(dp[n]), {}};
  for (int b = k, r = n; b; --b) {
    res.ends.push_back(r);
    r = from[b][r];
  }
  std::reverse(res.ends.begin(), res.ends.end());
  return res;
}
} // namespace eez::daily

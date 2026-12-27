// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedStripeRepainting.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedStripeRepainting.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::optional<std::pair<int, std::vector<int>>>
ordered_stripe_repainting(const Bits &a, const std::string &palette) {
  auto [h, w] = detail::shape(a);
  if (palette.size() > std::size_t(h)) {
    return std::nullopt;
  }
  int k = palette.size();
  if (!k) {
    if (h) {
      return std::nullopt;
    }
    return std::pair{0, std::vector<int>{}};
  }
  if (std::int64_t(h) * k > 30000000) {
    throw std::length_error("stripe traceback");
  }
  constexpr int inf = std::numeric_limits<int>::max();
  std::vector<int> dp(k, inf);
  std::vector<unsigned char> starts(h * k);
  for (int r = 0; r < h; ++r) {
    std::array<int, 256> count{};
    for (unsigned char x : a[r]) {
      ++count[x];
    }
    for (int j = k - 1; j >= 0; --j) {
      int old = dp[j], fresh = j ? dp[j - 1] : (r == 0 ? 0 : inf);
      if (fresh < old) {
        old = fresh;
        starts[r * k + j] = 1;
      }
      dp[j] = old == inf ? inf : old + w - count[static_cast<unsigned char>(palette[j])];
    }
  }
  std::vector<int> begin(k);
  int j = k - 1;
  for (int r = h - 1; r >= 0 && j >= 0; --r) {
    if (starts[r * k + j]) {
      begin[j--] = r;
    }
  }
  return std::pair{dp.back(), begin};
}
} // namespace eez::daily::board

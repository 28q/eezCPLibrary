#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedBookShelfHeight.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedBookShelfHeight.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BookShelfPlan {
  std::int64_t height;
  std::vector<int> ends;
};
inline std::optional<BookShelfPlan>
ordered_book_shelf_height(const std::vector<std::pair<int, int>> &a, int width) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (width <= 0) {
    throw std::invalid_argument("nonpositive shelf width");
  }
  bool can = true;
  for (auto [w, h] : a) {
    if (w <= 0 || h < 0) {
      throw std::invalid_argument("invalid book");
    }
    can &= w <= width;
  }
  if (!can) {
    return std::nullopt;
  }
  int n = static_cast<int>(a.size());
  std::vector<int> par(n + 1);
  std::vector<std::int64_t> dp(n + 1);
  for (int r = 1; r <= n; ++r) {
    dp[r] = std::numeric_limits<std::int64_t>::max();
    int h = 0;
    std::int64_t w = 0;
    for (int l = r - 1; l >= 0; --l) {
      w += a[l].first;
      if (w > width) {
        break;
      }
      h = std::max(h, a[l].second);
      auto v = dp[l] + h;
      if (v < dp[r]) {
        dp[r] = v;
        par[r] = l;
      }
    }
  }
  std::vector<int> out;
  for (int r = n; r; r = par[r]) {
    out.push_back(r);
  }
  std::reverse(out.begin(), out.end());
  return BookShelfPlan{dp[n], out};
}
} // namespace eez::daily

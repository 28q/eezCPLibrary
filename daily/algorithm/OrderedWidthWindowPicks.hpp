// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedWidthWindowPicks.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedWidthWindowPicks.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct OrderedWidthPickPlan {
  std::int64_t sum;
  std::vector<int> starts;
};
inline std::optional<OrderedWidthPickPlan>
ordered_width_window_picks(const std::vector<int> &a, const std::vector<int> &width) {
  using I = std::int64_t;
  if (std::max(a.size(), width.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many positions");
  }
  int n = int(a.size()), k = int(width.size());
  I need = 0;
  for (int w : width) {
    if (w <= 0) {
      throw std::invalid_argument("nonpositive width");
    }
    need += w;
  }
  if (need > n) {
    return std::nullopt;
  }
  if (!k) {
    return OrderedWidthPickPlan{0, {}};
  }
  const I neg = std::numeric_limits<I>::min();
  std::vector<I> p(n + 1), v(n + 1);
  for (int i = 0; i < n; ++i) {
    p[i + 1] = p[i] + a[i];
  }
  std::vector<std::vector<bool>> take(k, std::vector<bool>(n));
  for (int j = k - 1; j >= 0; --j) {
    int w = width[j];
    std::vector<I> f(n + 1, neg);
    for (int i = n - 1; i >= 0; --i) {
      f[i] = f[i + 1];
      if (w <= n - i && v[i + w] != neg) {
        I z = p[i + w] - p[i] + v[i + w];
        if (z >= f[i]) {
          f[i] = z;
          take[j][i] = true;
        }
      }
    }
    v.swap(f);
  }
  OrderedWidthPickPlan q{v[0], {}};
  int i = 0;
  for (int j = 0; j < k; ++j) {
    while (!take[j][i]) {
      ++i;
    }
    q.starts.push_back(i);
    i += width[j];
  }
  return q;
}
} // namespace eez::daily

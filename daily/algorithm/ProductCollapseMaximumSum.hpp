#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductCollapseMaximumSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProductCollapseMaximumSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ProductCollapsePlan {
  int left, right;
  std::optional<std::int64_t> sum;
};
inline std::optional<ProductCollapsePlan> product_collapse_maximum_sum(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  if (!n) {
    return std::nullopt;
  }
  std::vector<L> ps(n + 1);
  std::vector<int> ix;
  for (int i = 0; i < n; ++i) {
    if (a[i] <= 0) {
      throw std::invalid_argument("nonpositive value");
    }
    ps[i + 1] = ps[i] + a[i];
    if (a[i] > 1) {
      ix.push_back(i);
    }
  }
  if (ix.empty()) {
    return ProductCollapsePlan{0, 1, ps[n]};
  }
  L p = 1, cut = 2 * ps[n];
  bool big = false;
  for (int i : ix) {
    if (p > cut / a[i]) {
      big = true;
      break;
    }
    p *= a[i];
  }
  if (big) {
    int l = ix.front(), r = ix.back() + 1;
    L outside = ps[n] - (ps[r] - ps[l]);
    L lim = std::numeric_limits<L>::max() - outside;
    p = 1;
    for (int i : ix) {
      if (p > lim / a[i]) {
        return ProductCollapsePlan{l, r, std::nullopt};
      }
      p *= a[i];
    }
    return ProductCollapsePlan{l, r, outside + p};
  }
  ProductCollapsePlan z{0, 1, ps[n]};
  for (int x = 0; x < (int)ix.size(); ++x) {
    L pr = 1;
    for (int y = x; y < (int)ix.size(); ++y) {
      int i = ix[x], j = ix[y];
      pr *= a[j];
      L s = ps[n] - (ps[j + 1] - ps[i]) + pr;
      if (s > *z.sum) {
        z = {i, j + 1, s};
      }
    }
  }
  return z;
}
} // namespace eez::daily

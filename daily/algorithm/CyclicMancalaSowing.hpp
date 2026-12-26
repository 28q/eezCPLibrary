#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CyclicMancalaSowing.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CyclicMancalaSowing.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::int64_t> cyclic_mancala_sowing(const std::vector<int> &a,
                                                       const std::vector<int> &moves) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  using L = std::int64_t;
  int n = (int)a.size();
  std::vector<L> bit(n + 1);
  auto upd = [&](int i, L d) {
    for (++i; i <= n; i += i & -i) {
      bit[i] += d;
    }
  };
  auto get = [&](int i) {
    L s = 0;
    for (++i; i; i -= i & -i) {
      s += bit[i];
    }
    return s;
  };
  auto add = [&](int l, int r, L x) {
    if (l < r) {
      upd(l, x);
      upd(r, -x);
    }
  };
  for (int i = 0; i < n; ++i) {
    if (a[i] < 0) {
      throw std::invalid_argument("negative stones");
    }
    add(i, i + 1, a[i]);
  }
  for (int x : moves) {
    if (x < 0 || x >= n) {
      throw std::out_of_range("invalid pit");
    }
    L s = get(x);
    add(x, x + 1, -s);
    add(0, n, s / n);
    int rest = (int)(s % n), right = std::min(n, x + 1 + rest);
    add(x + 1, right, 1);
    add(0, rest - (right - x - 1), 1);
  }
  std::vector<L> ans(n);
  for (int i = 0; i < n; ++i) {
    ans[i] = get(i);
  }
  return ans;
}
} // namespace eez::daily

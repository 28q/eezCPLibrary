// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularMaximinCutParticipation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularMaximinCutParticipation.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CircularMaximinCuts {
  std::int64_t minimum;
  std::vector<bool> can_start;
};
inline CircularMaximinCuts circular_maximin_cut_participation(const std::vector<int> &a, int k) {
  using I = std::int64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 4)) {
    throw std::length_error("ring too long");
  }
  int n = int(a.size());
  if (k < 2 || k > n) {
    throw std::invalid_argument("require 2..n parts");
  }
  I total = 0;
  for (int x : a) {
    if (x < 0) {
      throw std::invalid_argument("negative mass");
    }
    total += x;
  }
  int size = 2 * n, inf = size + 1;
  auto starts = [&](I minimum) {
    std::vector<int> next(inf + 1, inf), jump(inf + 1), at(n);
    std::iota(at.begin(), at.end(), 0);
    I sum = 0;
    for (int l = 0, r = 0; l < size; ++l) {
      while (r < size && (l == r || sum < minimum)) {
        sum += a[(r++) % n];
      }
      if (sum >= minimum && r > l) {
        next[l] = r;
      }
      sum -= a[l % n];
    }
    for (int p = k; p; p >>= 1) {
      if (p & 1) {
        for (int &x : at) {
          x = next[x];
        }
      }
      if (p > 1) {
        for (int i = 0; i <= inf; ++i) {
          jump[i] = next[next[i]];
        }
        next.swap(jump);
      }
    }
    std::vector<bool> ok(n);
    for (int i = 0; i < n; ++i) {
      ok[i] = at[i] <= i + n;
    }
    return ok;
  };
  I lo = 0, hi = total / k;
  while (lo < hi) {
    I m = lo + (hi - lo + 1) / 2;
    auto v = starts(m);
    if (std::find(v.begin(), v.end(), true) != v.end()) {
      lo = m;
    } else {
      hi = m - 1;
    }
  }
  return {lo, starts(lo)};
}
} // namespace eez::daily

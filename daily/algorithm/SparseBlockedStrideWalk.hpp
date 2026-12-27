// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SparseBlockedStrideWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SparseBlockedStrideWalk.hpp.html
#pragma once
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline bool sparse_blocked_stride_walk(std::int64_t n, int a, int b,
                                       std::vector<std::pair<std::int64_t, std::int64_t>> blocked) {
  using I = std::int64_t;
  using U = std::uint64_t;
  if (n < 1 || a < 1 || b < a || b > 32) {
    throw std::invalid_argument("invalid board or jump range");
  }
  if (blocked.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many gaps");
  }
  for (auto [l, r] : blocked) {
    if (l < 0 || r < l || r > n) {
      throw std::invalid_argument("bad interval");
    }
  }
  std::sort(blocked.begin(), blocked.end());
  U cap = (U(1) << b) - 1;
  std::vector<std::vector<U>> powers;
  std::vector<U> row(b);
  for (int i = 0; i < b; ++i) {
    row[i] = ((U(1) << (i + 1)) & cap) | (i >= a - 1 ? 1 : 0);
  }
  auto apply = [](const std::vector<U> &t, U x) {
    U v = 0;
    while (x) {
      int i = std::countr_zero(x);
      v |= t[i];
      x &= x - 1;
    }
    return v;
  };
  for (U t = U(n); t; t >>= 1) {
    powers.push_back(row);
    std::vector<U> next(b);
    for (int i = 0; i < b; ++i) {
      next[i] = apply(row, row[i]);
    }
    row.swap(next);
  }
  U state = 1;
  auto good = [&](I steps) {
    for (int p = 0; steps; steps /= 2, ++p) {
      if (steps % 2) {
        state = apply(powers[p], state);
      }
    }
  };
  I current = 1;
  for (auto [l, r] : blocked) {
    if (l == r) {
      continue;
    }
    if (l == 0) {
      return false;
    }
    if (r <= current) {
      continue;
    }
    if (l > current) {
      good(l - current);
      current = l;
    }
    I count = r - current;
    state = count >= b ? 0 : (state << count) & cap;
    current = r;
    if (!state) {
      return false;
    }
  }
  good(n - current);
  return (state & 1) != 0;
}
} // namespace eez::daily

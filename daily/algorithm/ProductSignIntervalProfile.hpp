// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ProductSignIntervalProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ProductSignIntervalProfile.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ProductSignProfile {
  std::array<std::uint64_t, 3> count{};
  std::array<std::optional<std::pair<int, int>>, 3> longest{};
};
inline ProductSignProfile product_sign_interval_profile(const std::vector<int> &a) {
  using U = std::uint64_t;
  if (a.size() > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  ProductSignProfile out;
  std::array<U, 2> cnt{1, 0};
  std::array<int, 2> first{0, -1};
  int parity = 0, last_zero = -1;
  auto offer = [&](int t, int l, int r) {
    auto &b = out.longest[t];
    if (!b || r - l > b->second - b->first || (r - l == b->second - b->first && l < b->first)) {
      b = std::pair{l, r};
    }
  };
  for (int r = 0; r < int(a.size()); ++r) {
    if (a[r] == 0) {
      last_zero = r;
      cnt = {1, 0};
      first = {r + 1, -1};
      parity = 0;
    } else {
      parity ^= a[r] < 0;
      for (int t = 0; t < 2; ++t) {
        int j = t == parity ? 2 : 0;
        out.count[j] += cnt[t];
        if (first[t] >= 0) {
          offer(j, first[t], r + 1);
        }
      }
      if (!cnt[parity]) {
        first[parity] = r + 1;
      }
      ++cnt[parity];
    }
    if (last_zero >= 0) {
      out.count[1] += U(last_zero + 1);
      offer(1, 0, r + 1);
    }
  }
  return out;
}
} // namespace eez::daily

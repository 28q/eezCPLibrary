#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CommonPerformerChangeOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CommonPerformerChangeOrder.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<int, std::vector<unsigned>>
common_performer_change_order(std::span<const std::uint64_t> masks) {
  if (masks.size() > 18) {
    throw std::length_error("at most 18 routines");
  }
  unsigned n = static_cast<unsigned>(masks.size());
  if (!n) {
    return {};
  }
  unsigned lim = 1u << n;
  std::vector<int> d(std::size_t(lim) * n, 1000000);
  std::vector<unsigned char> par(d.size());
  for (unsigned j = 0; j < n; ++j) {
    d[(1u << j) * n + j] = 0;
  }
  for (unsigned m = 1; m < lim; ++m) {
    for (unsigned j = 0; j < n; ++j) {
      if (m >> j & 1) {
        for (unsigned k = 0; k < n; ++k) {
          if (!(m >> k & 1)) {
            auto t = (m | (1u << k)) * n + k;
            auto c = d[m * n + j] + std::popcount(masks[j] & masks[k]);
            if (c < d[t]) {
              d[t] = c;
              par[t] = static_cast<unsigned char>(j);
            }
          }
        }
      }
    }
  }
  unsigned m = lim - 1, j = 0;
  for (unsigned i = 1; i < n; ++i) {
    if (d[m * n + i] < d[m * n + j]) {
      j = i;
    }
  }
  auto z = d[m * n + j];
  std::vector<unsigned> order;
  while (m) {
    order.push_back(j);
    auto prev = par[m * n + j];
    m ^= 1u << j;
    j = prev;
  }
  std::reverse(order.begin(), order.end());
  return {z, std::move(order)};
}
} // namespace eez::daily

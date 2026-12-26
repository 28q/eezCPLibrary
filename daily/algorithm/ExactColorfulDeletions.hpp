#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExactColorfulDeletions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExactColorfulDeletions.hpp.html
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
inline std::optional<std::int64_t>
exact_colorful_deletions(const std::vector<std::pair<int, int>> &a, int k) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (k < 0) {
    throw std::invalid_argument("negative deletion count");
  }
  if (static_cast<std::size_t>(k) > a.size()) {
    return std::nullopt;
  }
  constexpr auto neg = std::numeric_limits<std::int64_t>::min();
  using E = std::pair<std::int64_t, std::int64_t>;
  using B = std::array<E, 2>;
  const B none{E{neg, neg}, E{neg, neg}};
  auto offer = [](B &b, E e) {
    if (b[0].second == e.second) {
      b[0] = std::max(b[0], e);
      return;
    }
    if (b[1].second == e.second) {
      b[1] = std::max(b[1], e);
    } else if (e > b[1]) {
      b[1] = e;
    }
    if (b[1] > b[0]) {
      std::swap(b[0], b[1]);
    }
  };
  std::vector<B> d(k + 1, none);
  d[0][0] = {0, neg};
  for (auto [color, val] : a) {
    std::vector<B> nx(k + 1, none);
    for (int j = 0; j <= k; ++j) {
      if (j) {
        nx[j] = d[j - 1];
      }
      for (auto e : d[j]) {
        if (e.first != neg && e.second != color) {
          offer(nx[j], {e.first + val, color});
          break;
        }
      }
    }
    d.swap(nx);
  }
  if (d[k][0].first == neg) {
    return std::nullopt;
  }
  return d[k][0].first;
}
} // namespace eez::daily

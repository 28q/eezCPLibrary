// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RankedMixtureConcentration.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RankedMixtureConcentration.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<long double>
ranked_mixture_concentration(const std::vector<std::pair<int, int>> &a,
                             const std::vector<std::pair<int, int>> &b, std::uint64_t k) {
  using U = std::uint64_t;
  if (std::max(a.size(), b.size()) > std::size_t(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many bottles");
  }
  for (const auto *v : {&a, &b}) {
    for (auto [x, y] : *v) {
      if (x < 0 || y < 0 || (!x && !y)) {
        throw std::invalid_argument("invalid mixture mass");
      }
    }
  }
  if (!k || k > U(a.size()) * b.size()) {
    return std::nullopt;
  }
  auto net = [](const auto &p, long double c) { return (1 - c) * p.first - c * p.second; };
  long double l = 0, r = 1;
  std::vector<long double> sorted(b.size());
  for (int rep = 0; rep < 80; ++rep) {
    long double c = (l + r) / 2;
    if (c == l || c == r) {
      break;
    }
    for (std::size_t i = 0; i < b.size(); ++i) {
      sorted[i] = net(b[i], c);
    }
    std::sort(sorted.begin(), sorted.end());
    U count = 0;
    for (const auto &x : a) {
      count += U(sorted.end() - std::lower_bound(sorted.begin(), sorted.end(), -net(x, c)));
    }
    if (count >= k) {
      l = c;
    } else {
      r = c;
    }
  }
  return (l + r) / 2;
}
} // namespace eez::daily

#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicSubsequencePadding.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicSubsequencePadding.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PeriodicPadding {
  std::vector<int> period;
  std::vector<std::int64_t> retained;
  std::int64_t length;
};
// Compact output: prefix of infinite period; retained[i] is the location of the old item i.
inline std::optional<PeriodicPadding> periodic_subsequence_padding(const std::vector<int> &a,
                                                                   int k) {
  if (k < 1) {
    throw std::invalid_argument("positive window required");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  if (a.empty()) {
    return PeriodicPadding{{}, {}, 0};
  }
  if (a.size() < static_cast<std::size_t>(k)) {
    return PeriodicPadding{a,
                           [&] {
                             std::vector<std::int64_t> v(a.size());
                             for (std::size_t i = 0; i < v.size(); ++i) {
                               v[i] = static_cast<std::int64_t>(i);
                             }
                             return v;
                           }(),
                           static_cast<std::int64_t>(a.size())};
  }
  std::map<int, int> pos;
  std::vector<int> period;
  for (int x : a) {
    if (!pos.count(x)) {
      if (static_cast<int>(period.size()) == k) {
        return std::nullopt;
      }
      pos[x] = static_cast<int>(period.size());
      period.push_back(x);
    }
  }
  period.resize(k, a.front()); // fixed canonical embedding; not necessarily shortest
  std::vector<std::int64_t> where;
  std::int64_t next = 0;
  for (int x : a) {
    auto at = next / k * k + pos[x];
    if (at < next) {
      at += k;
    }
    where.push_back(at);
    next = at + 1;
  }
  return PeriodicPadding{std::move(period), std::move(where), next};
}
} // namespace eez::daily

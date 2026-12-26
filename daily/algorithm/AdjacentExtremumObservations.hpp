#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AdjacentExtremumObservations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AdjacentExtremumObservations.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct AdjacentExtremumObservation {
  int value;
  bool maximum;
};
// A true maximum flag means max(x[i],x[i+1]); false means min.
inline std::optional<std::vector<int>>
adjacent_extremum_preimage(const std::vector<AdjacentExtremumObservation> &obs, std::vector<int> lo,
                           std::vector<int> hi) {
  if (lo.size() != hi.size() || obs.size() != (lo.empty() ? 0 : lo.size() - 1)) {
    throw std::invalid_argument("extremum size mismatch");
  }
  if (lo.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many observations");
  }
  const int n = static_cast<int>(lo.size());
  for (int i = 0; i + 1 < n; ++i) {
    for (int j = i; j <= i + 1; ++j) {
      if (obs[i].maximum) {
        hi[j] = std::min(hi[j], obs[i].value);
      } else {
        lo[j] = std::max(lo[j], obs[i].value);
      }
    }
  }
  for (int i = 0; i < n; ++i) {
    if (lo[i] > hi[i]) {
      return std::nullopt;
    }
  }
  if (n <= 1) {
    return lo;
  }
  // d=0 attains this observation at i; d=1 at i+1.
  std::vector<std::array<int, 2>> parent(obs.size(), {-1, -1});
  for (int i = 0; i + 1 < n; ++i) {
    for (int d = 0; d < 2; ++d) {
      const int v = obs[i].value;
      if (lo[i + d] > v || hi[i + d] < v) {
        continue;
      }
      if (i == 0) {
        parent[i][d] = 2;
        continue;
      }
      for (int prev = 0; prev < 2; ++prev) {
        if (parent[i - 1][prev] != -1 && !(prev == 1 && d == 0 && obs[i - 1].value != v)) {
          parent[i][d] = prev;
          break;
        }
      }
    }
  }
  int d = parent.back()[0] != -1 ? 0 : 1;
  if (parent.back()[d] == -1) {
    return std::nullopt;
  }
  for (int i = n - 2; i >= 0; --i) {
    lo[i + d] = obs[i].value;
    d = parent[i][d];
  }
  return lo;
}
} // namespace eez::daily

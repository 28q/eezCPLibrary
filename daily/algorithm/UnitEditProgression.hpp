#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitEditProgression.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitEditProgression.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UnitEditProgression {
  std::int64_t cost;
  std::vector<std::int64_t> values;
};
inline std::optional<UnitEditProgression> unit_edit_progression(const std::vector<int> &a,
                                                                const std::vector<int> &down,
                                                                const std::vector<int> &up) {
  if (a.size() != down.size() || a.size() != up.size()) {
    throw std::invalid_argument("price length mismatch");
  }
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("too many values");
  }
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (down[i] < 0 || up[i] < 0) {
      throw std::invalid_argument("negative edit price");
    }
  }
  if (a.size() < 3) {
    return UnitEditProgression{0, std::vector<std::int64_t>(a.begin(), a.end())};
  }
  std::optional<UnitEditProgression> best;
  for (int s = -1; s <= 1; ++s) {
    for (int t = -1; t <= 1; ++t) {
      std::int64_t v = std::int64_t(a[0]) + s, step = std::int64_t(a[1]) + t - v, cost = 0;
      std::vector<std::int64_t> out;
      out.reserve(a.size());
      for (std::size_t i = 0; i < a.size(); ++i, v += step) {
        const auto d = v - a[i];
        if (d < -1 || d > 1) {
          break;
        }
        out.push_back(v);
        cost += d < 0 ? down[i] : (d > 0 ? up[i] : 0);
      }
      if (out.size() == a.size() && (!best || cost < best->cost)) {
        best = UnitEditProgression{cost, std::move(out)};
      }
    }
  }
  return best;
}
} // namespace eez::daily

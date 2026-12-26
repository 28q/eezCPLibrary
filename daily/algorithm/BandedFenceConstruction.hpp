#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BandedFenceConstruction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BandedFenceConstruction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<int>> banded_fence_construction(const std::vector<int> &a,
                                                                 const std::vector<int> &hi,
                                                                 const std::vector<int> &step) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (a.size() != hi.size() || step.size() != (a.empty() ? 0 : a.size() - 1)) {
    throw std::invalid_argument("band count");
  }
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i] > hi[i]) {
      throw std::invalid_argument("reversed range");
    }
  }
  for (int v : step) {
    if (v < 0) {
      throw std::invalid_argument("negative slope");
    }
  }
  if (a.empty()) {
    return std::vector<int>{};
  }
  std::vector<int> l = a, r = hi;
  for (std::size_t i = 1; i < a.size(); ++i) {
    l[i] = static_cast<int>(std::max<std::int64_t>(l[i], std::int64_t(l[i - 1]) - step[i - 1]));
    r[i] = static_cast<int>(std::min<std::int64_t>(r[i], std::int64_t(r[i - 1]) + step[i - 1]));
    if (l[i] > r[i]) {
      return std::nullopt;
    }
  }
  std::vector<int> out(a.size());
  out.back() = l.back();
  for (std::size_t i = a.size() - 1; i > 0; --i) {
    out[i - 1] = std::clamp(out[i], l[i - 1], r[i - 1]);
  }
  return out;
}
} // namespace eez::daily

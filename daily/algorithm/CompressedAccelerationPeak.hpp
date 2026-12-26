#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompressedAccelerationPeak.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompressedAccelerationPeak.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AccelerationPeak {
  std::int64_t position;
  int step;
};
inline std::optional<AccelerationPeak>
compressed_acceleration_peak(const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  std::int64_t v = 0, p = 0;
  int time = 0;
  std::optional<AccelerationPeak> best;
  for (auto [acc, len] : a) {
    if (acc < -4 || acc > 4 || len < 0 || len > 1000000000 - time) {
      throw std::invalid_argument("run beyond safe acceleration bounds");
    }
    if (!len) {
      continue;
    }
    auto value = [&](std::int64_t t) { return p + v * t + acc * (t * (t + 1) / 2); };
    auto consider = [&](std::int64_t t) {
      if (t < 1 || t > len) {
        return;
      }
      auto z = value(t);
      int step = time + static_cast<int>(t);
      if (!best || z > best->position || (z == best->position && step < best->step)) {
        best = AccelerationPeak{z, step};
      }
    };
    consider(1);
    consider(len);
    if (acc < 0 && v >= 0) {
      auto t = v / (-acc);
      consider(t);
      consider(t - 1);
      consider(t + 1);
    }
    p = value(len);
    v += std::int64_t(acc) * len;
    time += len;
  }
  return best;
}
} // namespace eez::daily

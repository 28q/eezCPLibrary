// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleFloorHalveMeeting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleFloorHalveMeeting.hpp.html
#pragma once
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct DoubleHalveMeetingPlan {
  int target = 1;
  std::int64_t operations = 0;
  std::vector<std::pair<int, int>> halve_double;
};
inline DoubleHalveMeetingPlan double_floor_halve_meeting(const std::vector<int> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  DoubleHalveMeetingPlan out;
  if (a.empty()) {
    return out;
  }
  for (int v : a) {
    if (v <= 0) {
      throw std::invalid_argument("positive entries required");
    }
  }
  auto bits = [](unsigned x) { return static_cast<int>(std::bit_width(x)); };
  unsigned common = static_cast<unsigned>(a[0]);
  for (unsigned v : a) {
    int x = bits(common), y = bits(v);
    if (x > y) {
      common >>= (x - y);
    }
    if (y > x) {
      v >>= (y - x);
    }
    while (common != v) {
      common >>= 1;
      v >>= 1;
    }
  }
  out.operations = std::numeric_limits<std::int64_t>::max();
  int core_best = 1, t_best = 0;
  auto trailing = [&](unsigned v, unsigned core) {
    int k = bits(v) - bits(core);
    unsigned rem = v & ((1U << k) - 1);
    return std::pair<int, int>{k, k - bits(rem)};
  };
  for (unsigned core = common; core; core >>= 1) {
    if (core & 1U) {
      std::array<int, std::numeric_limits<unsigned>::digits + 1> hist{};
      std::int64_t fixed = 0;
      for (unsigned v : a) {
        auto [k, z] = trailing(v, core);
        fixed += k - z;
        ++hist[z];
      }
      int median = 0, count = 0;
      for (;; ++median) {
        count += hist[median];
        if (count >= (int)(a.size() + 1) / 2) {
          break;
        }
      }
      std::int64_t steps = fixed;
      for (int z = 0; z < (int)hist.size(); ++z) {
        steps += static_cast<std::int64_t>(hist[z]) * (z < median ? median - z : z - median);
      }
      int goal = static_cast<int>(core << median);
      if (steps < out.operations || (steps == out.operations && goal < out.target)) {
        out.operations = steps;
        out.target = goal;
        core_best = static_cast<int>(core);
        t_best = median;
      }
    }
  }
  for (unsigned v : a) {
    auto [k, z] = trailing(v, static_cast<unsigned>(core_best));
    int keep = std::min(z, t_best);
    out.halve_double.emplace_back(k - keep, t_best - keep);
  }
  return out;
}
} // namespace eez::daily

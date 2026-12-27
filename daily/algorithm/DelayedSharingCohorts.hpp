// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DelayedSharingCohorts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DelayedSharingCohorts.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct SharingCohortDay {
  int newly_informed, active, informed;
};
inline std::vector<SharingCohortDay> delayed_sharing_cohorts(int n, int delay, int forget) {
  constexpr int mod = 1000000007;
  if (n < 0 || delay < 1 || forget <= delay) {
    throw std::invalid_argument("require positive delay below expiry");
  }
  if (n > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("time horizon too long");
  }
  std::vector<SharingCohortDay> out;
  out.reserve(n);
  auto add = [](int x, int y) {
    int z = x + y;
    if (z >= mod) {
      z -= mod;
    }
    if (z < 0) {
      z += mod;
    }
    return z;
  };
  int active = 0, aware = 0;
  for (int t = 0; t < n; ++t) {
    if (t >= delay) {
      active = add(active, out[t - delay].newly_informed);
    }
    if (t >= forget) {
      active = add(active, -out[t - forget].newly_informed);
      aware = add(aware, -out[t - forget].newly_informed);
    }
    int born = t ? active : 1;
    aware = add(aware, born);
    out.push_back({born, active, aware});
  }
  return out;
}
} // namespace eez::daily

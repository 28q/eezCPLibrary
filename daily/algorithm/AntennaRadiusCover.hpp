#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AntennaRadiusCover.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AntennaRadiusCover.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AntennaCoverPlan {
  int cost;
  std::vector<int> radius;
};
inline std::optional<AntennaCoverPlan>
antenna_radius_cover(int m, const std::vector<std::pair<int, int>> &a) {
  if (a.size() > static_cast<std::size_t>(std::numeric_limits<int>::max() / 2)) {
    throw std::length_error("sequence too long");
  }
  if (m < 0) {
    throw std::invalid_argument("negative horizon");
  }
  if (m > std::numeric_limits<int>::max() / 2) {
    throw std::length_error("horizon too long");
  }
  std::vector<int> rad;
  for (auto [x, s] : a) {
    if (x < 0 || x >= m || s < 0) {
      throw std::invalid_argument("invalid antenna");
    }
    rad.push_back(s);
  }
  if (!m) {
    return AntennaCoverPlan{0, {}};
  }
  if (a.empty()) {
    return std::nullopt;
  }
  constexpr int inf = std::numeric_limits<int>::max();
  std::vector<int> d(m + 1, inf), prev(m + 1), which(m + 1), size(m + 1);
  d[0] = 0;
  for (int i = 0; i < m; ++i) {
    if (d[i] == inf) {
      continue;
    }
    auto put = [&](int end, int cost, int id, int z) {
      if (cost < d[end]) {
        d[end] = cost;
        prev[end] = i;
        which[end] = id;
        size[end] = z;
      }
    };
    if (i) {
      put(i + 1, d[i] + 1, -1, 0);
    }
    for (int j = 0; j < (int)a.size(); ++j) {
      auto [x, r] = a[j];
      int z = std::max(r, x > i ? x - i : i - x),
          end = (int)std::min<std::int64_t>(m, std::int64_t(x) + z + 1);
      put(end, d[i] + (z - r), j, z);
    }
  }
  std::vector<int> path;
  for (int x = m; x; x = prev[x]) {
    path.push_back(x);
  }
  int last = -1;
  for (auto it = path.rbegin(); it != path.rend(); ++it) {
    int end = *it;
    if (which[end] >= 0) {
      last = which[end];
      rad[last] = std::max(rad[last], size[end]);
    } else {
      rad[last] = std::max(rad[last], end - 1 - a[last].first);
    }
  }
  return AntennaCoverPlan{d[m], rad};
}
} // namespace eez::daily

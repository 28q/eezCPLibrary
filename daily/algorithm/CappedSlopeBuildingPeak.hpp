// eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CappedSlopeBuildingPeak.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CappedSlopeBuildingPeak.hpp.html
#pragma once
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct CappedBuildingPeak {
  int position, height;
};
inline CappedBuildingPeak capped_slope_building_peak(int n, std::vector<std::pair<int, int>> caps) {
  if (n <= 0) {
    throw std::invalid_argument("no positions");
  }
  using I = std::int64_t;
  caps.emplace_back(0, 0);
  std::sort(caps.begin(), caps.end());
  std::vector<std::pair<int, int>> v;
  for (auto [p, h] : caps) {
    if (p < 0 || p >= n || h < 0) {
      throw std::invalid_argument("invalid upper bound");
    }
    if (!v.empty() && v.back().first == p) {
      continue;
    }
    v.emplace_back(p, h);
  }
  for (std::size_t i = 1; i < v.size(); ++i) {
    v[i].second = int(std::min<I>(v[i].second, I(v[i - 1].second) + v[i].first - v[i - 1].first));
  }
  for (std::size_t i = v.size() - 1; i > 0; --i) {
    v[i - 1].second =
        int(std::min<I>(v[i - 1].second, I(v[i].second) + v[i].first - v[i - 1].first));
  }
  CappedBuildingPeak out{0, 0};
  for (std::size_t i = 1; i < v.size(); ++i) {
    auto [l, x] = v[i - 1];
    auto [r, y] = v[i];
    int high = int((I(x) + y + r - l) / 2);
    if (high > out.height) {
      out = {l + (high - x), high};
    }
  }
  auto [p, h] = v.back();
  int last = h + (n - 1 - p);
  if (last > out.height) {
    out = {n - 1, last};
  }
  return out;
}
} // namespace eez::daily

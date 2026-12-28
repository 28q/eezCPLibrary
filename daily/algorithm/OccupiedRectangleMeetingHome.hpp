// https://28q.github.io/eezCPLibrary/daily/algorithm/OccupiedRectangleMeetingHome.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OccupiedRectangleMeetingHome.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct MeetingHomeBlock {
  int x1, y1, x2, y2;
};
struct MeetingHomeChoice {
  int x, y;
  std::int64_t distance;
};
inline MeetingHomeChoice occupied_rectangle_meeting_home(const std::vector<MeetingHomeBlock> &a) {
  std::vector<std::pair<int, int>> p;
  std::vector<int> x, y;
  for (auto b : a) {
    for (int c : {b.x1, b.y1, b.x2, b.y2}) {
      if (std::abs(std::int64_t(c)) > 1000000000) {
        throw std::invalid_argument("coordinate");
      }
    }
    if (b.x1 > b.x2 || b.y1 > b.y2) {
      throw std::invalid_argument("rectangle");
    }
    auto z = (std::int64_t(b.x2) - b.x1 + 1) * (std::int64_t(b.y2) - b.y1 + 1);
    if (z > 1000000 - std::int64_t(p.size())) {
      throw std::length_error("one million homes");
    }
    for (int i = b.x1; i <= b.x2; ++i) {
      for (int j = b.y1; j <= b.y2; ++j) {
        p.emplace_back(i, j);
        x.push_back(i);
        y.push_back(j);
      }
    }
  }
  if (p.empty()) {
    throw std::invalid_argument("homes");
  }
  std::sort(p.begin(), p.end());
  if (std::adjacent_find(p.begin(), p.end()) != p.end()) {
    throw std::invalid_argument("overlap");
  }
  auto prefix = [](auto &v) {
    std::sort(v.begin(), v.end());
    std::vector<std::int64_t> s(v.size() + 1);
    for (std::size_t i = 0; i < v.size(); ++i) {
      s[i + 1] = s[i] + v[i];
    }
    return s;
  };
  auto px = prefix(x), py = prefix(y);
  auto cost = [](auto const &v, auto const &s, int z) {
    std::int64_t k = std::lower_bound(v.begin(), v.end(), z) - v.begin();
    return k * z - s[k] + s.back() - s[k] - (std::int64_t(v.size()) - k) * z;
  };
  MeetingHomeChoice out{0, 0, std::numeric_limits<std::int64_t>::max()};
  for (auto [u, v] : p) {
    auto d = cost(x, px, u) + cost(y, py, v);
    if (d < out.distance) {
      out = {u, v, d};
    }
  }
  return out;
}
} // namespace eez::daily::board

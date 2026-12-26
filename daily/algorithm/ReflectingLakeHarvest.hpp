// https://28q.github.io/eezCPLibrary/daily/algorithm/ReflectingLakeHarvest.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReflectingLakeHarvest.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <set>
namespace eez::daily::board {
struct LakeFish {
  Cell position;
  int direction;
  std::uint64_t speed;
  int size;
};
inline std::int64_t reflecting_lake_harvest(int h, int w, std::vector<LakeFish> fish) {
  if (h <= 0 || w <= 0 || std::int64_t(h) * w > std::numeric_limits<int>::max() - 1) {
    throw std::invalid_argument("dimensions");
  }
  if (fish.size() > static_cast<std::size_t>(h * w)) {
    throw std::invalid_argument("too many fish");
  }
  std::set<int> sizes;
  std::vector<int> occupancy(h * w, -1);
  for (int i = 0; i < static_cast<int>(fish.size()); ++i) {
    auto [p, d, speed, z] = fish[i];
    (void)speed;
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w || d < 0 || d >= 4 || z <= 0 ||
        !sizes.insert(z).second || occupancy[p.r * w + p.c] >= 0) {
      throw std::invalid_argument("fish");
    }
    occupancy[p.r * w + p.c] = i;
  }
  auto bounce = [](int length, int x, bool positive, std::uint64_t speed) {
    if (length == 1) {
      return std::pair{x, positive};
    }
    auto edge = static_cast<std::uint64_t>(length - 1), cycle = edge * 2;
    auto p = (positive ? static_cast<std::uint64_t>(x) : cycle - static_cast<std::uint64_t>(x));
    p = (p + speed % cycle) % cycle;
    return std::pair{static_cast<int>(p <= edge ? p : cycle - p), p < edge};
  };
  std::int64_t result = 0;
  for (int c = 0; c < w; ++c) {
    for (int i = 0; i < h; ++i) {
      int &f = occupancy[i * w + c];
      if (f >= 0) {
        result += fish[f].size;
        f = -1;
        break;
      }
    }
    std::vector<int> next(h * w, -1);
    for (int v : occupancy) {
      if (v >= 0) {
        auto &a = fish[v];
        bool horizontal = a.direction % 2 != 0;
        int &x = horizontal ? a.position.c : a.position.r;
        auto [j, plus] =
            bounce(horizontal ? w : h, x, a.direction == 1 || a.direction == 2, a.speed);
        x = j;
        a.direction = horizontal ? (plus ? 1 : 3) : (plus ? 2 : 0);
        int &target = next[a.position.r * w + a.position.c];
        if (target < 0 || fish[target].size < a.size) {
          target = v;
        }
      }
    }
    occupancy = std::move(next);
  }
  return result;
}
} // namespace eez::daily::board

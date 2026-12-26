// https://28q.github.io/eezCPLibrary/daily/algorithm/OrbitingRainClouds.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrbitingRainClouds.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
struct RainCloudState {
  std::vector<std::vector<std::int64_t>> water;
  std::vector<Cell> clouds;
};
inline RainCloudState
orbiting_rain_clouds(const Matrix &a, std::vector<Cell> clouds,
                     const std::vector<std::pair<std::int64_t, std::int64_t>> &moves) {
  auto [h, w] = detail::shape(a);
  if (!h || !w) {
    throw std::invalid_argument("empty");
  }
  RainCloudState result;
  auto &water = result.water;
  for (const auto &row : a) {
    for (auto x : row) {
      if (x < 0) {
        throw std::invalid_argument("water");
      }
    }
    water.emplace_back(row.begin(), row.end());
  }
  std::vector<char> flag(h * w);
  for (auto [r, c] : clouds) {
    if (r < 0 || r >= h || c < 0 || c >= w || flag[r * w + c]) {
      throw std::invalid_argument("cloud");
    }
    flag[r * w + c] = 1;
  }
  auto add = [&](int r, int c, int k) {
    if (water[r][c] > std::numeric_limits<std::int64_t>::max() - k) {
      throw std::overflow_error("water");
    }
    water[r][c] += k;
  };
  auto shifted = [](int p, std::int64_t d, int n) {
    return static_cast<int>((p + (d % n) + n) % n);
  };
  for (auto [dy, dx] : moves) {
    std::fill(flag.begin(), flag.end(), 0);
    for (Cell &p : clouds) {
      p = {shifted(p.r, dy, h), shifted(p.c, dx, w)};
      flag[p.r * w + p.c] = 1;
      add(p.r, p.c, 1);
    }
    for (auto [i, j] : clouds) {
      int k = 0;
      for (int r : {i - 1, i + 1}) {
        for (int c : {j - 1, j + 1}) {
          k += r >= 0 && r < h && c >= 0 && c < w && water[r][c] > 0;
        }
      }
      add(i, j, k);
    }
    clouds.clear();
    for (int i = 0; i < h; ++i) {
      for (int j = 0; j < w; ++j) {
        if (!flag[i * w + j] && water[i][j] >= 2) {
          water[i][j] -= 2;
          clouds.push_back({i, j});
        }
      }
    }
  }
  result.clouds = std::move(clouds);
  return result;
}
} // namespace eez::daily::board

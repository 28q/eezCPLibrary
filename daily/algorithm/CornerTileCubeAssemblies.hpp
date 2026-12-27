// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerTileCubeAssemblies.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerTileCubeAssemblies.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::uint64_t corner_tile_cube_assemblies(const std::vector<std::array<int, 4>> &tiles) {
  using A = std::array<int, 4>;
  using U = std::uint64_t;
  if (tiles.size() > 400) {
    throw std::length_error("tile count");
  }
  int n = tiles.size();
  auto rot = [](A a) {
    std::rotate(a.begin(), a.begin() + 1, a.end());
    return a;
  };
  auto key = [&](A a) {
    A m = a;
    for (int k = 1; k < 4; ++k) {
      a = rot(a);
      m = std::min(m, a);
    }
    return m;
  };
  std::vector<A> keys;
  std::map<A, std::pair<int, int>> stock;
  for (auto a : tiles) {
    A t = key(a);
    keys.push_back(t);
    auto &s = stock[t];
    ++s.first;
    if (!s.second) {
      A v = a;
      for (int k = 0; k < 4; ++k) {
        if (v == a) {
          ++s.second;
        }
        v = rot(v);
      }
    }
  }
  U ans = 0;
  for (int i = 0; i < n; ++i) {
    --stock[keys[i]].first;
    auto a = tiles[i];
    for (int j = i + 1; j < n; ++j) {
      --stock[keys[j]].first;
      for (int o = 0; o < 4; ++o) {
        U ways = 1;
        std::array<A, 4> used{};
        for (int k = 0; k < 4; ++k) {
          int p = (k + 1) % 4;
          A req = key({a[p], a[k], tiles[j][(o - k + 4) % 4], tiles[j][(o - p + 4) % 4]});
          auto it = stock.find(req);
          if (it == stock.end()) {
            ways = 0;
            break;
          }
          int left = it->second.first - std::count(used.begin(), used.begin() + k, req);
          if (left <= 0) {
            ways = 0;
            break;
          }
          used[k] = req;
          ways *= unsigned(left * it->second.second);
        }
        ans += ways;
      }
      ++stock[keys[j]].first;
    }
  }
  return ans;
}
} // namespace eez::daily::board

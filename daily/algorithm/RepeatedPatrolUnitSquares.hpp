// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedPatrolUnitSquares.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedPatrolUnitSquares.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <set>
namespace eez::daily::board {
inline std::int64_t repeated_patrol_unit_squares(const std::string &moves, std::int64_t k) {
  using I = std::int64_t;
  using P = std::pair<I, I>;
  if (k < 0 || moves.size() > 1000000 ||
      (moves.size() && k > (std::numeric_limits<I>::max() - 4000000) / I(moves.size()))) {
    throw std::invalid_argument("walk budget");
  }
  I x = 0, y = 0;
  std::vector<P> pts{{0, 0}};
  for (char c : moves) {
    if (c == 'N') {
      ++y;
    } else if (c == 'S') {
      --y;
    } else if (c == 'W') {
      --x;
    } else if (c == 'E') {
      ++x;
    } else {
      throw std::invalid_argument("direction");
    }
    pts.emplace_back(x, y);
  }
  if (!k || moves.empty()) {
    return 0;
  }
  const std::array<P, 4> corners{{{0, 0}, {1, 0}, {0, 1}, {1, 1}}};
  if (!x && !y) {
    std::set<P> s(pts.begin(), pts.end());
    I ans = 0;
    for (auto [a, b] : s) {
      if (s.count({a + 1, b}) && s.count({a, b + 1}) && s.count({a + 1, b + 1})) {
        ++ans;
      }
    }
    return ans;
  }
  auto norm = [&](I a, I b) {
    I v = x ? a : b, d = x ? x : y, u = std::abs(d), rem = v % u;
    if (rem < 0) {
      rem += u;
    }
    I q = (v - rem) / d;
    return std::pair{P{a - q * x, b - q * y}, q};
  };
  std::map<P, std::vector<P>> paths;
  for (auto [a, b] : pts) {
    auto [key, t] = norm(a, b);
    paths[key].emplace_back(t, t + k);
  }
  for (auto &[key, z] : paths) {
    (void)key;
    std::sort(z.begin(), z.end());
    std::vector<P> m;
    for (auto [l, r] : z) {
      if (m.empty() || m.back().second < l) {
        m.emplace_back(l, r);
      } else {
        m.back().second = std::max(m.back().second, r);
      }
    }
    z.swap(m);
  }
  I total = 0;
  for (const auto &[base, unused] : paths) {
    (void)unused;
    std::array<const std::vector<P> *, 4> v{};
    std::array<I, 4> offset{};
    bool ok = true;
    for (int j = 0; j < 4; ++j) {
      auto [a, b] = corners[j];
      auto [other, q] = norm(base.first + a, base.second + b);
      auto it = paths.find(other);
      if (it == paths.end()) {
        ok = false;
        break;
      }
      v[j] = &it->second;
      offset[j] = q;
    }
    if (!ok) {
      continue;
    }
    std::array<std::size_t, 4> at{};
    while (true) {
      I l = std::numeric_limits<I>::min(), r = std::numeric_limits<I>::max();
      bool end = false;
      for (int j = 0; j < 4; ++j) {
        if (at[j] == v[j]->size()) {
          end = true;
          break;
        }
        auto [a, b] = (*v[j])[at[j]];
        l = std::max(l, a - offset[j]);
        r = std::min(r, b - offset[j]);
      }
      if (end) {
        break;
      }
      if (r > l) {
        total += r - l;
      }
      for (int j = 0; j < 4; ++j) {
        if ((*v[j])[at[j]].second - offset[j] == r) {
          ++at[j];
        }
      }
    }
  }
  return total;
}
} // namespace eez::daily::board

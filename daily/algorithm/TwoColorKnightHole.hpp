// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorKnightHole.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorKnightHole.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <unordered_map>
namespace eez::daily::board {
inline std::optional<int> two_color_knight_hole(const Bits &a, const Bits &b, int cap = 10) {
  if (cap < 0 || cap > 10) {
    throw std::invalid_argument("limit 0..10");
  }
  using K = std::uint32_t;
  auto encode = [](const Bits &g) {
    if (detail::shape(g) != detail::Shape{5, 5}) {
      throw std::invalid_argument("5x5");
    }
    int hole = -1;
    K mask = 0;
    for (int i = 0; i < 25; ++i) {
      char x = g[i / 5][i % 5];
      if (x == '1') {
        mask |= 1u << i;
      } else if (x == ' ' && hole < 0) {
        hole = i;
      } else if (x != '0') {
        throw std::invalid_argument("pieces");
      }
    }
    if (hole < 0 || std::popcount(mask) != 12) {
      throw std::invalid_argument("12+12+1");
    }
    return (mask << 5) | K(hole);
  };
  auto search = [](K src, int limit) {
    std::unordered_map<K, int> d{{src, 0}};
    std::vector<K> q{src};
    for (std::size_t i = 0; i < q.size(); ++i) {
      K key = q[i], mask = key >> 5;
      int v = key & 31, dist = d.at(key);
      if (dist == limit) {
        continue;
      }
      for (int r = 0; r < 5; ++r) {
        for (int c = 0; c < 5; ++c) {
          if (std::abs(r - v / 5) * std::abs(c - v % 5) == 2) {
            int t = r * 5 + c;
            K m = mask;
            if ((m >> t) & 1) {
              m ^= (1u << v) | (1u << t);
            }
            K nk = (m << 5) | K(t);
            if (d.emplace(nk, dist + 1).second) {
              q.push_back(nk);
            }
          }
        }
      }
    }
    return d;
  };
  K x = encode(a), y = encode(b);
  auto l = search(x, cap / 2), r = search(y, (cap + 1) / 2);
  int z = cap + 1;
  for (auto [s, v] : l) {
    auto j = r.find(s);
    if (j != r.end()) {
      z = std::min(z, v + j->second);
    }
  }
  if (z > cap) {
    return {};
  }
  return z;
}
} // namespace eez::daily::board

// https://28q.github.io/eezCPLibrary/daily/algorithm/FaceTurnCube.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceTurnCube.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
inline std::map<char, Bits> face_turn_cube(const std::vector<std::string> &moves) {
  using V = std::array<int, 3>;
  struct Face {
    char id, color;
    V n, right, down;
  };
  const std::array<Face, 6> fs{{{'U', 'w', {0, 1, 0}, {1, 0, 0}, {0, 0, 1}},
                                {'D', 'y', {0, -1, 0}, {1, 0, 0}, {0, 0, -1}},
                                {'F', 'r', {0, 0, 1}, {1, 0, 0}, {0, -1, 0}},
                                {'B', 'o', {0, 0, -1}, {-1, 0, 0}, {0, -1, 0}},
                                {'L', 'g', {-1, 0, 0}, {0, 0, 1}, {0, -1, 0}},
                                {'R', 'b', {1, 0, 0}, {0, 0, -1}, {0, -1, 0}}}};
  auto dot = [](V a, V b) { return a[0] * b[0] + a[1] * b[1] + a[2] * b[2]; };
  struct Sticker {
    V p, n;
    char c;
  };
  std::vector<Sticker> a;
  for (auto f : fs) {
    for (int i = -1; i <= 1; ++i) {
      for (int j = -1; j <= 1; ++j) {
        V p = f.n;
        for (int t = 0; t < 3; ++t) {
          p[t] += j * f.right[t] + i * f.down[t];
        }
        a.push_back({p, f.n, f.color});
      }
    }
  }
  for (const auto &m : moves) {
    if (m.size() != 2 || (m[1] != '+' && m[1] != '-')) {
      throw std::invalid_argument("turn");
    }
    auto f = std::find_if(fs.begin(), fs.end(), [&](auto x) { return x.id == m[0]; });
    if (f == fs.end()) {
      throw std::invalid_argument("face");
    }
    V n = f->n;
    int sign = m[1] == '+' ? -1 : 1;
    auto rot = [&](V v) {
      V out{};
      int proj = dot(n, v);
      for (int t = 0; t < 3; ++t) {
        out[t] = proj * n[t] +
                 sign * (n[(t + 1) % 3] * v[(t + 2) % 3] - n[(t + 2) % 3] * v[(t + 1) % 3]);
      }
      return out;
    };
    for (auto &x : a) {
      if (dot(n, x.p) == 1) {
        x.p = rot(x.p);
        x.n = rot(x.n);
      }
    }
  }
  std::map<char, Bits> out;
  for (auto f : fs) {
    Bits b(3, std::string(3, '?'));
    for (auto x : a) {
      if (x.n == f.n) {
        b[1 + dot(x.p, f.down)][1 + dot(x.p, f.right)] = x.c;
      }
    }
    out.emplace(f.id, b);
  }
  return out;
}
} // namespace eez::daily::board

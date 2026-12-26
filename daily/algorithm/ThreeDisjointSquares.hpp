// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeDisjointSquares.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeDisjointSquares.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
struct SquareTriple {
  std::int64_t sum;
  std::array<Cell, 3> corners;
};
inline std::optional<SquareTriple> three_disjoint_squares(const Matrix &a, int k) {
  auto [h, w] = detail::shape(a);
  if (k < 1) {
    throw std::invalid_argument("square size");
  }
  if (k > h || k > w) {
    return std::nullopt;
  }
  using P = std::pair<std::int64_t, int>;
  const P bad{std::numeric_limits<std::int64_t>::min(), -1};
  std::optional<SquareTriple> ans;
  for (int transpose = 0; transpose < 2; ++transpose) {
    for (int flip = 0; flip < 2; ++flip) {
      int H = transpose ? w : h, W = transpose ? h : w, R = H - k + 1, C = W - k + 1;
      std::vector<std::vector<std::int64_t>> pref(H + 1, std::vector<std::int64_t>(W + 1));
      for (int y = 0; y < H; ++y) {
        std::int64_t part = 0;
        for (int x = 0; x < W; ++x) {
          int r = flip ? H - 1 - y : y;
          part += transpose ? a[x][r] : a[r][x];
          pref[y + 1][x + 1] = pref[y][x + 1] + part;
        }
      }
      auto id = [&](int r, int c) { return r * C + c; };
      std::vector<P> left(R * C), right(R * C), by(R, bad), top(R), bot(R);
      for (int r = 0; r < R; ++r) {
        for (int c = 0; c < C; ++c) {
          auto v = (pref[r + k][c + k] - pref[r][c + k]) - (pref[r + k][c] - pref[r][c]);
          P p{v, id(r, c)};
          by[r] = std::max(by[r], p);
          left[id(r, c)] = right[id(r, c)] = p;
        }
      }
      for (int r = R - 1; r >= 0; --r) {
        for (int c = 0; c < C; ++c) {
          auto &v = left[id(r, c)];
          if (c) {
            v = std::max(v, left[id(r, c - 1)]);
          }
          if (r + 1 < R) {
            v = std::max(v, left[id(r + 1, c)]);
          }
        }
        for (int c = C - 1; c >= 0; --c) {
          auto &v = right[id(r, c)];
          if (c + 1 < C) {
            v = std::max(v, right[id(r, c + 1)]);
          }
          if (r + 1 < R) {
            v = std::max(v, right[id(r + 1, c)]);
          }
        }
      }
      for (int i = 0; i < R; ++i) {
        top[i] = i ? std::max(top[i - 1], by[i]) : by[i];
      }
      for (int i = R - 1; i >= 0; --i) {
        bot[i] = i + 1 < R ? std::max(bot[i + 1], by[i]) : by[i];
      }
      auto best = [&](P p, P q, P t) {
        auto sum = p.first + q.first + t.first;
        if (ans && ans->sum >= sum) {
          return;
        }
        auto loc = [&](P b) {
          int r = b.second / C, c = b.second % C;
          if (flip) {
            r = H - k - r;
          }
          return transpose ? Cell{c, r} : Cell{r, c};
        };
        ans = SquareTriple{sum, {loc(p), loc(q), loc(t)}};
      };
      for (int r = k; r < R; ++r) {
        if (r <= R - 1 - k) {
          best(top[r - k], by[r], bot[r + k]);
        }
        for (int c = k; c < C; ++c) {
          best(top[r - k], left[id(r, c - k)], right[id(r, c)]);
        }
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board

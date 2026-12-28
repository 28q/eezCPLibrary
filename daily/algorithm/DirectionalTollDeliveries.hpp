// https://28q.github.io/eezCPLibrary/daily/algorithm/DirectionalTollDeliveries.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DirectionalTollDeliveries.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>

namespace eez::daily::board {
struct DeliveryToll {
  char op;
  int v;
};
struct GridOrder {
  Cell at;
  int pay;
};
inline std::optional<std::int64_t> directional_toll_deliveries(int h, int w, Cell s, int T,
                                                               const std::array<DeliveryToll, 4> &f,
                                                               const std::vector<GridOrder> &o) {
  if (h <= 0 || w <= 0 || h > 10 || w > 10 || T < 0 || T > 20 || o.size() > 10) {
    throw std::invalid_argument("bounds");
  }
  auto at = [&](Cell p) {
    if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w) {
      throw std::out_of_range("cell");
    }
    return p.r * w + p.c;
  };
  int src = at(s), M = 1 << o.size(), n = h * w;
  std::vector<int> id(n, -1);
  for (int i = 0; i < int(o.size()); ++i) {
    int p = at(o[i].at);
    if (p == src || id[p] >= 0 || o[i].pay < 1 || o[i].pay > 4) {
      throw std::invalid_argument("customer");
    }
    id[p] = i;
  }
  for (auto t : f) {
    if (t.v < 1 || t.v > 4 || (t.op != '+' && t.op != '-' && t.op != '*' && t.op != '/')) {
      throw std::invalid_argument("toll");
    }
  }
  using I = std::int64_t;
  constexpr I bad = std::numeric_limits<I>::min();
  std::vector<I> a(M * n, bad), b(a);
  a[src] = 0;
  for (int t = 0; t < T; ++t) {
    std::fill(b.begin(), b.end(), bad);
    for (int m = 0; m < M; ++m) {
      for (int p = 0; p < n; ++p) {
        if (a[m * n + p] != bad) {
          for (int d = 0; d <= 4; ++d) {
            int r = p / w, c = p % w;
            I val = a[m * n + p];
            if (d != 4) {
              r += detail::dr[d];
              c += detail::dc[d];
              if (r < 0 || r >= h || c < 0 || c >= w) {
                continue;
              }
              auto [op, k] = f[d];
              if (op == '+') {
                val += k;
              } else if (op == '-') {
                val -= k;
              } else if (op == '*') {
                val *= k;
              } else {
                val = val / k - (val % k < 0);
              }
            }
            int q = r * w + c, j = id[q];
            auto &u = b[m * n + q];
            u = std::max(u, val);
            if (j >= 0 && !(m >> j & 1)) {
              auto &v = b[(m | (1 << j)) * n + q];
              v = std::max(v, val + o[j].pay);
            }
          }
        }
      }
    }
    a.swap(b);
  }
  I ans = *std::max_element(a.end() - n, a.end());
  if (ans == bad) {
    return {};
  }
  return ans;
}
} // namespace eez::daily::board

// https://28q.github.io/eezCPLibrary/daily/algorithm/MonotoneWageJourney.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonotoneWageJourney.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::int64_t monotone_wage_journey(const Matrix &wage, const Matrix &right,
                                          const Matrix &down) {
  auto [h, w] = detail::shape(wage);
  if (!h || !w || right.size() != std::size_t(h) || down.size() != std::size_t(h - 1)) {
    throw std::invalid_argument("shapes");
  }
  std::vector<int> rates;
  for (auto &r : wage) {
    for (int v : r) {
      if (v <= 0) {
        throw std::invalid_argument("wage");
      }
      rates.push_back(v);
    }
  }
  auto ck = [](const Matrix &a, int len) {
    for (auto &r : a) {
      if (r.size() != static_cast<std::size_t>(len)) {
        throw std::invalid_argument("edge row");
      }
      for (int v : r) {
        if (v < 0) {
          throw std::invalid_argument("negative fee");
        }
      }
    }
  };
  ck(right, w - 1);
  ck(down, w);
  std::sort(rates.begin(), rates.end());
  rates.erase(std::unique(rates.begin(), rates.end()), rates.end());
  using L = std::int64_t;
  using P = std::pair<L, L>;
  int R = rates.size();
  std::vector<std::vector<P>> up(w, std::vector<P>(R, {-1, 0}));
  std::vector<P> left;
  for (int i = 0; i < h; ++i) {
    for (int j = 0; j < w; ++j) {
      int rank = std::lower_bound(rates.begin(), rates.end(), wage[i][j]) - rates.begin();
      std::vector<P> here(R, {-1, 0});
      if (!i && !j) {
        here[rank] = {0, 0};
      }
      auto advance = [&](const std::vector<P> &from, int cost) {
        for (int k = 0; k < R; ++k) {
          auto [days, cash] = from[k];
          if (days < 0) {
            continue;
          }
          L extra = std::max<L>(0, (L(cost) - cash + rates[k] - 1) / rates[k]);
          L nd = days + extra + 1, nc = cash + extra * rates[k] - cost;
          auto &dst = here[std::max(rank, k)];
          if (dst.first < 0 || nd < dst.first || (nd == dst.first && nc > dst.second)) {
            dst = {nd, nc};
          }
        }
      };
      if (i) {
        advance(up[j], down[i - 1][j]);
      }
      if (j) {
        advance(left, right[i][j - 1]);
      }
      up[j] = here;
      left = std::move(here);
    }
  }
  L best = std::numeric_limits<L>::max();
  for (auto [d, c] : left) {
    (void)c;
    if (d >= 0) {
      best = std::min(best, d);
    }
  }
  return best;
}
} // namespace eez::daily::board

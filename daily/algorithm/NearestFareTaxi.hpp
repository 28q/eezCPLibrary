// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestFareTaxi.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestFareTaxi.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <tuple>
namespace eez::daily::board {
struct TaxiDelivery {
  std::int64_t fuel;
  std::vector<int> order;
};
inline std::optional<TaxiDelivery>
nearest_fare_taxi(const Bits &g, Cell start, std::int64_t fuel,
                  const std::vector<std::pair<Cell, Cell>> &trips) {
  auto [h, w] = detail::bits(g);
  auto valid = [&](Cell p) {
    return p.r >= 0 && p.c >= 0 && p.r < h && p.c < w && g[p.r][p.c] == '0';
  };
  if (fuel < 0 || !valid(start) || trips.size() > static_cast<std::size_t>(h * w)) {
    throw std::invalid_argument("start/trip count");
  }
  std::vector<bool> taken(h * w);
  for (auto [s, t] : trips) {
    if (!valid(s) || !valid(t) || taken[s.r * w + s.c]) {
      throw std::invalid_argument("trip");
    }
    taken[s.r * w + s.c] = true;
  }
  auto bfs = [&](Cell s) {
    std::vector<int> d(h * w, -1), q{s.r * w + s.c};
    d[q[0]] = 0;
    for (std::size_t i = 0; i < q.size(); ++i) {
      int v = q[i];
      for (int j = 0; j < 4; ++j) {
        Cell p{v / w + detail::dr[j], v % w + detail::dc[j]};
        if (valid(p) && d[p.r * w + p.c] < 0) {
          d[p.r * w + p.c] = d[v] + 1;
          q.push_back(p.r * w + p.c);
        }
      }
    }
    return d;
  };
  TaxiDelivery out{fuel, {}};
  std::vector<bool> done(trips.size());
  Cell at = start;
  while (out.order.size() < trips.size()) {
    auto d = bfs(at);
    int id = -1;
    std::tuple<int, int, int> best;
    for (int i = 0; i < static_cast<int>(trips.size()); ++i) {
      auto p = trips[i].first;
      int z = d[p.r * w + p.c];
      if (done[i] || z < 0) {
        continue;
      }
      auto key = std::tuple{z, p.r, p.c};
      if (id < 0 || key < best) {
        best = key;
        id = i;
      }
    }
    if (id < 0) {
      return std::nullopt;
    }
    auto [s, t] = trips[id];
    int empty = d[s.r * w + s.c], ride = bfs(s)[t.r * w + t.c];
    if (ride < 0 || out.fuel < std::int64_t(empty) + ride) {
      return std::nullopt;
    }
    out.fuel -= empty;
    if (out.fuel > std::numeric_limits<std::int64_t>::max() - ride) {
      throw std::overflow_error("fuel");
    }
    out.fuel += ride;
    done[id] = true;
    out.order.push_back(id);
    at = t;
  }
  return out;
}
} // namespace eez::daily::board

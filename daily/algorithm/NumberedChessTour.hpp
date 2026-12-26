// https://28q.github.io/eezCPLibrary/daily/algorithm/NumberedChessTour.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NumberedChessTour.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include <array>
#include <functional>
namespace eez::daily::board {
inline std::pair<int, int> numbered_chess_tour(const Matrix &a) {
  auto [n, w] = detail::shape(a);
  if (n < 1 || n > 10 || n != w) {
    throw std::invalid_argument("square size 1..10");
  }
  int count = n * n;
  std::vector<int> where(count, -1);
  for (int i = 0; i < count; ++i) {
    int k = a[i / n][i % n];
    if (k < 1 || k > count || where[k - 1] != -1) {
      throw std::invalid_argument("not numbered permutation");
    }
    where[k - 1] = i;
  }
  std::vector<std::vector<int>> adj(3 * count);
  for (int i = 0; i < count; ++i) {
    for (int j = 0; j < count; ++j) {
      if (i == j) {
        continue;
      }
      int dr = std::abs(i / n - j / n), dc = std::abs(i % n - j % n);
      if (dr * dc == 2) {
        adj[3 * i].push_back(3 * j);
      }
      if (dr == dc) {
        adj[3 * i + 1].push_back(3 * j + 1);
      }
      if (!dr || !dc) {
        adj[3 * i + 2].push_back(3 * j + 2);
      }
    }
  }
  using P = std::pair<int, int>;
  constexpr P inf{1000000, 1000000};
  std::array<P, 3> carry{};
  for (int k = 1; k < count; ++k) {
    std::vector<P> dist(3 * count, inf);
    using Item = std::pair<P, int>;
    std::priority_queue<Item, std::vector<Item>, std::greater<Item>> q;
    for (int t = 0; t < 3; ++t) {
      int v = 3 * where[k - 1] + t;
      q.push({carry[t], v});
      dist[v] = carry[t];
    }
    while (!q.empty()) {
      auto [p, v] = q.top();
      q.pop();
      if (p != dist[v]) {
        continue;
      }
      auto relax = [&](int u, int change) {
        P b{p.first + 1, p.second + change};
        if (b < dist[u]) {
          dist[u] = b;
          q.push({b, u});
        }
      };
      for (int u : adj[v]) {
        relax(u, 0);
      }
      for (int t = 0; t < 3; ++t) {
        if (t != v % 3) {
          relax(v / 3 * 3 + t, 1);
        }
      }
    }
    for (int t = 0; t < 3; ++t) {
      carry[t] = dist[3 * where[k] + t];
    }
  }
  return *std::min_element(carry.begin(), carry.end());
}
} // namespace eez::daily::board

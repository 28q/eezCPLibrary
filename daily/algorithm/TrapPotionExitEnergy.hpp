// https://28q.github.io/eezCPLibrary/daily/algorithm/TrapPotionExitEnergy.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TrapPotionExitEnergy.hpp
#pragma once
#include "detail/grid_operation_base.inc"

namespace eez::daily::board {
inline std::optional<std::int64_t> trap_potion_exit_energy(const Matrix &a, int initial, Cell s,
                                                           Cell g) {
  auto [h, w] = detail::shape(a);
  int n = h * w;
  auto id = [&](Cell p) {
    if (p.r < 0 || p.c < 0 || p.r >= h || p.c >= w || a[p.r][p.c] != 0) {
      throw std::invalid_argument("empty endpoint");
    }
    return p.r * w + p.c;
  };
  int start = id(s), goal = id(g);
  if (initial < 0) {
    throw std::invalid_argument("energy");
  }
  std::vector<int> comp(n, -1), trap(n, -1), pos, amount;
  for (int i = 0; i < n; ++i) {
    int v = a[i / w][i % w];
    if (v < -100000 || v > 99999) {
      throw std::invalid_argument("cave value");
    }
    if (v < 0 && v != -100000) {
      trap[i] = pos.size();
      pos.push_back(i);
      amount.push_back(-v);
    }
  }
  int T = pos.size();
  if (T > 15) {
    throw std::length_error("trap count");
  }
  auto neighbors = [&](int i, auto f) {
    for (int d = 0; d < 4; ++d) {
      int r = i / w + detail::dr[d], c = i % w + detail::dc[d];
      if (r >= 0 && c >= 0 && r < h && c < w) {
        f(r * w + c);
      }
    }
  };
  std::vector<std::int64_t> gain;
  std::vector<unsigned> touch;
  for (int i = 0; i < n; ++i) {
    if (comp[i] < 0 && a[i / w][i % w] >= 0) {
      int z = gain.size();
      gain.push_back(0);
      touch.push_back(0);
      std::vector<int> q{i};
      comp[i] = z;
      for (std::size_t t = 0; t < q.size(); ++t) {
        int j = q[t];
        gain[z] += a[j / w][j % w];
        neighbors(j, [&](int v) {
          if (trap[v] >= 0) {
            touch[z] |= 1U << trap[v];
          } else if (a[v / w][v % w] >= 0 && comp[v] < 0) {
            comp[v] = z;
            q.push_back(v);
          }
        });
      }
    }
  }
  int sc = comp[start], gc = comp[goal];
  std::vector<int> nearby;
  for (int j = 0; j < int(gain.size()); ++j) {
    if (touch[j] && j != sc) {
      nearby.push_back(j);
    }
  }
  std::vector<unsigned> adj(T);
  for (int t = 0; t < T; ++t) {
    neighbors(pos[t], [&](int v) {
      if (trap[v] >= 0) {
        adj[t] |= 1U << trap[v];
      }
    });
  }
  unsigned end = 1U << T;
  std::vector<bool> ok(end);
  ok[0] = true;
  std::optional<std::int64_t> ans;
  for (unsigned mask = 0; mask < end; ++mask) {
    if (ok[mask]) {
      auto energy = initial + gain[sc];
      unsigned choices = touch[sc];
      bool escape = sc == gc;
      for (int t = 0; t < T; ++t) {
        if (mask & (1U << t)) {
          energy -= amount[t];
          choices |= adj[t];
        }
      }
      for (int j : nearby) {
        if (touch[j] & mask) {
          energy += gain[j];
          choices |= touch[j];
          if (j == gc) {
            escape = true;
          }
        }
      }
      if (escape && (!ans || *ans < energy)) {
        ans = energy;
      }
      for (int t = 0; t < T; ++t) {
        if (!(mask & (1U << t)) && (choices & (1U << t)) && energy >= amount[t]) {
          ok[mask | (1U << t)] = true;
        }
      }
    }
  }
  return ans;
}
} // namespace eez::daily::board

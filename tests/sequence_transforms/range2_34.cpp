#include "daily/algorithm/GrowingStockResetDeadline.hpp"
#include "daily/algorithm/RightwardHigherMeetingIndex.hpp"
#include "daily/algorithm/IndependentRangeClearPrefix.hpp"
#include "daily/algorithm/HalfSubtractArrayBudget.hpp"
#include "daily/algorithm/AudienceAndRoleAssignment.hpp"
#include "daily/algorithm/CyclicUnequalNeighborColors.hpp"
#include "daily/algorithm/TreeLocalTwoColorBaskets.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using P = std::pair<int, int>;
static int fruit(std::vector<P> &a, int k) {
  int best = 0, total = 0;
  for (auto [r, b] : a) {
    total += r + b;
  }
  if (total < k) {
    return 0;
  }
  auto enumerate = [&](auto &&self, int i, int left, bool colored, int sites, int mask) -> void {
    if (!left) {
      if (sites == 1 || mask != 3) {
        best = std::max(best, 1 + fruit(a, k));
      }
      return;
    }
    if (i == (int)a.size()) {
      return;
    }
    auto [r, b] = a[i];
    for (int x = 0; x <= std::min(r, left); ++x) {
      for (int y = 0; y <= std::min(b, left - x); ++y) {
        bool used = x + y > 0;
        int nextmask = mask | (x ? 1 : 0) | (y ? 2 : 0);
        if ((colored || used) && sites + used > 1 && nextmask == 3) {
          continue;
        }
        a[i] = {r - x, b - y};
        self(self, i + 1, left - x - y, colored || used, sites + used, nextmask);
        a[i] = {r, b};
      }
    }
  };
  enumerate(enumerate, 0, k, false, 0, 0);
  return best;
}
int main() {
  std::mt19937 rng(345712);
  int checks = 0;
  for (int t = 0; t < 500; ++t) {
    int n = rng() % 6, limit = int(rng() % 27) - 2;
    std::vector<P> a(n);
    V v(n);
    for (int i = 0; i < n; ++i) {
      a[i] = {int(rng() % 6), int(rng() % 5)};
      v[i] = a[i].first;
    }
    std::set<V> states{v};
    int ans = -1;
    for (int k = 0; k <= n; ++k) {
      bool ok = false;
      for (auto &s : states) {
        if (std::accumulate(s.begin(), s.end(), 0) <= limit) {
          ok = true;
        }
      }
      if (ok) {
        ans = k;
        break;
      }
      std::set<V> next;
      for (auto s : states) {
        for (int i = 0; i < n; ++i) {
          s[i] += a[i].second;
        }
        next.insert(s);
        for (int i = 0; i < n; ++i) {
          int old = s[i];
          s[i] = 0;
          next.insert(s);
          s[i] = old;
        }
      }
      states.swap(next);
    }
    auto p = growing_stock_reset_deadline(a, limit);
    assert(p.value_or(-1) == ans);
    ++checks;
  }
  for (int t = 0; t < 330; ++t) {
    int n = 1 + rng() % 13;
    V a(n);
    for (int &x : a) {
      x = int(rng() % 8) - 4;
    }
    RightwardHigherMeetingIndex p(a);
    for (int k = 0; k < 6; ++k) {
      std::vector<V> reachable(n, V(n));
      for (int i = 0; i < n; ++i) {
        reachable[i][i] = 1;
        for (int j = i; j < n; ++j) {
          if (reachable[i][j]) {
            for (int z = j + 1; z < n; ++z) {
              if (a[z] > a[j]) {
                reachable[i][z] = 1;
              }
            }
          }
        }
      }
      for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) {
          int first = -1;
          for (int z = 0; z < n; ++z) {
            if (reachable[i][z] && reachable[j][z]) {
              first = z;
              break;
            }
          }
          assert(p.meet(i, j) == first);
          ++checks;
        }
      }
      int i = rng() % n, v = int(rng() % 8) - 4;
      a[i] = v;
      p.set(i, v);
    }
  }
  for (int t = 0; t < 720; ++t) {
    int n = rng() % 8, q = rng() % 12;
    V a(n), cap(n);
    for (int &x : a) {
      x = rng() % 8;
    }
    std::vector<std::array<int, 3>> ops;
    for (int i = 0; i < q; ++i) {
      int l = rng() % (n + 1), r = l + rng() % (n - l + 1);
      ops.push_back({l, r, int(rng() % 5)});
    }
    int ans = -1;
    for (int k = 0; k <= q; ++k) {
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (cap[i] < a[i]) {
          ok = false;
        }
      }
      if (ok) {
        ans = k;
        break;
      }
      if (k < q) {
        auto [l, r, v] = ops[k];
        for (int i = l; i < r; ++i) {
          cap[i] += v;
        }
      }
    }
    assert(independent_range_clear_prefix(a, ops).value_or(-1) == ans);
    ++checks;
  }
  for (int t = 0; t < 625; ++t) {
    int n = rng() % 8, k = rng() % 9, H = rng() % 6, S = rng() % 6;
    V a(n);
    for (int &i : a) {
      i = rng() % 16;
    }
    auto rec = [&](auto &&self, int i, int h, int s) -> int {
      if (i == n) {
        return 0;
      }
      int x = a[i], half = (x + 1) / 2, b = x + self(self, i + 1, h, s);
      if (h) {
        b = std::min(b, half + self(self, i + 1, h - 1, s));
      }
      if (s && x >= k) {
        b = std::min(b, x - k + self(self, i + 1, h, s - 1));
      }
      if (h && s && x >= k) {
        b = std::min(b, (x - k + 1) / 2 + self(self, i + 1, h - 1, s - 1));
      }
      if (h && s && half >= k) {
        b = std::min(b, half - k + self(self, i + 1, h - 1, s - 1));
      }
      return b;
    };
    assert(half_subtract_array_budget(a, k, H, S) == rec(rec, 0, H, S));
    ++checks;
  }
  for (int t = 0; t < 720; ++t) {
    int n = rng() % 8, p = rng() % 4, k = rng() % 5;
    V a(n);
    std::vector<V> roles(n, V(p));
    for (int i = 0; i < n; ++i) {
      a[i] = rng() % 12;
      for (int &x : roles[i]) {
        x = rng() % 12;
      }
    }
    int best = -1;
    auto rec = [&](auto &&self, int i, int taken, int spec, int z) -> void {
      if (i == n) {
        if (taken == (1 << p) - 1) {
          best = std::max(best, z);
        }
        return;
      }
      self(self, i + 1, taken, spec, z);
      if (spec < k) {
        self(self, i + 1, taken, spec + 1, z + a[i]);
      }
      for (int j = 0; j < p; ++j) {
        if (!(taken >> j & 1)) {
          self(self, i + 1, taken | (1 << j), spec, z + roles[i][j]);
        }
      }
    };
    rec(rec, 0, 0, 0, 0);
    assert(audience_and_role_assignment(a, roles, p, k).value_or(-1) == best);
    ++checks;
  }
  for (int t = 0; t < 590; ++t) {
    int n = rng() % 10;
    V a(n), b(n);
    for (int &x : a) {
      x = rng() % 4;
    }
    auto ok = [&](const V &v) {
      for (int i = 0; i < n; ++i) {
        int j = (i + 1) % n;
        if (a[i] != a[j] && v[i] == v[j]) {
          return false;
        }
      }
      return true;
    };
    int optimum = !n ? 0 : 1;
    for (; optimum <= 3; ++optimum) {
      auto rec = [&](auto &&self, int i) -> bool {
        if (i == n) {
          return ok(b);
        }
        for (int c = 0; c < optimum; ++c) {
          b[i] = c;
          if (self(self, i + 1)) {
            return true;
          }
        }
        return false;
      };
      if (rec(rec, 0)) {
        break;
      }
    }
    auto c = cyclic_unequal_neighbor_colors(a);
    assert(c.count == optimum && (int)c.color.size() == n && ok(c.color));
    for (int z : c.color) {
      assert(z >= 0 && z < optimum);
    }
    ++checks;
  }
  for (int t = 0; t < 310; ++t) {
    int n = rng() % 4, k = 2 + rng() % 4;
    std::vector<P> a(n);
    for (auto &[r, b] : a) {
      r = rng() % 3;
      b = rng() % 3;
    }
    assert(tree_local_two_color_baskets(a, k) == fruit(a, k));
    ++checks;
  }
  assert(tree_local_two_color_baskets({{2, 3}, {0, 3}}, 1) == 8);
  std::cout << checks << " independent checks\n";
}

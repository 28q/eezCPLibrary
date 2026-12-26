#include "daily/algorithm/CyclicWindowSumPreimage.hpp"
#include "daily/algorithm/AdjacentExtremumObservations.hpp"
#include "daily/algorithm/WeightedLipschitzReplacements.hpp"
#include "daily/algorithm/BudgetNeighborCopyMinimum.hpp"
#include "daily/algorithm/EraseValueMaxSubarray.hpp"
#include "daily/algorithm/OneEditBalancedCuts.hpp"
#include "daily/algorithm/OneTimeDoublingGcdWindow.hpp"
#include "daily/algorithm/CyclicPurchaseRotations.hpp"
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using LV = std::vector<L>;
static LV windows(const V &a, int k) {
  int n = int(a.size());
  LV s(n);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < k; ++j) {
      s[i] += a[(i + j) % n];
    }
  }
  return s;
}
static std::vector<V> words(int n, int alph, int off) {
  std::vector<V> w(1);
  for (int i = 0; i < n; ++i) {
    std::vector<V> q;
    for (auto x : w) {
      x.push_back(0);
      for (int v = 0; v < alph; ++v) {
        x.back() = off + v;
        q.push_back(x);
      }
    }
    w = std::move(q);
  }
  return w;
}
static bool bounds(const V &a, const V &l, const V &h) {
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i] < l[i] || a[i] > h[i]) {
      return false;
    }
  }
  return true;
}
static bool observed(const V &a, const std::vector<AdjacentExtremumObservation> &o) {
  for (std::size_t i = 0; i < o.size(); ++i) {
    if ((o[i].maximum ? std::max(a[i], a[i + 1]) : std::min(a[i], a[i + 1])) != o[i].value) {
      return false;
    }
  }
  return true;
}
static bool lip(const V &a, int b) {
  for (std::size_t i = 1; i < a.size(); ++i) {
    if (std::llabs(L(a[i]) - a[i - 1]) > b) {
      return false;
    }
  }
  return true;
}
static L edits(const V &a, const V &x, const V &p) {
  L c = 0;
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (a[i] != x[i]) {
      c += p[i];
    }
  }
  return c;
}
static L copied(V a, int k) {
  std::set<V> layer{a};
  L v = std::accumulate(a.begin(), a.end(), L(0));
  for (int r = 0; r < k; ++r) {
    std::set<V> b;
    for (auto x : layer) {
      for (int i = 0; i < int(x.size()); ++i) {
        for (int j : {i - 1, i + 1}) {
          if (j >= 0 && j < int(x.size())) {
            V y = x;
            y[i] = x[j];
            v = std::min(v, std::accumulate(y.begin(), y.end(), L(0)));
            b.insert(y);
          }
        }
      }
    }
    layer.swap(b);
  }
  return v;
}
static L sub(const V &a) {
  L v = LLONG_MIN;
  for (std::size_t i = 0; i < a.size(); ++i) {
    L s = 0;
    for (std::size_t j = i; j < a.size(); ++j) {
      v = std::max(v, s += a[j]);
    }
  }
  return v;
}
static int cuts(const V &a) {
  int c = 0;
  for (std::size_t i = 1; i < a.size(); ++i) {
    c += std::accumulate(a.begin(), a.begin() + i, L(0)) ==
         std::accumulate(a.begin() + i, a.end(), L(0));
  }
  return c;
}
static L gcdscore(const V &a, int k) {
  L v = 0;
  const int n = int(a.size());
  for (int m = 0; m < (1 << n); ++m) {
    if (std::popcount(unsigned(m)) <= k) {
      for (int i = 0; i < n; ++i) {
        L g = 0;
        for (int j = i; j < n; ++j) {
          g = std::gcd(g, L(a[j]) * ((m >> j & 1) + 1));
          v = std::max(v, g * (j - i + 1));
        }
      }
    }
  }
  return v;
}
// Exact state shortest path: (seller rotation, collected-type mask), no bounded-horizon formula.
static L buy(const V &p, int fee) {
  int n = int(p.size());
  if (!n) {
    return 0;
  }
  int all = 1 << n, sz = n * all;
  LV d(sz, LLONG_MAX);
  V used(sz);
  d[0] = 0;
  for (int it = 0; it < sz; ++it) {
    int s = -1;
    for (int i = 0; i < sz; ++i) {
      if (!used[i] && d[i] != LLONG_MAX && (s < 0 || d[i] < d[s])) {
        s = i;
      }
    }
    if (s < 0) {
      break;
    }
    used[s] = 1;
    int t = s / all, m = s % all;
    if (m == all - 1) {
      return d[s];
    }
    auto relax = [&](int j, L w) { d[j] = std::min(d[j], d[s] + w); };
    relax((t + 1) % n * all + m, fee);
    for (int i = 0; i < n; ++i) {
      relax(t * all + (m | (1 << ((i + t) % n))), p[i]);
    }
  }
  std::abort();
}
int main() {
  std::mt19937 rnd(19690027);
  long long checks = 0;
  for (int n = 1; n <= 6; ++n) {
    auto w = words(n, 3, -1);
    for (int t = 0; t < 320; ++t) {
      int k = int(rnd() % n) + 1;
      V lo(n, -1), hi(n, 1);
      for (int i = 0; i < n; ++i) {
        lo[i] += rnd() % 2;
        hi[i] -= rnd() % 2;
      }
      auto s = windows(w[rnd() % w.size()], k);
      if (t & 1) {
        s[rnd() % n] += 1;
      }
      auto got = cyclic_window_sum_preimage(s, k, lo, hi);
      bool yes = false;
      for (auto &x : w) {
        if (bounds(x, lo, hi) && windows(x, k) == s) {
          yes = true;
          break;
        }
      }
      assert(bool(got) == yes);
      if (got) {
        assert(bounds(*got, lo, hi) && windows(*got, k) == s);
      }
      ++checks;
      std::vector<AdjacentExtremumObservation> o;
      auto y = w[rnd() % w.size()];
      for (int i = 0; i + 1 < n; ++i) {
        bool mx = rnd() % 2;
        o.push_back({mx ? std::max(y[i], y[i + 1]) : std::min(y[i], y[i + 1]), mx});
      }
      if (n > 1 && (t & 1)) {
        ++o[rnd() % (n - 1)].value;
      }
      auto z = adjacent_extremum_preimage(o, lo, hi);
      yes = false;
      for (auto &x : w) {
        if (bounds(x, lo, hi) && observed(x, o)) {
          yes = true;
          break;
        }
      }
      assert(bool(z) == yes);
      if (z) {
        assert(bounds(*z, lo, hi) && observed(*z, o));
      }
      ++checks;
      int b = rnd() % 3;
      V price(n);
      for (int &v : price) {
        v = rnd() % 4;
      }
      auto lr = weighted_lipschitz_replacements(y, price, b);
      L best = LLONG_MAX;
      for (auto &x : w) {
        if (lip(x, b)) {
          best = std::min(best, edits(y, x, price));
        }
      }
      assert(lr.cost == best && lip(lr.values, b) && edits(y, lr.values, price) == best);
      ++checks;
    }
    for (auto &a : w) {
      auto e = erase_value_max_subarray(a);
      L v = sub(a);
      for (int x : a) {
        V b = a;
        b.erase(std::remove(b.begin(), b.end(), x), b.end());
        v = std::max(v, sub(b));
      }
      assert(e && e->sum == v);
      V b = a;
      if (e->erased) {
        b.erase(std::remove(b.begin(), b.end(), *e->erased), b.end());
      }
      assert(sub(b) == v);
      ++checks;
      for (int x = -2; x <= 2; ++x) {
        auto r = one_edit_balanced_cuts(a, x);
        int m = cuts(a);
        for (int i = 0; i < n; ++i) {
          V b = a;
          b[i] = x;
          m = std::max(m, cuts(b));
        }
        V f = a;
        if (r.position) {
          f[*r.position] = x;
        }
        assert(r.cuts == m && cuts(f) == m);
        ++checks;
      }
      if (n <= 5) {
        for (int k = 0; k <= std::min(n, 3); ++k) {
          assert(budget_neighbor_copy_minimum(a, k) == copied(a, k));
          ++checks;
        }
      }
    }
    for (int t = 0; t < 130; ++t) {
      V p(n);
      for (int &v : p) {
        v = 1 + rnd() % 16;
      }
      int k = rnd() % (n + 1);
      auto x = one_time_doubling_gcd_window(p, k);
      assert(x.score == gcdscore(p, k));
      int s = 40;
      for (int i = x.left; i < x.right; ++i) {
        s = std::min(s, std::countr_zero(unsigned(p[i])));
      }
      int edits = 0;
      L g = 0;
      for (int i = x.left; i < x.right; ++i) {
        bool twice = x.doubled && std::countr_zero(unsigned(p[i])) == s;
        edits += twice;
        g = std::gcd(g, L(p[i]) * (1 + twice));
      }
      assert(edits <= k && g * (x.right - x.left) == x.score);
      ++checks;
      if (n <= 5) {
        int fee = rnd() % 7;
        auto z = cyclic_purchase_rotations(p, fee);
        assert(z.cost == buy(p, fee));
        ++checks;
      }
    }
  }
  assert(cyclic_window_sum_preimage({L(INT_MAX) * 3, L(INT_MAX) * 3, L(INT_MAX) * 3}, 3,
                                    V(3, INT_MAX), V(3, INT_MAX)) == V(3, INT_MAX));
  assert(!cyclic_window_sum_preimage({LLONG_MAX, LLONG_MIN}, 1, {INT_MIN, INT_MIN},
                                     {INT_MAX, INT_MAX}));
  assert(weighted_lipschitz_replacements({INT_MIN, INT_MAX}, {INT_MAX, INT_MAX}, INT_MAX).cost ==
         INT_MAX);
  assert(erase_value_max_subarray({INT_MIN})->sum == INT_MIN && !erase_value_max_subarray({}));
  assert(one_time_doubling_gcd_window({INT_MAX, INT_MAX}, 2).score == 4LL * INT_MAX);
  assert(cyclic_purchase_rotations({}, 0).cost == 0);
  // Official public examples, evaluated by the same public library functions.
  assert(budget_neighbor_copy_minimum({3, 1, 2}, 1) == 4 &&
         budget_neighbor_copy_minimum({5}, 3) == 5);
  assert(budget_neighbor_copy_minimum({2, 2, 1, 3}, 2) == 5 &&
         budget_neighbor_copy_minimum({4, 1, 2, 2, 4, 3}, 3) == 10);
  assert(erase_value_max_subarray({-3, 2, -2, -1, 3, -2, 3})->sum == 7 &&
         erase_value_max_subarray({1, 2, 3, 4})->sum == 10);
  assert(one_edit_balanced_cuts({2, -1, 2}, 3).cuts == 1 &&
         one_edit_balanced_cuts({0, 0, 0}, 1).cuts == 2);
  assert(
      one_edit_balanced_cuts({22, 4, -25, -20, -15, 15, -16, 7, 19, -10, 0, -13, -14}, -33).cuts ==
      4);
  assert(one_time_doubling_gcd_window({2, 4}, 1).score == 8 &&
         one_time_doubling_gcd_window({3, 5, 7}, 2).score == 14 &&
         one_time_doubling_gcd_window({5, 5, 5}, 1).score == 15);
  assert(cyclic_purchase_rotations({20, 1, 15}, 5).cost == 13 &&
         cyclic_purchase_rotations({1, 2, 3}, 4).cost == 6);
  std::cout << checks << " oracle comparisons; 14 official examples passed\n";
}

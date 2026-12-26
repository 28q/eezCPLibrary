#include "daily/algorithm/CommonSumCoarsening.hpp"
#include "daily/algorithm/LongestRunRemovalTrace.hpp"
#include "daily/algorithm/OppositeMonotoneColoring.hpp"
#include "daily/algorithm/UnequalNeighborRaiseCosts.hpp"
#include "daily/algorithm/NeighborSupportedPeakFillCount.hpp"
#include "daily/algorithm/LimitedWinterModeChanges.hpp"
#include "daily/algorithm/FibonacciArgumentRangeShifts.hpp"
#include "daily/algorithm/OptimalRankedSubsequenceQueries.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint64_t;
using E = std::pair<int, int>;
static std::set<V> coarse(const V &a) {
  if (a.empty()) {
    return {V{}};
  }
  int n = (int)a.size();
  std::set<V> s;
  for (int m = 0; m < (1 << (n - 1)); ++m) {
    V out;
    int sum = 0;
    for (int i = 0; i < n; ++i) {
      sum += a[i];
      if (i + 1 == n || (m >> i & 1)) {
        out.push_back(sum);
        sum = 0;
      }
    }
    s.insert(out);
  }
  return s;
}
static bool coloring(const V &a, const V &c) {
  L up = LLONG_MIN, down = LLONG_MAX;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (!c[i]) {
      if (up >= a[i]) {
        return false;
      }
      up = a[i];
    } else {
      if (down <= a[i]) {
        return false;
      }
      down = a[i];
    }
  }
  return true;
}
static int peak(const std::vector<std::optional<int>> &a, int v) {
  V w;
  int count = 0;
  auto f = [&](auto &&self) -> void {
    if (w.size() == a.size()) {
      for (int i = 0; i < (int)w.size(); ++i) {
        if (!(i > 0 && w[i - 1] >= w[i]) && !(i + 1 < (int)w.size() && w[i + 1] >= w[i])) {
          return;
        }
      }
      ++count;
      return;
    }
    for (int x = 0; x < v; ++x) {
      if (!a[w.size()] || *a[w.size()] == x) {
        w.push_back(x);
        self(self);
        w.pop_back();
      }
    }
  };
  f(f);
  return count;
}
static L raises(const V &a, const V &price) {
  if (a.empty()) {
    return 0;
  }
  L best = LLONG_MAX;
  auto f = [&](auto &&self, int i, L prev, L cost) -> void {
    if (cost >= best) {
      return;
    }
    if (i == (int)a.size()) {
      best = cost;
      return;
    }
    for (int t = 0; t <= 4; ++t) {
      L h = L(a[i]) + t;
      if (prev != h) {
        self(self, i + 1, h, cost + L(t) * price[i]);
      }
    }
  };
  f(f, 0, LLONG_MIN, 0);
  return best;
}
static int fib(int t, int mod) {
  int f = 0, g = 1 % mod;
  for (int i = 0; i < t; ++i) {
    int h = (int)((L(f) + g) % mod);
    f = g;
    g = h;
  }
  return f;
}
int main() {
  std::mt19937 gen(180921);
  int cnt = 0;
  for (int it = 0; it < 420; ++it) {
    int n = gen() % 9, m = gen() % 8;
    V a(n), b(m);
    for (int &x : a) {
      x = gen() % 4;
    }
    for (int &x : b) {
      x = gen() % 4;
    }
    auto ca = coarse(a), cb = coarse(b);
    int size = -1;
    for (const auto &x : ca) {
      if (cb.count(x)) {
        size = std::max(size, (int)x.size());
      }
    }
    auto cm = common_sum_coarsening(a, b);
    assert(bool(cm) == (size >= 0));
    if (cm) {
      assert((int)cm->values.size() == size && ca.count(V(cm->values.begin(), cm->values.end())) &&
             cb.count(V(cm->values.begin(), cm->values.end())));
      auto replay = [&](const V &v, const V &ends) {
        int l = 0, i = 0;
        for (int r : ends) {
          assert(l < r && r <= (int)v.size() &&
                 std::accumulate(v.begin() + l, v.begin() + r, L(0)) == cm->values[i++]);
          l = r;
        }
        assert(l == (int)v.size());
      };
      replay(a, cm->ends_a);
      replay(b, cm->ends_b);
    }
    ++cnt;
    auto tr = longest_run_removal_trace(a);
    std::vector<E> live;
    for (int j = 0; j < n; ++j) {
      live.emplace_back(a[j], j);
    }
    for (auto op : tr) {
      int l = 0, sz = 0;
      for (int i = 0; i < (int)live.size();) {
        int j = i + 1;
        while (j < (int)live.size() && live[j].first == live[i].first) {
          ++j;
        }
        if (j - i > sz) {
          sz = j - i;
          l = i;
        }
        i = j;
      }
      assert(sz == op.count && op.first == live[l].second && op.value == live[l].first);
      live.erase(live.begin() + l, live.begin() + l + sz);
    }
    assert(live.empty());
    ++cnt;
    bool colorable = false;
    for (int mask = 0; mask < (1 << n); ++mask) {
      V c(n);
      for (int i = 0; i < n; ++i) {
        c[i] = mask >> i & 1;
      }
      colorable |= coloring(a, c);
    }
    auto c = opposite_monotone_coloring(a);
    assert(bool(c) == colorable);
    if (c) {
      assert(coloring(a, *c));
    }
    ++cnt;
    V prices(n);
    for (int &x : prices) {
      x = gen() % 8;
    }
    auto p = unequal_neighbor_raise_costs(a, prices);
    L val = 0;
    for (int i = 0; i < n; ++i) {
      assert(p.add[i] >= 0 && p.add[i] <= 2);
      if (i) {
        assert(a[i] + p.add[i] != a[i - 1] + p.add[i - 1]);
      }
      val += L(prices[i]) * p.add[i];
    }
    assert(val == p.cost && val == raises(a, prices));
    ++cnt;
    int v = gen() % 4 + 1, mod = 1 + gen() % 9;
    std::vector<std::optional<int>> na(n);
    for (auto &x : na) {
      if (gen() % 2) {
        x = gen() % v;
      }
    }
    assert(neighbor_supported_peak_fill_count(na, v, mod) == peak(na, v) % mod);
    ++cnt;
    V temp(n);
    for (auto &x : temp) {
      x = int(gen() % 5) - 2;
    }
    for (int k = 0; k <= n; ++k) {
      int mincost = INT_MAX;
      for (int mask = 0; mask < (1 << n); ++mask) {
        if (std::popcount((unsigned)mask) <= k) {
          bool ok = true, old = false;
          int cost = 0;
          for (int j = 0; j < n; ++j) {
            bool snowy = mask >> j & 1;
            ok &= snowy || temp[j] >= 0;
            cost += snowy != old;
            old = snowy;
          }
          if (ok) {
            mincost = std::min(mincost, cost);
          }
        }
      }
      auto ti = limited_winter_mode_changes(temp, k);
      assert(bool(ti) == (mincost != INT_MAX));
      if (ti) {
        int cost = 0, used = 0;
        bool prev = false;
        for (int j = 0; j < n; ++j) {
          bool s = ti->winter[j];
          assert(s || temp[j] >= 0);
          cost += s != prev;
          used += s;
          prev = s;
        }
        assert(cost == mincost && ti->changes == cost && used <= k);
      }
      ++cnt;
    }
    int mm = (it % 6 == 0 ? INT_MAX : mod);
    std::vector<U> ex(a.begin(), a.end());
    FibonacciArgumentRangeShifts ff(ex, mm);
    V literal = a;
    for (int t = 0; t < 9; ++t) {
      int l = gen() % (n + 1), r = gen() % (n + 1), d = gen() % 7;
      if (l > r) {
        std::swap(l, r);
      }
      ff.shift(l, r, d);
      for (int j = l; j < r; ++j) {
        literal[j] += d;
      }
      for (int i = 0; i <= n; ++i) {
        int k = i + gen() % (n - i + 1), s = 0;
        for (int j = i; j < k; ++j) {
          s = (int)((L(s) + fib(literal[j], mm)) % mm);
        }
        assert(ff.sum(i, k) == s);
        ++cnt;
      }
    }
    std::vector<E> qs;
    for (int k = 1; k <= n; ++k) {
      for (int pos = 0; pos < k; ++pos) {
        qs.emplace_back(k, pos);
      }
    }
    std::shuffle(qs.begin(), qs.end(), gen);
    auto out = optimal_ranked_subsequence_queries(a, qs);
    for (int q = 0; q < (int)qs.size(); ++q) {
      auto [k, pos] = qs[q];
      L best = LLONG_MIN;
      V bestseq, idx;
      for (int mask = 0; mask < (1 << n); ++mask) {
        if (std::popcount((unsigned)mask) == k) {
          V seq, which;
          L sum = 0;
          for (int i = 0; i < n; ++i) {
            if (mask >> i & 1) {
              which.push_back(i);
              seq.push_back(a[i]);
              sum += a[i];
            }
          }
          if (sum > best || (sum == best && std::pair(seq, which) < std::pair(bestseq, idx))) {
            best = sum;
            bestseq = std::move(seq);
            idx = std::move(which);
          }
        }
      }
      assert(out[q] == E(idx[pos], bestseq[pos]));
      ++cnt;
    }
  }
  assert(common_sum_coarsening({11, 2, 3, 5, 7}, {11, 7, 3, 7})->values.size() == 3);
  assert(!common_sum_coarsening({1, 2}, {100}));
  assert(common_sum_coarsening({1, 2, 3}, {1, 2, 3})->values.size() == 3);
  cnt += 3;
  assert(longest_run_removal_trace({2, 5, 5, 2}).size() == 2);
  assert(longest_run_removal_trace({6, 3, 4, 1, 5}).size() == 5);
  assert(longest_run_removal_trace({4, 4, 4, 2, 2, 100, 100, 100}).size() == 3);
  assert(longest_run_removal_trace({10, 10, 50, 10, 50, 50}).size() == 4);
  cnt += 4;
  assert(opposite_monotone_coloring({5, 1, 3, 6, 8, 2, 9, 0, 10}));
  assert(!opposite_monotone_coloring({1, 2, 4, 0, 2}));
  cnt += 2;
  assert(neighbor_supported_peak_fill_count({0, std::nullopt, 1}, 200, 998244353) == 1);
  assert(neighbor_supported_peak_fill_count({std::nullopt, std::nullopt}, 200, 998244353) == 200);
  cnt += 2;
  assert(limited_winter_mode_changes({-5, 20, -3, 0}, 3)->changes == 2);
  assert(limited_winter_mode_changes({-5, 20, -3, 0}, 2)->changes == 4);
  assert(limited_winter_mode_changes({2, -5, 1, 3, 0, 0, -4, -3, 1, 0}, 6)->changes == 3);
  cnt += 3;
  FibonacciArgumentRangeShifts official({1, 1, 2, 1, 1}, 1000000007);
  assert(official.sum(0, 5) == 5);
  official.shift(1, 4, 2);
  assert(official.sum(1, 4) == 7 && official.sum(0, 5) == 9);
  ++cnt;
  FibonacciArgumentRangeShifts huge({UINT64_MAX - 1}, 2);
  assert(huge.sum(0, 1) == 1);
  huge.shift(0, 1, 2);
  assert(huge.sum(0, 1) == 1);
  huge.shift(0, 1, UINT64_MAX - 1);
  assert(huge.sum(0, 1) == 0);
  ++cnt;
  std::cout << cnt << " range edit 18 oracle comparisons passed\n";
}

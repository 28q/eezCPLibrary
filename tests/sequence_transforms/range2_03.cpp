#include "daily/algorithm/OrderedRadiusAttackPlan.hpp"
#include "daily/algorithm/RoundedSleepSchedule.hpp"
#include "daily/algorithm/ConsecutiveSpellDemands.hpp"
#include "daily/algorithm/BoundedCarpetCoverage.hpp"
#include "daily/algorithm/ValidSumSplitTree.hpp"
#include "daily/algorithm/AlternatingSegmentRestarts.hpp"
#include "daily/algorithm/EqualXorBlockPartition.hpp"
#include "daily/algorithm/CapacityExpandingMerge.hpp"
#include "daily/algorithm/MonotoneRightAbsorption.hpp"
#include "daily/algorithm/UnitEditProgression.hpp"
#include "daily/algorithm/DailySnowMelt.hpp"
#include "daily/algorithm/NondecreasingEdgeFilterPreimage.hpp"
#include "daily/algorithm/AverageBarrierDeletions.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using LV = std::vector<L>;
using II = std::pair<int, int>;
static std::vector<V> words(int n, int k, int off = 0) {
  std::vector<V> w(1);
  while (n--) {
    std::vector<V> f;
    for (auto x : w) {
      x.push_back(0);
      for (int j = 0; j < k; ++j) {
        x.back() = off + j;
        f.push_back(x);
      }
    }
    w.swap(f);
  }
  return w;
}
static int cast(const std::vector<II> &a, int r, int d) {
  V hp;
  for (auto v : a) {
    hp.push_back(v.second);
  }
  std::set<V> layer{hp}, seen{hp};
  int count = 0;
  for (;; ++count) {
    std::set<V> f;
    for (auto q : layer) {
      if (std::all_of(q.begin(), q.end(), [](int x) { return x == 0; })) {
        return count;
      }
      for (int x = -3; x <= 8; ++x) {
        V v = q;
        for (int i = 0; i < int(v.size()); ++i) {
          if (std::abs(a[i].first - x) <= r) {
            v[i] = std::max(0, v[i] - d);
          }
        }
        if (seen.insert(v).second) {
          f.insert(v);
        }
      }
    }
    layer.swap(f);
  }
}
static int rest(const V &a, int h, int l, int r) {
  int n = int(a.size()), best = 0;
  for (int m = 0; m < 1 << n; ++m) {
    int t = 0, s = 0;
    for (int i = 0; i < n; ++i) {
      t = (t + a[i] - (m >> i & 1)) % h;
      s += l <= t && t <= r;
    }
    best = std::max(best, s);
  }
  return best;
}
static int spell(const std::vector<II> &a) {
  V demand(8);
  for (auto [t, p] : a) {
    demand[t] = std::max(demand[t], p);
  }
  V dp(9, 1000), nx;
  dp[0] = 0;
  for (int t = 0; t < 8; ++t) {
    nx.assign(9, 1000);
    for (int p = 0; p <= t; ++p) {
      for (int q : {0, 1, p + 1}) {
        if (q >= demand[t]) {
          nx[q] = std::min(nx[q], dp[p] + q);
        }
      }
    }
    dp.swap(nx);
  }
  return *std::min_element(dp.begin(), dp.end());
}
static int carpet(const V &a, int k, int len) {
  int n = int(a.size());
  int low = std::accumulate(a.begin(), a.end(), 0);
  for (int m = 0; m < (1 << n); ++m) {
    if (std::popcount(unsigned(m)) <= k) {
      int score = 0;
      for (int i = 0; i < n; ++i) {
        bool hit = false;
        for (int j = 0; j <= i; ++j) {
          hit |= (m >> j & 1) && i - j < len;
        }
        if (!hit) {
          score += a[i];
        }
      }
      low = std::min(low, score);
    }
  }
  return low;
}
static bool split(const V &a, int t, int l, int r, bool root) {
  if (r - l <= 1) {
    return true;
  }
  if (!root && std::accumulate(a.begin() + l, a.begin() + r, 0) < t) {
    return false;
  }
  for (int i = l + 1; i < r; ++i) {
    if (split(a, t, l, i, false) && split(a, t, i, r, false)) {
      return true;
    }
  }
  return false;
}
static L score(const V &a, int mask) {
  L s = 0;
  int sign = 1;
  for (int i = 0; i < int(a.size()); ++i) {
    if (i == 0 || (mask >> (i - 1) & 1)) {
      sign = 1;
    }
    s += sign * a[i];
    sign = -sign;
  }
  return s;
}
static bool xorcut(const V &a, int mask) {
  V b;
  int v = 0;
  for (int i = 0; i < int(a.size()); ++i) {
    v ^= a[i];
    if (i + 1 == int(a.size()) || (mask >> i & 1)) {
      b.push_back(v);
      v = 0;
    }
  }
  return b.size() >= 2 && std::all_of(b.begin(), b.end(), [&](int x) { return x == b[0]; });
}
static bool mergeable(const V &a, const V &b, int cap, int i = 0, int j = 0) {
  if (i == int(a.size()) && j == int(b.size())) {
    return true;
  }
  return (i < int(a.size()) && a[i] <= cap && mergeable(a, b, cap + (a[i] == 0), i + 1, j)) ||
         (j < int(b.size()) && b[j] <= cap && mergeable(a, b, cap + (b[j] == 0), i, j + 1));
}
static int absorb(const V &a) {
  int best = *std::max_element(a.begin(), a.end());
  for (int i = 1; i < int(a.size()); ++i) {
    if (a[i - 1] <= a[i]) {
      V b = a;
      b[i] += b[i - 1];
      b.erase(b.begin() + i - 1);
      best = std::max(best, absorb(b));
    }
  }
  return best;
}
static bool avg_ok(const V &a, int t, int mask) {
  for (int i = 0; i < int(a.size()); ++i) {
    int s = 0;
    for (int j = i; j < int(a.size()) && !(mask >> j & 1); ++j) {
      s += a[j];
      if (j > i && s < t * (j + 1 - i)) {
        return false;
      }
    }
  }
  return true;
}
int main() {
  long long checks = 0;
  std::mt19937 rng(17872);
  for (int n = 1; n <= 6; ++n) {
    auto w = words(n, 3);
    for (int z = 0; z < 220; ++z) {
      V a = w[rng() % w.size()], b = a;
      int h = 1 + rng() % 6, l = rng() % h, r = l + rng() % (h - l);
      for (auto &x : b) {
        ++x;
      }
      assert(rounded_sleep_schedule(b, h, l, r) == rest(b, h, l, r));
      ++checks;
      int k = rng() % 4, len = 1 + rng() % 4;
      assert(minimum_uncovered_carpet_weight(a, k, len) == carpet(a, k, len));
      ++checks;
      V heat(n);
      for (int &x : heat) {
        x = rng() % 5;
      }
      auto snow = daily_snow_melt(a, heat);
      V piles;
      LV literal;
      for (int i = 0; i < n; ++i) {
        piles.push_back(a[i]);
        int s = 0;
        for (int &x : piles) {
          auto melt = std::min(heat[i], x);
          s += melt;
          x -= melt;
        }
        literal.push_back(s);
      }
      assert(snow == literal);
      ++checks;
      b = w[rng() % w.size()];
      int cap = rng() % 3;
      auto m = capacity_expanding_merge(a, b, cap);
      assert(bool(m) == mergeable(a, b, cap));
      if (m) {
        int i = 0, j = 0;
        for (auto s : *m) {
          int v = 0;
          if (s.from_second) {
            assert(j == s.index);
            v = b[j++];
          } else {
            assert(i == s.index);
            v = a[i++];
          }
          assert(v <= cap);
          cap += v == 0;
        }
        assert(i == n && j == n);
      }
      ++checks;
      auto sig = a;
      for (int &x : sig) {
        --x;
      }
      auto neg = w[rng() % w.size()], pos = w[rng() % w.size()];
      auto u = unit_edit_progression(sig, neg, pos);
      int best = INT_MAX;
      for (auto change : w) {
        V f(n);
        int cost = 0;
        for (int i = 0; i < n; ++i) {
          int d = change[i] - 1;
          f[i] = sig[i] + d;
          cost += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);
        }
        bool ap = true;
        for (int i = 2; i < n; ++i) {
          ap &= f[i] - f[i - 1] == f[1] - f[0];
        }
        if (ap) {
          best = std::min(best, cost);
        }
      }
      assert(bool(u) == (best != INT_MAX));
      if (u) {
        assert(u->cost == best);
        L cost = 0;
        for (int i = 0; i < n; ++i) {
          L d = u->values[i] - sig[i];
          assert(-1 <= d && d <= 1);
          cost += d < 0 ? neg[i] : (d > 0 ? pos[i] : 0);
          if (i >= 2) {
            assert(u->values[i] - u->values[i - 1] == u->values[1] - u->values[0]);
          }
        }
        assert(cost == best);
      }
      ++checks;
    }
    for (auto a : w) {
      for (int t = 0; t <= 3; ++t) {
        auto x = valid_sum_split_tree(a, t);
        assert(bool(x) == split(a, t, 0, n, true));
        if (x) {
          std::set<II> blocks{{0, n}};
          for (auto [l, m, r] : *x) {
            assert(blocks.erase({l, r}) == 1 && l < m && m < r);
            assert(m - l == 1 || std::accumulate(a.begin() + l, a.begin() + m, 0) >= t);
            assert(r - m == 1 || std::accumulate(a.begin() + m, a.begin() + r, 0) >= t);
            blocks.emplace(l, m);
            blocks.emplace(m, r);
          }
          assert(int(blocks.size()) == n);
        }
        ++checks;
      }
      auto ar = a;
      for (int &x : ar) {
        --x;
      }
      L best = LLONG_MIN;
      bool valid = false;
      for (int m = 0; m < 1 << (n - 1); ++m) {
        best = std::max(best, score(ar, m));
        valid |= xorcut(a, m);
      }
      assert(alternating_segment_restarts(ar) == best);
      ++checks;
      std::vector<std::uint32_t> ua(a.begin(), a.end());
      auto xp = equal_xor_block_partition(ua);
      assert(bool(xp) == valid);
      if (xp) {
        int mask = 0;
        for (int r : *xp) {
          if (r < n) {
            mask |= 1 << (r - 1);
          }
        }
        assert(xorcut(a, mask));
      }
      ++checks;
      auto ab = monotone_right_absorption(a);
      assert(ab.value == absorb(a));
      L v = a[ab.right - 1];
      for (int i = ab.right - 2; i >= ab.left; --i) {
        assert(a[i] <= v);
        v += a[i];
      }
      assert(ab.value == v);
      ++checks;
      for (int t = 0; t <= 2; ++t) {
        auto ix = average_barrier_deletions(a, t);
        int bestdel = n;
        for (int m = 0; m < 1 << n; ++m) {
          if (avg_ok(a, t, m)) {
            bestdel = std::min(bestdel, std::popcount(unsigned(m)));
          }
        }
        int mask = 0;
        for (auto i : ix) {
          mask |= 1 << i;
        }
        assert(avg_ok(a, t, mask) && int(ix.size()) == bestdel);
        ++checks;
      }
    }
  }
  // Independent minimum length table by emitting the filter on every short source.
  std::map<V, int> first;
  for (int n = 0; n <= 8; ++n) {
    for (auto a : words(n, 3)) {
      V y;
      for (int i = 0; i < n; ++i) {
        if (!i || a[i] >= a[i - 1]) {
          y.push_back(a[i]);
        }
      }
      first.emplace(y, n);
    }
  }
  for (auto [y, n] : first) {
    auto a = nondecreasing_edge_filter_preimage(y);
    V seen;
    for (int i = 0; i < int(a.size()); ++i) {
      if (i == 0 || a[i] >= a[i - 1]) {
        seen.push_back(a[i]);
      }
    }
    assert(seen == y && int(a.size()) == n);
    ++checks;
  }
  for (int i = 0; i < 500; ++i) {
    std::vector<II> a;
    for (int j = 0; j < 4; ++j) {
      a.emplace_back(int(rng() % 6), int(rng() % 5));
    }
    int rad = rng() % 3, d = 1 + rng() % 3;
    auto x = ordered_radius_attack_plan(a, rad, d);
    assert(x.attacks == cast(a, rad, d));
    for (auto [pt, hp] : a) {
      L dam = 0;
      for (auto [c, b] : x.batches) {
        if (std::llabs(c - pt) <= rad) {
          dam += b * d;
        }
      }
      assert(dam >= hp);
    }
    ++checks;
    a.clear();
    for (int j = 0; j < 6; ++j) {
      int t = rng() % 8;
      a.emplace_back(t, int(rng() % (t + 2)));
    }
    auto s = consecutive_spell_demands(a);
    assert(s.mana == spell(a));
    ++checks;
  }
  const std::vector<int> huge{INT_MAX, INT_MAX};
  assert(minimum_uncovered_carpet_weight(huge, 0, 1) == 2LL * INT_MAX);
  assert(ordered_radius_attack_plan({{INT_MAX, INT_MAX}}, INT_MAX, 1).batches[0].first ==
         2LL * INT_MAX);
  assert(daily_snow_melt({INT_MAX, INT_MAX}, {0, INT_MAX}) == LV({0, 2LL * INT_MAX}));
  std::cout << checks << " range edit 03 oracle comparisons passed\n";
}

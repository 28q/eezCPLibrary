#include "daily/algorithm/BandedFenceConstruction.hpp"
#include "daily/algorithm/MedianOverwriteConsensus.hpp"
#include "daily/algorithm/TwoTrackRisePartition.hpp"
#include "daily/algorithm/PrefixSolventRetention.hpp"
#include "daily/algorithm/IntervalPreferenceResets.hpp"
#include "daily/algorithm/RangeDigitSumRewrites.hpp"
#include "daily/algorithm/ReflectedHousePainting.hpp"
#include "daily/algorithm/EqualOrRunTiling.hpp"
#include "daily/algorithm/ActivationBouquetPacking.hpp"
#include "daily/algorithm/CheapestNeighborMarks.hpp"
#include "daily/algorithm/BreakoutLogRepairs.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <cstdlib>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <string>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using P = std::pair<int, int>;
using II = std::vector<P>;
static std::vector<V> words(int n, int alph, int offset = 0) {
  std::vector<V> w(1);
  while (n--) {
    std::vector<V> v;
    for (auto a : w) {
      a.push_back(0);
      for (int i = 0; i < alph; ++i) {
        a.back() = i + offset;
        v.push_back(a);
      }
    }
    w.swap(v);
  }
  return w;
}
static bool fence(const V &x, const V &l, const V &h, const V &e) {
  for (int i = 0; i < (int)x.size(); ++i) {
    if (x[i] < l[i] || x[i] > h[i]) {
      return false;
    }
    if (i && std::abs(x[i] - x[i - 1]) > e[i - 1]) {
      return false;
    }
  }
  return true;
}
static std::set<int> consensus(const V &src) {
  std::set<V> seen{src};
  std::vector<V> active{src};
  std::set<int> result;
  while (!active.empty()) {
    V a = active.back();
    active.pop_back();
    if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a.front(); })) {
      result.insert(a[0]);
    }
    for (int i = 0; i < (int)a.size(); ++i) {
      V w;
      for (int j = i; j < (int)a.size(); ++j) {
        w.push_back(a[j]);
        V s = w;
        std::sort(s.begin(), s.end());
        V x = a;
        std::fill(x.begin() + i, x.begin() + j + 1, s[(s.size() - 1) / 2]);
        if (seen.insert(x).second) {
          active.push_back(x);
        }
      }
    }
  }
  return result;
}
static int rises(const V &a, const V &tracks) {
  int cost = 0;
  L last[]{LLONG_MAX, LLONG_MAX};
  for (int i = 0; i < (int)a.size(); ++i) {
    int s = tracks[i];
    assert(s == 0 || s == 1);
    cost += last[s] < a[i];
    last[s] = a[i];
  }
  return cost;
}
static int solvent(const V &a, int b, int m) {
  int count = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (m >> i & 1) {
      if ((b += a[i]) < 0) {
        return -1;
      }
      ++count;
    }
  }
  return count;
}
static int preference(const V &x, const II &bands) {
  int count = 0;
  for (int i = 0; i < (int)x.size(); ++i) {
    if (x[i] < bands[i].first || x[i] > bands[i].second) {
      return INT_MAX;
    }
    count += !i || x[i - 1] != x[i];
  }
  return count;
}
static bool tiling(const V &a, int i = 0) {
  if (i == (int)a.size()) {
    return true;
  }
  if (i + 1 < (int)a.size() && a[i] == a[i + 1] && tiling(a, i + 2)) {
    return true;
  }
  if (i + 2 < (int)a.size() &&
      ((a[i] == a[i + 1] && a[i] == a[i + 2]) || (a[i + 1] == a[i] + 1 && a[i + 2] == a[i] + 2)) &&
      tiling(a, i + 3)) {
    return true;
  }
  return false;
}
static bool bouquet(const V &days, int m, int k, int cutoff, int i = 0) {
  if (!m) {
    return true;
  }
  for (; i + k <= (int)days.size(); ++i) {
    if (*std::max_element(days.begin() + i, days.begin() + i + k) <= cutoff &&
        bouquet(days, m - 1, k, cutoff, i + k)) {
      return true;
    }
  }
  return false;
}
static std::vector<int> marked(const V &a) {
  V b(a.size()), out;
  while (true) {
    int x = -1;
    for (int i = 0; i < (int)a.size(); ++i) {
      if (!b[i] && (x < 0 || a[i] < a[x])) {
        x = i;
      }
    }
    if (x < 0) {
      return out;
    }
    out.push_back(x);
    for (int i = std::max(0, x - 1); i <= std::min(x + 1, (int)a.size() - 1); ++i) {
      b[i] = 1;
    }
  }
}
int main() {
  std::mt19937 rng(270004);
  int checks = 0;
  for (int n = 1; n <= 6; ++n) {
    const auto small = words(n, 3, -1), flags = words(n, 2);
    V d(n);
    for (auto &a : small) {
      auto q = consensus(a);
      for (int t = -2; t <= 2; ++t) {
        assert(median_overwrite_consensus(a, t) == (q.count(t) > 0));
        ++checks;
      }
      auto out = two_track_rise_partition(a);
      int best = INT_MAX;
      for (auto &f : flags) {
        best = std::min(best, rises(a, f));
      }
      assert(out.rises == best && rises(a, out.track) == best);
      ++checks;
      for (int b = 0; b < 3; ++b) {
        auto p = prefix_solvent_retention(a, b);
        int v = 0;
        for (int m = 0; m < 1 << n; ++m) {
          v = std::max(v, solvent(a, b, m));
        }
        int mask = 0;
        for (auto i : p) {
          assert(!(mask >> i & 1));
          mask |= 1 << i;
        }
        assert(static_cast<int>(p.size()) == v && solvent(a, b, mask) == v &&
               std::is_sorted(p.begin(), p.end()));
        ++checks;
      }
      auto tile = equal_or_run_tiling(a);
      assert(bool(tile) == tiling(a));
      if (tile) {
        int l = 0;
        for (int r : *tile) {
          assert(l < r && r <= n && (r - l == 2 || r - l == 3));
          V s(a.begin() + l, a.begin() + r);
          assert(tiling(s));
          l = r;
        }
        assert(l == n);
      }
      ++checks;
      auto seq = cheapest_neighbor_marks(a);
      assert(seq.picked == marked(a));
      L score = 0;
      for (int i : seq.picked) {
        score += a[i];
      }
      assert(seq.score == score);
      ++checks;
    }
    for (int rep = 0; rep < 70; ++rep) {
      V l(n), h(n), g(n - 1);
      II bands(n);
      for (int i = 0; i < n; ++i) {
        int x = (int)(rng() % 3) - 1, y = (int)(rng() % 3) - 1;
        l[i] = std::min(x, y);
        h[i] = std::max(x, y);
        bands[i] = {l[i], h[i]};
        if (i) {
          g[i - 1] = rng() % 3;
        }
      }
      bool ok = false;
      int blocks = INT_MAX;
      for (auto &a : small) {
        ok |= fence(a, l, h, g);
        blocks = std::min(blocks, preference(a, bands));
      }
      auto f = banded_fence_construction(l, h, g);
      assert(bool(f) == ok && (!f || fence(*f, l, h, g)));
      ++checks;
      auto b = interval_preference_resets(bands);
      int start = 0;
      V settings(n);
      for (auto x : b) {
        assert(start < x.end && x.end <= n);
        std::fill(settings.begin() + start, settings.begin() + x.end, x.value);
        start = x.end;
      }
      assert(start == n && (int)b.size() == blocks && preference(settings, bands) == blocks);
      ++checks;
      V a(n);
      for (int &x : a) {
        x = int(rng() & INT_MAX);
      }
      RangeDigitSumRewrites digit(a);
      for (int q = 0; q < 12; ++q) {
        int l = rng() % (n + 1), r = rng() % (n + 1);
        if (l > r) {
          std::swap(l, r);
        }
        int changed = 0;
        for (int i = l; i < r; ++i) {
          int y = 0;
          for (char c : std::to_string(a[i])) {
            y += c - '0';
          }
          changed += y != a[i];
          a[i] = y;
        }
        assert(digit.apply(l, r) == changed);
        for (int i = 0; i < n; ++i) {
          assert(digit.at(i) == a[i]);
        }
        ++checks;
      }
      for (int &v : a) {
        v = rng() % 6;
      }
      int m = rng() % (n + 2), k = 1 + rng() % (n + 1);
      auto flowers = activation_bouquet_packing(a, m, k);
      int day = 0;
      while (day <= 5 && !bouquet(a, m, k, day)) {
        ++day;
      }
      assert(bool(flowers) == (day <= 5));
      if (flowers) {
        assert(flowers->day == day && (int)flowers->starts.size() == m);
        int r = 0;
        for (int s : flowers->starts) {
          assert(s >= r && s + k <= n &&
                 *std::max_element(a.begin() + s, a.begin() + s + k) <= day);
          r = s + k;
        }
      }
      ++checks;
      for (int &v : a) {
        v = (int)(rng() % (n + 2)) - 1;
      }
      auto fixes = breakout_log_repairs(a);
      V minfix(n + 1, -1);
      for (int mask = 1; mask < 1 << n; mask += 2) {
        int age = -1, cost = 0, k = std::popcount((unsigned)mask);
        for (int i = 0; i < n; ++i) {
          age = (mask >> i & 1) ? 0 : age + 1;
          cost += a[i] != -1 && a[i] != age;
        }
        if (minfix[k] < 0 || cost < minfix[k]) {
          minfix[k] = cost;
        }
      }
      assert(fixes == minfix);
      ++checks;
      if (n % 2 == 0) {
        std::vector<std::array<int, 3>> col(n);
        for (auto &row : col) {
          for (int &x : row) {
            x = (int)(rng() % 15) - 7;
          }
        }
        L value = LLONG_MAX;
        for (auto w : small) {
          L cost = 0;
          bool good = true;
          for (int i = 0; i < n; ++i) {
            good &= (!i || w[i] != w[i - 1]) && w[i] != w[n - 1 - i];
            cost += col[i][w[i] + 1];
          }
          if (good) {
            value = std::min(value, cost);
          }
        }
        assert(reflected_house_painting(col) == value);
        ++checks;
      }
    }
  }
  // Official statements: USACO Taming the Herd (Gold), LC3429, 2369, 1482, 2593.
  assert(breakout_log_repairs({1, 1, 2, 0, 0, 1}) == V({-1, 4, 2, 1, 2, 3, 4}));
  assert(reflected_house_painting({{3, 5, 7}, {6, 2, 9}, {4, 8, 1}, {7, 3, 5}}) == 9);
  assert(equal_or_run_tiling({4, 4, 4, 5, 6}).has_value() && !equal_or_run_tiling({1, 1, 1, 2}));
  assert(activation_bouquet_packing({1, 10, 3, 10, 2}, 3, 1)->day == 3 &&
         !activation_bouquet_packing({1, 10, 3, 10, 2}, 3, 2));
  assert(cheapest_neighbor_marks({2, 1, 3, 4, 5, 2}).score == 7);
  assert(median_overwrite_consensus({}, 5) && reflected_house_painting({}) == 0 &&
         breakout_log_repairs({}) == V({0}));
  RangeDigitSumRewrites z({INT_MAX, 0});
  assert(z.apply(0, 2) == 1 && z.at(0) == 46);
  assert(!banded_fence_construction({INT_MIN, INT_MAX}, {INT_MIN, INT_MAX}, {INT_MAX}));
  assert(prefix_solvent_retention({INT_MIN, INT_MAX, 0}, INT_MAX) == V({1, 2}));
  std::cout << checks << " range edit 04 oracle comparisons passed\n";
}

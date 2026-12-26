#include "daily/algorithm/TwoSubsequenceRunExtremes.hpp"
#include "daily/algorithm/OneSwapPairDrain.hpp"
#include "daily/algorithm/OccurrenceSpanPartition.hpp"
#include "daily/algorithm/NarrowWeightIntervalCover.hpp"
#include "daily/algorithm/LexMaximumMexCut.hpp"
#include "daily/algorithm/AlternatingWaterEqualization.hpp"
#include "daily/algorithm/OrderedTwoSidedQuotaGuests.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using P = std::pair<int, int>;
using I = std::int64_t;
static bool drain(V a) {
  std::set<V> seen;
  auto rec = [&](auto &&self, const V &v) -> bool {
    if (!seen.insert(v).second) {
      return false;
    }
    if (std::all_of(v.begin(), v.end(), [](int x) { return !x; })) {
      return true;
    }
    for (int i = 1; i < (int)v.size(); ++i) {
      if (v[i - 1] && v[i]) {
        auto w = v;
        --w[i];
        --w[i - 1];
        if (self(self, w)) {
          return true;
        }
      }
    }
    return false;
  };
  return rec(rec, a);
}
static int water(const V &a) {
  if (a.empty()) {
    return 0;
  }
  std::set<V> now{a};
  int max = *std::max_element(a.begin(), a.end());
  for (int d = 0;; ++d) {
    for (auto &v : now) {
      if (std::all_of(v.begin(), v.end(), [&](int x) { return x == v[0]; })) {
        return d;
      }
    }
    auto next = now;
    for (auto v : now) {
      for (int i = 0; i < (int)v.size(); ++i) {
        auto w = v;
        w[i] += d % 2 + 1;
        if (w[i] <= max + 2) {
          next.insert(w);
        }
      }
    }
    now.swap(next);
  }
}
static bool cover_ok(const std::vector<WeightedCoverSegment> &a, int d, int mask) {
  V c(d);
  for (int i = 0; i < (int)a.size(); ++i) {
    if (mask >> i & 1) {
      for (int j = a[i].l; j < a[i].r; ++j) {
        c[j] = 1;
      }
    }
  }
  return std::all_of(c.begin(), c.end(), [](int x) { return x; });
}
int main() {
  std::mt19937 rng(6112);
  int checks = 0;
  for (int t = 0; t < 1200; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 5) - 1;
    }
    auto ex = two_subsequence_run_extremes(a);
    int best = n, worst = 0;
    for (int m = 0; m < (1 << n); ++m) {
      int last[]{1000, 1000}, s = 0;
      for (int i = 0; i < n; ++i) {
        int j = m >> i & 1;
        s += last[j] != a[i];
        last[j] = a[i];
      }
      best = std::min(best, s);
      worst = std::max(worst, s);
    }
    assert((ex == P{best, worst}));
    ++checks;
    auto mex = lex_maximum_mex_cut(a);
    V lex;
    for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {
      V v;
      std::set<int> chunk;
      for (int i = 0; i < n; ++i) {
        chunk.insert(a[i]);
        if (i + 1 == n || (mask >> i & 1)) {
          int z = 0;
          while (chunk.count(z)) {
            ++z;
          }
          v.push_back(z);
          chunk.clear();
        }
      }
      lex = std::max(lex, v);
    }
    assert(mex.values == lex && mex.ends.size() == lex.size());
    int last_end = 0;
    for (int j = 0; j < (int)lex.size(); ++j) {
      int e = mex.ends[j];
      assert(e > last_end && e <= n);
      std::set<int> chunk(a.begin() + last_end, a.begin() + e);
      int z = 0;
      while (chunk.count(z)) {
        ++z;
      }
      assert(z == lex[j]);
      last_end = e;
    }
    assert(last_end == n);
    ++checks;
    if (n) {
      int k = 1 + rng() % n, mincost = n * n;
      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int groups = 0, cost = 0;
        std::map<int, P> loc;
        for (int i = 0; i < n; ++i) {
          auto [it, ok] = loc.try_emplace(a[i], i, i);
          if (!ok) {
            it->second.second = i;
          }
          if (i + 1 == n || (mask >> i & 1)) {
            ++groups;
            for (auto [v, b] : loc) {
              (void)v;
              cost += b.second - b.first;
            }
            loc.clear();
          }
        }
        if (groups == k) {
          mincost = std::min(mincost, cost);
        }
      }
      assert(occurrence_span_partition(a, k) == mincost);
      ++checks;
    }
    std::vector<P> qs(n);
    for (auto &[l, r] : qs) {
      l = rng() % 5;
      r = rng() % 5;
    }
    auto res = ordered_two_sided_quota_guests(qs);
    auto good = [&](const V &v) {
      for (int j = 0; j < (int)v.size(); ++j) {
        if (j > qs[v[j]].first || (int)v.size() - 1 - j > qs[v[j]].second) {
          return false;
        }
      }
      return true;
    };
    assert(std::is_sorted(res.begin(), res.end()) && good(res));
    best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      V v;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          v.push_back(i);
        }
      }
      if (good(v)) {
        best = std::max(best, (int)v.size());
      }
    }
    assert((int)res.size() == best);
    ++checks;
    int d = 1 + rng() % 8;
    std::vector<WeightedCoverSegment> seg(n);
    for (auto &x : seg) {
      x.l = rng() % d;
      x.r = x.l + 1 + rng() % (d - x.l);
      x.weight = (int)(rng() % 12) - 6;
    }
    int spread = 999;
    for (int mask = 1; mask < (1 << n); ++mask) {
      if (cover_ok(seg, d, mask)) {
        int l = 100, h = -100;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            l = std::min(l, seg[i].weight);
            h = std::max(h, seg[i].weight);
          }
        }
        spread = std::min(spread, h - l);
      }
    }
    auto band = narrow_weight_interval_cover(d, seg);
    assert(band.has_value() == (spread != 999));
    if (band) {
      assert(band->width == spread);
      int s = 0, lo = 100, hi = -100;
      for (int i : band->chosen) {
        assert(i >= 0 && i < n && !(s >> i & 1));
        s |= 1 << i;
        lo = std::min(lo, seg[i].weight);
        hi = std::max(hi, seg[i].weight);
      }
      assert(cover_ok(seg, d, s) && hi - lo == spread);
    }
    ++checks;
    if (n <= 6) {
      for (int &v : a) {
        v = rng() % 4;
      }
      bool ok = drain(a);
      for (int j = 1; j < n && !ok; ++j) {
        std::swap(a[j - 1], a[j]);
        ok = drain(a);
        std::swap(a[j - 1], a[j]);
      }
      auto p = one_swap_pair_drain(a);
      assert(p.has_value() == ok);
      if (p) {
        V v = a;
        if (p->swap_left >= 0) {
          std::swap(v.at(p->swap_left), v.at(p->swap_left + 1));
        }
        assert((int)p->edge_count.size() == std::max(0, n - 1));
        for (int i = 0; i + 1 < n; ++i) {
          int x = p->edge_count[i];
          assert(x >= 0 && x <= v[i] && x <= v[i + 1]);
          v[i] -= x;
          v[i + 1] -= x;
        }
        assert(std::all_of(v.begin(), v.end(), [](int x) { return !x; }));
      }
      ++checks;
      if (n <= 4) {
        assert(alternating_water_equalization(a).days == water(a));
        ++checks;
      }
    }
  }
  std::cout << checks << " independent checks passed\n";
}

#include "daily/algorithm/RightwardTriggerSurvivorCounts.hpp"
#include "daily/algorithm/OrdinalDivisiblePartitions.hpp"
#include "daily/algorithm/AdjacentFriendlyPairEraseHistories.hpp"
#include "daily/algorithm/ErasureRunSumSpectrum.hpp"
#include "daily/algorithm/NandFoldSubarrayIndex.hpp"
#include "daily/algorithm/TwoQuotaSensorCover.hpp"
#include "daily/algorithm/SiteStrideHopCounts.hpp"
#include "daily/algorithm/RatedIntervalIncrementBatch.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using P = std::pair<int, int>;
static int trigger(const std::vector<P> &a, int mask, int i) {
  int done = 0, active = 1 << i;
  while (active) {
    int b = std::countr_zero((unsigned)active);
    active &= ~(1 << b);
    done |= 1 << b;
    for (int j = b + 1; j < (int)a.size(); ++j) {
      if ((mask >> j & 1) && !(done >> j & 1) && a[j].first < a[b].first + a[b].second) {
        active |= 1 << j;
      }
    }
  }
  return mask & ~done;
}
static int erase_histories(V v, const std::set<P> &ok) {
  if (v.empty()) {
    return 1;
  }
  int x = 0;
  for (int i = 0; i + 1 < (int)v.size(); ++i) {
    if (ok.count({v[i], v[i + 1]})) {
      V w = v;
      w.erase(w.begin() + i, w.begin() + i + 2);
      x += erase_histories(w, ok);
    }
  }
  return x;
}
static int nand_count(const V &a, int l, int r) {
  int z = 0;
  for (int i = l; i < r; ++i) {
    int b = a[i];
    z += b;
    for (int j = i + 1; j < r; ++j) {
      b = !(b && a[j]);
      z += b;
    }
  }
  return z;
}
int main() {
  std::mt19937 rng(280741);
  int checks = 0, samples = 0;
  for (int t = 0; t < 820; ++t) {
    int n = rng() % 9, mod = 1 + rng() % 55;
    std::vector<P> a(n);
    for (int i = 0, x = 0; i < n; ++i) {
      x += 1 + rng() % 4;
      a[i] = {x, (int)(rng() % 14)};
    }
    int full = (1 << n) - 1;
    std::queue<int> q;
    q.push(full);
    std::set<int> seen{full};
    while (!q.empty()) {
      int s = q.front();
      q.pop();
      for (int i = 0; i < n; ++i) {
        if (s >> i & 1) {
          int k = trigger(a, s, i);
          if (seen.insert(k).second) {
            q.push(k);
          }
        }
      }
    }
    auto b = a;
    std::shuffle(b.begin(), b.end(), rng);
    auto p = rightward_trigger_survivors(b, mod);
    assert(p.ways == (int)(seen.size() % mod));
    for (int i = 0; i < n; ++i) {
      int z = trigger(a, full, i), j = i;
      while (j < n && !(z >> j & 1)) {
        ++j;
      }
      assert(p.end[i] == j);
    }
    ++checks;
  }
  for (int t = 0; t < 700; ++t) {
    int n = rng() % 11, m = 1 + rng() % 19;
    std::vector<I> a(n);
    for (I &x : a) {
      x = (int)(rng() % 20) - 10;
    }
    V ans(n + 1);
    if (!n) {
      ans[0] = 1 % m;
    } else {
      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int k = 1;
        I sum = 0;
        bool ok = true;
        for (int j = 0; j < n; ++j) {
          sum += a[j];
          if (j + 1 == n || (mask >> j & 1)) {
            if (sum % k) {
              ok = false;
            }
            ++k;
            sum = 0;
          }
        }
        if (ok) {
          ans[k - 1] = (ans[k - 1] + 1) % m;
        }
      }
    }
    assert(ordinal_divisible_partitions(a, m) == ans);
    ++checks;
  }
  assert((ordinal_divisible_partitions({INT64_MIN, INT64_MIN, INT64_MAX}) == V{0, 1, 0, 0}));
  for (int t = 0; t < 600; ++t) {
    int n = 2 * (rng() % 6), m = 1 + rng() % 27;
    std::set<P> ok;
    std::vector<P> edges;
    V v(n);
    std::iota(v.begin(), v.end(), 0);
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        if (rng() % 3) {
          ok.emplace(i, j);
          edges.emplace_back(j, i);
          if (rng() % 3 == 0) {
            edges.emplace_back(i, j);
          }
        }
      }
    }
    assert(adjacent_friendly_pair_erase_histories(n, edges, m) == erase_histories(v, ok) % m);
    ++checks;
  }
  for (int t = 0; t < 650; ++t) {
    int n = rng() % 11, S = rng() % 20;
    V a(n);
    for (int &i : a) {
      i = rng() % 8;
    }
    V best(S + 1, 100);
    for (int s = 0; s < (1 << n); ++s) {
      int z = 0, c = 0;
      for (int j = 0; j < n; ++j) {
        if (s >> j & 1) {
          if (!j || !(s >> (j - 1) & 1)) {
            ++c;
          }
        } else {
          z += a[j];
        }
      }
      if (z <= S) {
        best[z] = std::min(best[z], c);
      }
    }
    for (int &x : best) {
      if (x == 100) {
        x = -1;
      }
    }
    assert(erasure_run_sum_spectrum(a, S) == best);
    ++checks;
  }
  for (int t = 0; t < 350; ++t) {
    int n = 1 + rng() % 12;
    V a(n);
    for (int &i : a) {
      i = rng() % 2;
    }
    NandFoldSubarrayIndex p(a);
    for (int step = 0; step < 6; ++step) {
      assert(p.total() == nand_count(a, 0, n));
      for (int i = 0; i <= n; ++i) {
        for (int j = i; j <= n; ++j) {
          assert(p.count(i, j) == nand_count(a, i, j));
          ++checks;
        }
      }
      int i = rng() % n;
      a[i] ^= 1;
      p.set(i, a[i]);
    }
  }
  for (int t = 0; t < 720; ++t) {
    int n = rng() % 6;
    SensorCoverType f{int(1 + rng() % 5), int(rng() % 6), int(rng() % 5)},
        s{int(1 + rng() % 5), int(rng() % 6), int(rng() % 5)};
    V L(n);
    for (int &i : L) {
      i = rng() % 12;
    }
    std::set<P> feasible;
    auto rec = [&](auto &&self, int i, int x, int y) -> void {
      if (i == n) {
        feasible.emplace(x, y);
        return;
      }
      for (int j = 0; j <= f.stock - x; ++j) {
        for (int k = 0; k <= s.stock - y; ++k) {
          if (j * f.length + k * s.length >= L[i]) {
            self(self, i + 1, x + j, y + k);
          }
        }
      }
    };
    rec(rec, 0, 0, 0);
    auto p = two_quota_sensor_cover(L, f, s);
    assert(bool(p) == !feasible.empty());
    if (p) {
      int best = 1000;
      for (auto [x, y] : feasible) {
        best = std::min(best, x * f.price + y * s.price);
      }
      assert(feasible.count({p->first, p->second}) && p->cost == best &&
             p->first * f.price + p->second * s.price == best);
    }
    ++checks;
  }
  for (int t = 0; t < 550; ++t) {
    int n = rng() % 14, m = 1 + rng() % 63;
    V a(n), cnt(n);
    for (int &i : a) {
      i = 1 + rng() % 12;
    }
    for (int i = 0; i < n; ++i) {
      auto rec = [&](auto &&self, int j) -> int {
        int v = 1;
        for (int k = j + 1; k < n; ++k) {
          if ((k - j) % a[j] == 0) {
            v += self(self, k);
          }
        }
        return v;
      };
      cnt[i] = rec(rec, i) % m;
    }
    assert(site_stride_hop_counts(a, m) == cnt);
    ++checks;
  }
  for (int t = 0; t < 890; ++t) {
    int n = rng() % 13, k = rng() % 20;
    V a(n);
    for (int &i : a) {
      i = (int)(rng() % 14) - 7;
    }
    std::vector<I> out(a.begin(), a.end());
    std::vector<P> b;
    for (int i = 0; i < k; ++i) {
      int l = (int)(rng() % 16) - 8, r = l + rng() % 9;
      b.emplace_back(l, r);
      for (I &x : out) {
        if (l <= x && x <= r) {
          ++x;
        }
      }
    }
    assert(rated_interval_increment_batch(a, b) == out);
    ++checks;
  }
  assert((rated_interval_increment_batch({INT32_MAX, INT32_MIN},
                                         {{INT32_MIN, INT32_MAX}, {INT32_MAX, INT32_MAX}}) ==
          std::vector<I>{I(INT32_MAX) + 1, I(INT32_MIN) + 1}));
  assert((rightward_trigger_survivors({{1, 5}, {3, 3}}).ways == 3));
  ++samples;
  assert((rightward_trigger_survivors({{6, 5}, {-1, 10}, {3, 3}}).ways == 5));
  ++samples;
  assert((rightward_trigger_survivors({{7, 10}, {-10, 3}, {4, 3}, {-4, 3}}).ways == 16));
  ++samples;
  assert((rightward_trigger_survivors({{-8, 1},  {26, 4},   {0, 5},    {9, 1},    {19, 4},
                                       {22, 20}, {28, 27},  {11, 8},   {-3, 20},  {-25, 17},
                                       {10, 4},  {-18, 27}, {24, 28},  {-11, 19}, {2, 27},
                                       {-2, 18}, {-1, 12},  {-24, 29}, {31, 29},  {29, 7}})
              .ways == 110));
  ++samples;
  assert(([&]() {
    auto d = ordinal_divisible_partitions({1, 2, 3, 4});
    return std::accumulate(d.begin(), d.end(), std::int64_t(0)) % 1000000007 == 3;
  }()));
  ++samples;
  assert(([&]() {
    auto d = ordinal_divisible_partitions({8, 6, 3, 3, 3});
    return std::accumulate(d.begin(), d.end(), std::int64_t(0)) % 1000000007 == 5;
  }()));
  ++samples;
  assert(([&]() {
    auto d = ordinal_divisible_partitions(
        {791754273866483, 706434917156797, 714489398264550, 918142301070506, 559125109706263,
         694445720452148, 648739025948445, 869006293795825, 718343486637033, 934236559762733});
    return std::accumulate(d.begin(), d.end(), std::int64_t(0)) % 1000000007 == 15;
  }()));
  ++samples;
  assert((adjacent_friendly_pair_erase_histories(4, {{0, 1}, {0, 3}, {1, 2}}) == 1));
  ++samples;
  assert((adjacent_friendly_pair_erase_histories(4, {{0, 1}, {2, 3}}) == 2));
  ++samples;
  assert((adjacent_friendly_pair_erase_histories(4, {{0, 2}, {1, 3}}) == 0));
  ++samples;
  assert(([&]() {
    auto z = erasure_run_sum_spectrum({1, 2, 3, 4}, 5);
    return V(z.begin() + 1, z.end()) == V{1, 2, 1, 1, 1};
  }()));
  ++samples;
  assert(([&]() {
    auto z = erasure_run_sum_spectrum({3}, 5);
    return V(z.begin() + 1, z.end()) == V{-1, -1, 0, -1, -1};
  }()));
  ++samples;
  assert(([&]() {
    auto z = erasure_run_sum_spectrum({2, 5, 6, 5, 2, 1, 7, 9, 7, 2, 5, 5}, 20);
    return V(z.begin() + 1, z.end()) ==
           V{2, 1, 2, 2, 1, 2, 1, 2, 2, 1, 2, 1, 1, 1, 2, 2, 1, 1, 1, 1};
  }()));
  ++samples;
  assert((NandFoldSubarrayIndex({0, 0, 1, 1, 0}).total() == 9));
  ++samples;
  assert((NandFoldSubarrayIndex({1, 0, 1, 0, 1, 0, 0, 0, 0, 1, 0, 0, 1, 0, 1,
                                 0, 1, 1, 0, 1, 0, 0, 1, 1, 0, 0, 0, 0, 1, 0})
              .total() == 326));
  ++samples;
  assert(([&]() {
    auto z = two_quota_sensor_cover({3, 5, 10}, {4, 3, 3}, {2, 2, 6});
    return (z ? z->cost : -1) == 17;
  }()));
  ++samples;
  assert(([&]() {
    auto z = two_quota_sensor_cover({3, 5, 10}, {4, 3, 3}, {2, 2, 3});
    return (z ? z->cost : -1) == -1;
  }()));
  ++samples;
  assert(([&]() {
    auto z = two_quota_sensor_cover({4, 8}, {3, 1, 100}, {4, 10000, 100});
    return (z ? z->cost : -1) == 5;
  }()));
  ++samples;
  assert((site_stride_hop_counts({1, 2, 3, 1, 1})[0] == 8));
  ++samples;
  assert((site_stride_hop_counts({200000})[0] == 1));
  ++samples;
  assert((site_stride_hop_counts({1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
                                  1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1})[0] ==
          721419738));
  ++samples;
  assert((rated_interval_increment_batch({3, 2, 5}, {{1, 5}, {1, 3}, {3, 6}, {2, 4}, {4, 7}}) ==
          std::vector<I>{6, 6, 8}));
  ++samples;
  assert(
      (rated_interval_increment_batch({1, 1995, 2000, 2399, 500000, 2799, 1000}, {{1, 1999},
                                                                                  {1, 1999},
                                                                                  {1200, 2399},
                                                                                  {1, 1999},
                                                                                  {1, 1999},
                                                                                  {1, 1999},
                                                                                  {2000, 500000},
                                                                                  {1, 1999},
                                                                                  {1, 1999},
                                                                                  {1600, 2799}}) ==
       std::vector<I>{8, 2002, 2003, 2402, 500001, 2800, 1007}));
  ++samples;
  assert((rated_interval_increment_batch(
              {287940, 296263, 224593, 101449, 336991, 390310, 323355, 177068, 11431, 8580},
              {{260522, 414575},
               {436426, 479445},
               {148772, 190081},
               {190629, 433447},
               {47202, 203497},
               {394325, 407775},
               {304784, 463982},
               {302156, 468417},
               {131932, 235902},
               {78537, 395728},
               {223857, 330739},
               {286918, 329211},
               {39679, 238506},
               {63340, 186568},
               {160016, 361868}}) == std::vector<I>{287946, 296269, 224599, 101453, 336997, 390315,
                                                    323363, 177075, 11431, 8580}));
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official AtCoder fixtures\n";
}

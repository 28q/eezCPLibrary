#include "daily/algorithm/OnePointRisingRunRepair.hpp"
#include "daily/algorithm/FixedTotalDisjointIntervalPair.hpp"
#include "daily/algorithm/ConsecutiveBundleCashback.hpp"
#include "daily/algorithm/PartitionSumAndMaximum.hpp"
#include "daily/algorithm/AlternatingPositionThresholdPick.hpp"
#include "daily/algorithm/ReplicatedIntervalOverlapGrowth.hpp"
#include "daily/algorithm/ZeroSumGapSeparators.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint64_t;
static int monotone(const V &a) {
  int best = 0;
  for (int l = 0; l < (int)a.size(); ++l) {
    for (int r = l + 1; r <= (int)a.size(); ++r) {
      bool ok = true;
      for (int i = l + 1; i < r; ++i) {
        ok = ok && a[i - 1] < a[i];
      }
      if (ok) {
        best = std::max(best, r - l);
      }
    }
  }
  return best;
}
static bool safe(const std::vector<L> &a) {
  for (int i = 0; i < (int)a.size(); ++i) {
    L s = 0;
    for (int j = i; j < (int)a.size(); ++j) {
      s += a[j];
      if (!s) {
        return false;
      }
    }
  }
  return true;
}
static int extension(int n, int l1, int r1, int l2, int r2, int k) {
  int bound = 3 * k + 10;
  V price(k + 1, 1000);
  for (int x = 0; x <= bound; ++x) {
    for (int y = 0; y <= bound - x; ++y) {
      for (int z = 0; z <= bound - x - y; ++z) {
        for (int w = 0; w <= bound - x - y - z; ++w) {
          int overlap = std::max(0, std::min(r1 + y, r2 + w) - std::max(l1 - x, l2 - z));
          price[std::min(k, overlap)] = std::min(price[std::min(k, overlap)], x + y + z + w);
        }
      }
    }
  }
  V dp(k + 1, 1000);
  dp[0] = 0;
  for (int i = 0; i < n; ++i) {
    V next(k + 1, 1000);
    for (int p = 0; p <= k; ++p) {
      for (int q = 0; q <= k; ++q) {
        next[std::min(k, p + q)] = std::min(next[std::min(k, p + q)], dp[p] + price[q]);
      }
    }
    dp.swap(next);
  }
  return dp[k];
}
int main() {
  std::mt19937 rng(641923);
  int checks = 0;
  for (int t = 0; t < 860; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 11) - 5;
    }
    auto rr = one_point_rising_run_repair(a);
    if (rr.index >= 0) {
      assert(rr.value >= INT_MIN && rr.value <= INT_MAX);
      V v = a;
      v.at(rr.index) = (int)rr.value;
      for (int i = rr.l + 1; i < rr.r; ++i) {
        assert(v[i - 1] < v[i]);
      }
    }
    int best = monotone(a);
    for (int i = 0; i < n; ++i) {
      auto b = a;
      for (int z = -6; z <= 6; ++z) {
        b[i] = z;
        best = std::max(best, monotone(b));
      }
    }
    assert(rr.r - rr.l == best);
    ++checks;
    if (n >= 2) {
      int k = 2 + rng() % (n - 1);
      best = INT_MAX;
      for (int mask = 0; mask < (1 << n); ++mask) {
        V v;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            v.push_back(a[i]);
          }
        }
        if ((int)v.size() != k) {
          continue;
        }
        int peak[2]{INT_MIN, INT_MIN};
        for (int i = 0; i < k; ++i) {
          peak[i % 2] = std::max(peak[i % 2], v[i]);
        }
        best = std::min(best, std::min(peak[0], peak[1]));
      }
      auto p = alternating_position_threshold_pick(a, k);
      assert(p.threshold == best && (int)p.indices.size() == k);
      for (int i = 0; i < k; ++i) {
        int j = p.indices[i];
        assert(j >= 0 && j < n && (!i || p.indices[i - 1] < j));
        if (i % 2 == p.parity) {
          assert(a[j] <= best);
        }
      }
      ++checks;
    }
    auto sep = zero_sum_gap_separators(a);
    assert(sep.has_value() == (std::find(a.begin(), a.end(), 0) == a.end()));
    if (sep) {
      best = n;
      for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {
        std::vector<L> v;
        int c = 0;
        for (int i = 0; i < n; ++i) {
          v.push_back(a[i]);
          if (i + 1 < n && (mask >> i & 1)) {
            v.push_back(100);
            ++c;
          }
        }
        if (safe(v)) {
          best = std::min(best, c);
        }
      }
      assert((int)sep->before.size() == best);
      std::vector<L> v;
      for (int i = 0; i < n; ++i) {
        if (std::binary_search(sep->before.begin(), sep->before.end(), i)) {
          v.push_back(sep->value);
        }
        v.push_back(a[i]);
      }
      assert(safe(v));
    }
    ++checks;
    std::vector<LengthPricedInterval> iv(n);
    for (auto &x : iv) {
      x.l = (int)(rng() % 10) - 4;
      x.r = x.l + 1 + rng() % 5;
      x.cost = (int)(rng() % 15) - 5;
    }
    int len = 1 + rng() % 11;
    best = 1000;
    for (auto x : iv) {
      for (auto y : iv) {
        if (x.r <= y.l && x.r - x.l + y.r - y.l == len) {
          best = std::min(best, x.cost + y.cost);
        }
      }
    }
    auto plan = fixed_total_disjoint_interval_pair(iv, len);
    assert(plan.has_value() == (best != 1000));
    if (plan) {
      auto x = iv[plan->first], y = iv[plan->second];
      assert(plan->cost == best && x.r <= y.l && x.r - x.l + y.r - y.l == len &&
             x.cost + y.cost == best);
    }
    ++checks;
    for (int &x : a) {
      x = rng() % 9;
    }
    int c = 1 + rng() % 7;
    best = INT_MAX;
    for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {
      V group;
      int cost = 0;
      for (int i = 0; i < n; ++i) {
        group.push_back(a[i]);
        if (i + 1 == n || (mask >> i & 1)) {
          std::sort(group.begin(), group.end());
          cost += std::accumulate(group.begin() + group.size() / c, group.end(), 0);
          group.clear();
        }
      }
      best = std::min(best, cost);
    }
    auto cb = consecutive_bundle_cashback(a, c);
    int cost = std::accumulate(a.begin(), a.end(), 0), end = 0;
    for (int i : cb.starts) {
      assert(i >= end && i + c <= n);
      cost -= *std::min_element(a.begin() + i, a.begin() + i + c);
      end = i + c;
    }
    assert(cb.cost == best && cost == best);
    ++checks;
    if (n) {
      int k = 1 + rng() % n;
      U val = 0;
      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int sum = 0, ct = 0;
        U s = ~U(0);
        for (int i = 0; i < n; ++i) {
          sum += a[i];
          if (i + 1 == n || (mask >> i & 1)) {
            s &= sum;
            ++ct;
            sum = 0;
          }
        }
        if (ct == k) {
          val = std::max(val, s);
        }
      }
      auto p = partition_sum_and_maximum(a, k);
      U result = ~U(0);
      int l = 0;
      for (int r : p.ends) {
        assert(l < r && r <= n);
        result &= std::accumulate(a.begin() + l, a.begin() + r, U(0));
        l = r;
      }
      assert(l == n && (int)p.ends.size() == k && result == val && p.value == val);
      ++checks;
    }
    if (t < 300) {
      int l1 = rng() % 4, l2 = rng() % 4, r1 = l1 + rng() % 4, r2 = l2 + rng() % 4, k = rng() % 7,
          copies = 1 + rng() % 3;
      assert(replicated_interval_overlap_growth(copies, l1, r1, l2, r2, k) ==
             extension(copies, l1, r1, l2, r2, k));
      ++checks;
    }
  }
  bool overflow = false;
  try {
    (void)replicated_interval_overlap_growth(1, 0, 0, 0, 0, LLONG_MAX);
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  auto rr = one_point_rising_run_repair({INT_MAX, INT_MIN});
  assert(rr.r - rr.l == 2);
  std::cout << checks << " independent checks passed\n";
}

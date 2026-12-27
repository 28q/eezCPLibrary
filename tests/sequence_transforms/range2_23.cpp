#include "daily/algorithm/DynamicNondecreasingSubarrayCount.hpp"
#include "daily/algorithm/ParallelPowerRoundIncrements.hpp"
#include "daily/algorithm/MirroredCommonSumRepairs.hpp"
#include "daily/algorithm/FruitPurchaseCoveragePlan.hpp"
#include "daily/algorithm/AlternatingWeightedSubarrayChain.hpp"
#include "daily/algorithm/ParityChangeVisitPlan.hpp"
#include "daily/algorithm/CrossArraySingleSegmentSwap.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
static bool round_possible(const V &a, int t, int i, I prev) {
  if (i == (int)a.size()) {
    return true;
  }
  for (int d = 0; d < (1 << t); ++d) {
    if ((I)a[i] + d >= prev && round_possible(a, t, i + 1, (I)a[i] + d)) {
      return true;
    }
  }
  return false;
}
static I strength(const V &a, int j, int k, int from) {
  if (j == k) {
    return 0;
  }
  I best = std::numeric_limits<I>::min() / 2;
  for (int l = from; l < (int)a.size(); ++l) {
    I sum = 0;
    for (int r = l + 1; r <= (int)a.size(); ++r) {
      sum += a[r - 1];
      best = std::max(best, (j % 2 ? -1 : 1) * (k - j) * sum + strength(a, j + 1, k, r));
    }
  }
  return best;
}
int main() {
  std::mt19937 rng(562);
  int checks = 0;
  for (int t = 0; t < 800; ++t) {
    int n = rng() % 9;
    V a(n), b(n);
    for (int &x : a) {
      x = (int)(rng() % 11) - 5;
    }
    for (int &x : b) {
      x = (int)(rng() % 11) - 5;
    }
    auto sp = cross_array_single_segment_swap(a, b);
    I best = std::numeric_limits<I>::min();
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        I u = 0, v = 0;
        for (int i = 0; i < n; ++i) {
          u += (l <= i && i < r) ? b[i] : a[i];
          v += (l <= i && i < r) ? a[i] : b[i];
        }
        best = std::max({best, u, v});
        if (l == sp.l && r == sp.r) {
          assert(sp.score == (sp.row ? v : u));
        }
      }
    }
    assert(best == sp.score);
    ++checks;
    DynamicNondecreasingSubarrayCount q(a);
    for (int it = 0; it < 12; ++it) {
      if (n && it % 3 == 0) {
        int i = rng() % n;
        a[i] = (int)(rng() % 11) - 5;
        q.set(i, a[i]);
      }
      int l = rng() % (n + 1), r = l + rng() % (n - l + 1);
      int total = 0;
      for (int i = l; i < r; ++i) {
        for (int j = i + 1; j <= r; ++j) {
          total += std::is_sorted(a.begin() + i, a.begin() + j);
        }
      }
      assert(q.count(l, r) == total);
      ++checks;
    }
    auto pr = parallel_power_round_increments(a);
    std::vector<I> v(a.begin(), a.end());
    for (int j = 0; j < pr.rounds; ++j) {
      for (int i = 0; i < n; ++i) {
        if (pr.mask[i] >> j & 1U) {
          v[i] += I(1) << j;
        }
      }
    }
    assert(std::is_sorted(v.begin(), v.end()));
    if (pr.rounds && n <= 6) {
      assert(!round_possible(a, pr.rounds - 1, 0, std::numeric_limits<I>::min()));
    }
    ++checks;
    int k = rng() % (n + 1);
    assert(alternating_weighted_subarray_chain(a, k) == strength(a, 0, k, 0));
    ++checks;
    int toll = rng() % 8;
    auto vplan = parity_change_visit_plan(a, toll);
    best = n ? std::numeric_limits<I>::min() : 0;
    for (int m = 1; m < (1 << n); m += 2) {
      int last = -1;
      I s = 0;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          s += a[i];
          if (last >= 0 && (a[i] % 2 != 0) != (a[last] % 2 != 0)) {
            s -= toll;
          }
          last = i;
        }
      }
      best = std::max(best, s);
    }
    assert(vplan.score == best);
    int last = -1;
    I s = 0;
    for (int i : vplan.visits) {
      assert(i > last && i < n);
      if (last < 0) {
        assert(i == 0);
      } else if ((a[i] % 2 != 0) != (a[last] % 2 != 0)) {
        s -= toll;
      }
      s += a[i];
      last = i;
    }
    assert(s == best);
    ++checks;
    for (int &x : b) {
      x = rng() % 12;
    }
    auto fruit = fruit_purchase_coverage_plan(b);
    best = std::numeric_limits<I>::max();
    for (int m = 0; m < (1 << n); ++m) {
      int covered = 0;
      I val = 0;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          if (covered < i) {
            break;
          }
          covered = std::min(n, 2 * i + 2);
          val += b[i];
        }
      }
      if (covered == n) {
        best = std::min(best, val);
      }
    }
    assert(fruit.cost == best);
    s = 0;
    int past = 0;
    for (int i : fruit.paid) {
      assert(i <= past);
      past = std::min(n, 2 * i + 2);
      s += b[i];
    }
    assert(past == n && s == best);
    ++checks;
    if (n % 2 == 0) {
      k = 1 + rng() % 7;
      for (int &x : a) {
        x = 1 + rng() % k;
      }
      auto p = mirrored_common_sum_repairs(a, k);
      int low = n;
      for (int goal = 2; goal <= 2 * k; ++goal) {
        int ct = 0;
        for (int i = 0; i < n / 2; ++i) {
          int z = 2;
          for (int x = 1; x <= k; ++x) {
            for (int y = 1; y <= k; ++y) {
              if (x + y == goal) {
                z = std::min(z, (x != a[i]) + (y != a[n - 1 - i]));
              }
            }
          }
          ct += z;
        }
        low = std::min(low, ct);
      }
      assert(p.edits == low);
      int cnt = 0;
      for (int i = 0; i < n; ++i) {
        assert(p.result[i] >= 1 && p.result[i] <= k &&
               p.result[i] + p.result[n - 1 - i] == p.target);
        cnt += p.result[i] != a[i];
      }
      assert(cnt == low);
      ++checks;
    }
  }
  assert(fruit_purchase_coverage_plan({3, 1, 2}).cost == 4);
  assert(fruit_purchase_coverage_plan({1, 10, 1, 1}).cost == 2);
  assert(fruit_purchase_coverage_plan({26, 18, 6, 12, 49, 7, 45, 45}).cost == 39);
  assert(alternating_weighted_subarray_chain({1, 2, 3, -1, 2}, 3) == 22);
  assert(parity_change_visit_plan({2, 3, 6, 1, 9, 2}, 5).score == 13);
  assert(cross_array_single_segment_swap({60, 60, 60}, {10, 90, 10}).score == 210);
  std::cout << checks << " independent checks passed\n";
}

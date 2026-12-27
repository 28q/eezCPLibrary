#include "daily/algorithm/CommonEastBuildingVisibility.hpp"
#include "daily/algorithm/ThresholdDealerStoppingPolicy.hpp"
#include "daily/algorithm/IndependentPackWaitingTimes.hpp"
#include "daily/algorithm/RotatingMonochromeBoxIntake.hpp"
#include "daily/algorithm/SubarraySumPowerTotals.hpp"
#include "daily/algorithm/RankedThreeArrayPairProducts.hpp"
#include "daily/algorithm/CircularMaximinCutParticipation.hpp"
#include "daily/algorithm/PairSumOddPartTotals.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint64_t;
int main() {
  std::mt19937 g(48701);
  int checks = 0, samples = 0;
  auto close = [](long double x, long double y) {
    return std::abs(x - y) <= 1e-9L * std::max(1.0L, std::abs(y));
  };
  for (int t = 0; t < 600; t++) {
    int n = 2 + g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 8) - 3;
    }
    CommonEastBuildingVisibility vis(a);
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r < n; r++) {
        int z = 0;
        for (int k = r + 1; k < n; k++) {
          bool q = true;
          for (int i = l + 1; i < k; i++) {
            q = q && a[i] <= a[k];
          }
          z += q;
        }
        assert(vis.count(l, r) == z);
        ++checks;
      }
    }
    int m = g() % 7, cap = 1 + g() % 5;
    auto packed = rotating_monochrome_box_intake(a, m, cap);
    for (int l = 0; l < n; l++) {
      std::vector<std::pair<int, int>> bins;
      int take = 0;
      for (int j = 0; j < n; j++) {
        int c = a[(l + j) % n];
        auto p = std::find_if(bins.begin(), bins.end(),
                              [&](auto b) { return b.first == c && b.second < cap; });
        if (p != bins.end()) {
          ++p->second;
          ++take;
        } else if (int(bins.size()) < m) {
          bins.emplace_back(c, 1);
          ++take;
        }
      }
      assert(take == packed[l]);
      ++checks;
    }
    constexpr I mod = 998244353;
    int deg = g() % 8;
    auto pow = subarray_sum_power_totals(a, deg);
    for (int r = 0; r < n; r++) {
      I s = 0, expect = 0;
      for (int j = r; j >= 0; j--) {
        s = (s + a[j] + mod) % mod;
        I p = 1;
        for (int k = 0; k < deg; k++) {
          p = p * s % mod;
        }
        expect = (expect + p) % mod;
      }
      assert(pow[r] == expect);
      ++checks;
    }
    V b = a;
    for (int &x : b) {
      x = std::abs(x);
    }
    int parts = 2 + g() % (n - 1);
    I best = -1;
    std::vector<bool> start(n);
    for (int mask = 0; mask < (1 << n); mask++) {
      if (std::popcount(unsigned(mask)) == parts) {
        V cuts;
        for (int i = 0; i < n; i++) {
          if (mask >> i & 1) {
            cuts.push_back(i);
          }
        }
        cuts.push_back(cuts.front() + n);
        int mn = 100;
        for (int i = 0; i < parts; i++) {
          int s = 0;
          for (int j = cuts[i]; j < cuts[i + 1]; j++) {
            s += b[j % n];
          }
          mn = std::min(mn, s);
        }
        if (mn > best) {
          best = mn;
          std::fill(start.begin(), start.end(), false);
        }
        if (mn == best) {
          for (int j = 0; j < n; j++) {
            if (mask >> j & 1) {
              start[j] = true;
            }
          }
        }
      }
    }
    auto circ = circular_maximin_cut_participation(b, parts);
    assert(circ.minimum == best && circ.can_start == start);
    ++checks;
    std::vector<std::uint32_t> ux(n);
    for (auto &x : ux) {
      x = 1 + g() % 100;
    }
    U ans = 0;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j <= i; j++) {
        U x = U(ux[i]) + ux[j];
        while (x % 2 == 0) {
          x /= 2;
        }
        ans += x;
      }
    }
    assert(pair_sum_odd_part_totals(ux) == ans);
    ++checks;
  }
  for (int n = 1; n <= 12; n++) {
    for (int l = 1; l <= n; l++) {
      for (int d = 1; d <= 10; d++) {
        std::vector<long double> p(l + d), win(n + d + 1);
        p[0] = 1;
        for (int i = 0; i < l; i++) {
          for (int j = 1; j <= d; j++) {
            p[i + j] += p[i] / d;
          }
        }
        auto policy = threshold_dealer_stopping_policy(n, l, d);
        for (int s = n; s >= 0; s--) {
          long double stop = 0, roll = 0;
          for (int y = l; y < l + d; y++) {
            if (y > n || y < s) {
              stop += p[y];
            }
          }
          for (int i = 1; i <= d; i++) {
            roll += win[s + i] / d;
          }
          win[s] = std::max(stop, roll);
          assert(close(win[s], policy.win[s]));
          assert(close(policy.stop[s] ? stop : roll, win[s]));
          ++checks;
        }
      }
    }
  }
  for (int t = 0; t < 280; t++) {
    int n = 1 + g() % 7, k = g() % 8;
    V a(n);
    for (int &x : a) {
      x = int(g() % 6) * 20;
    }
    std::vector<long double> prob(n + 1);
    for (int m = 0; m < (1 << n); m++) {
      long double mul = 1;
      int c = 0;
      for (int i = 0; i < n; i++) {
        bool on = m >> i & 1;
        c += on;
        mul *= (on ? a[i] : 100 - a[i]) / 100.0L;
      }
      prob[c] += mul;
    }
    auto expect = independent_pack_waiting_times(a, k);
    std::vector<long double> dp(k + 1);
    for (int j = 1; j <= k; j++) {
      if (prob[0] == 1) {
        assert(std::isinf(expect[j]));
      } else {
        long double s = 1;
        for (int x = 1; x <= n; x++) {
          s += prob[x] * dp[std::max(0, j - x)];
        }
        dp[j] = s / (1 - prob[0]);
        assert(close(dp[j], expect[j]));
      }
      ++checks;
    }
  }
  for (int t = 0; t < 250; t++) {
    V a(g() % 5), b(g() % 5), c(g() % 5);
    for (auto *p : {&a, &b, &c}) {
      for (int &x : *p) {
        x = g() % 10;
      }
    }
    std::vector<U> sorted;
    for (U x : a) {
      for (U y : b) {
        for (U z : c) {
          sorted.push_back(x * y + y * z + z * x);
        }
      }
    }
    std::sort(sorted.rbegin(), sorted.rend());
    for (U k = 0; k <= sorted.size() + 1; k++) {
      auto q = ranked_three_array_pair_products(a, b, c, k);
      if (k == 0 || k > sorted.size()) {
        assert(!q);
      } else {
        assert(q && q->value == sorted[k - 1]);
        U x = a[q->index[0]], y = b[q->index[1]], z = c[q->index[2]];
        assert(x * y + y * z + z * x == q->value);
      }
      ++checks;
    }
  }
  assert(pair_sum_odd_part_totals({std::numeric_limits<std::uint32_t>::max()}) ==
         std::numeric_limits<std::uint32_t>::max());
  {
    CommonEastBuildingVisibility q({2, 1, 4, 3, 5});
    assert(q.count(0, 1) == 2);
    assert(q.count(2, 4) == 0);
    assert(q.count(0, 3) == 1);
    ++samples;
  }
  {
    CommonEastBuildingVisibility q({2, 1, 5, 3, 4, 6, 9, 8, 7, 10});
    assert(q.count(2, 8) == 1);
    assert(q.count(1, 4) == 3);
    assert(q.count(3, 7) == 1);
    assert(q.count(4, 5) == 2);
    assert(q.count(2, 7) == 1);
    assert(q.count(1, 9) == 0);
    assert(q.count(6, 7) == 1);
    assert(q.count(5, 6) == 1);
    assert(q.count(7, 9) == 0);
    assert(q.count(3, 9) == 0);
    ++samples;
  }
  {
    assert(close(threshold_dealer_stopping_policy(3, 2, 2).win[0], 0.468750000000000L));
    ++samples;
  }
  {
    assert(
        close(threshold_dealer_stopping_policy(200000, 200000, 200000).win[0], 0.999986408692793L));
    ++samples;
  }
  {
    assert(close(independent_pack_waiting_times({50, 100}, 2).back(), 1.5000000000000000L));
    ++samples;
  }
  {
    assert(close(independent_pack_waiting_times({40, 60}, 3).back(), 3.2475579530543811L));
    ++samples;
  }
  {
    assert(close(independent_pack_waiting_times({10, 33, 33, 10, 100, 10}, 3).back(),
                 1.8657859189536100L));
    ++samples;
  }
  {
    assert(rotating_monochrome_box_intake({1, 2, 3, 5, 2, 5, 4}, 2, 2) == V({3, 3, 3, 4, 4, 3, 2}));
    ++samples;
  }
  {
    assert(rotating_monochrome_box_intake(
               {20, 2, 20, 2, 7, 3, 11, 20, 3, 8, 7, 9, 1, 11, 8, 20, 2, 18, 11, 18}, 5, 4) ==
           V({14, 14, 14, 14, 13, 13, 13, 11, 8, 9, 9, 11, 13, 14, 14, 14, 14, 14, 14, 13}));
    ++samples;
  }
  {
    auto q = subarray_sum_power_totals({3, 1, 2}, 2);
    assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353 == 75);
    ++samples;
  }
  {
    auto q = subarray_sum_power_totals({0}, 10);
    assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353 == 0);
    ++samples;
  }
  {
    auto q = subarray_sum_power_totals({91, 59, 85, 60, 57, 72, 12, 3, 27, 16}, 5);
    assert(std::accumulate(q.begin(), q.end(), I(0)) % 998244353 == 428633385);
    ++samples;
  }
  {
    assert(ranked_three_array_pair_products({1, 2}, {3, 4}, {5, 6}, 5)->value == 31ULL);
    ++samples;
  }
  {
    assert(ranked_three_array_pair_products({100, 100, 100}, {100, 100, 100}, {100, 100, 100}, 10)
               ->value == 30000ULL);
    ++samples;
  }
  {
    assert(ranked_three_array_pair_products({800516877, 573289179, 26509423, 168629803, 696409999},
                                            {656737335, 915059758, 201458890, 931198638, 185928366},
                                            {140174496, 254538849, 830992027, 305186313, 322164559},
                                            54)
               ->value == 689589940713840351ULL);
    ++samples;
  }
  {
    auto q = circular_maximin_cut_participation({3, 6, 8, 6, 4}, 2);
    assert(q.minimum == 13 && std::count(q.can_start.begin(), q.can_start.end(), false) == 1);
    ++samples;
  }
  {
    auto q = circular_maximin_cut_participation({4, 7, 11, 3, 9, 2}, 3);
    assert(q.minimum == 11 && std::count(q.can_start.begin(), q.can_start.end(), false) == 1);
    ++samples;
  }
  {
    auto q = circular_maximin_cut_participation({2, 9, 8, 1, 7, 9, 1, 3, 5, 8}, 3);
    assert(q.minimum == 17 && std::count(q.can_start.begin(), q.can_start.end(), false) == 4);
    ++samples;
  }
  {
    assert(pair_sum_odd_part_totals({4, 8}) == 5ULL);
    ++samples;
  }
  {
    assert(pair_sum_odd_part_totals({51, 44, 63}) == 384ULL);
    ++samples;
  }
  {
    assert(pair_sum_odd_part_totals(
               {577752, 258461, 183221, 889769, 278633, 577212, 392309, 326001}) == 20241214ULL);
    ++samples;
  }
  std::cout << checks << " independent comparisons and " << samples << " AtCoder fixtures\n";
}

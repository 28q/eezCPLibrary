#include "daily/algorithm/RepeatedBottleExchangePlan.hpp"
#include "daily/algorithm/LongestHalvingOrderStatistic.hpp"
#include "daily/algorithm/ProgressionSubsetSumIntervals.hpp"
#include "daily/algorithm/ConcatenatedProgressionResidue.hpp"
#include "daily/algorithm/ExactCostLargestNumeral.hpp"
#include "daily/algorithm/SubsetGrowthTargetTime.hpp"
#include "daily/algorithm/FiveCardTripleHarvest.hpp"
#include "daily/algorithm/MismatchWeightedFlipAggregate.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <iostream>
#include <functional>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::uint64_t;
using I = std::int64_t;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 g(566381);
  for (int it = 0; it < 1100; ++it) {
    int n = 1 + g() % 8;
    std::vector<std::pair<int, int>> offers;
    for (int j = 0; j < n; ++j) {
      int a = 1 + g() % 9, b = g() % a;
      offers.emplace_back(a, b);
    }
    int start = g() % 55;
    V dp(start + 1);
    for (int c = 0; c <= start; ++c) {
      for (auto [u, v] : offers) {
        if (c >= u) {
          dp[c] = std::max(dp[c], 1 + dp[c - u + v]);
        }
      }
    }
    auto z = repeated_bottle_exchange_plan(U(start), offers);
    assert(z.exchanges == U(dp[start]));
    U spent = 0, cnt = 0;
    for (int i = 0; i < n; ++i) {
      spent += (offers[i].first - offers[i].second) * z.times[i];
      cnt += z.times[i];
    }
    assert(U(start) - spent == z.remaining && cnt == z.exchanges);
    ++checks;
    V a(n);
    std::multiset<double> bag;
    for (auto &x : a) {
      x = 1 + g() % 20;
      bag.insert(x);
    }
    int ops = g() % 35;
    for (int j = 0; j < ops; ++j) {
      auto p = std::prev(bag.end());
      double x = *p;
      bag.erase(p);
      bag.insert(x / 2);
      bag.insert(x / 2);
    }
    U rank = 1 + g() % bag.size();
    auto s = longest_halving_order_statistic(a, ops, rank);
    assert(std::ldexp(double(s.odd), s.exponent) == *std::next(bag.rbegin(), int(rank) - 1));
    ++checks;
    int x = int(g() % 15) - 7, d = int(g() % 13) - 6;
    auto r = progression_subset_sum_intervals(n, x, d);
    std::set<I> sums, replay;
    for (int m = 0; m < (1 << n); ++m) {
      I q = 0;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          q += x + i * d;
        }
      }
      sums.insert(q);
    }
    for (auto &[rem, intervals] : r.quotients) {
      for (auto [l, h] : intervals) {
        for (I q = l; q <= h; ++q) {
          replay.insert(rem + q * r.step);
        }
      }
    }
    assert(replay == sums && r.distinct == sums.size());
    ++checks;
    int N = g() % 20, radix = 2 + g() % 10, first = g() % 100, step = g() % 20, mod = 1 + g() % 500;
    I state = 0;
    for (int j = 0; j < N; ++j) {
      int v = first + j * step, p = radix;
      while (p <= v) {
        p *= radix;
      }
      state = (state * p + v) % mod;
    }
    assert(concatenated_progression_residue(N, first, step, mod, radix) == U(state));
    ++checks;
    I target = std::accumulate(a.begin(), a.end(), I(0)) + g() % 22;
    I best = target;
    for (int mask = 1; mask < 1 << n; ++mask) {
      int k = std::popcount(unsigned(mask)), sum = 0;
      for (int j = 0; j < n; ++j) {
        if (mask >> j & 1) {
          sum += a[j];
        }
      }
      if ((target - sum) % k == 0) {
        best = std::min(best, (target - sum) / k);
      }
    }
    auto choice = subset_growth_target_time(a, target);
    assert(choice && choice->time == best && choice->start + choice->time * choice->rate == target);
    ++checks;
  }
  for (int it = 0; it < 300; ++it) {
    std::array<int, 9> cost{};
    for (int i = 0; i < 3; ++i) {
      cost[g() % 9] = 1 + g() % 4;
    }
    int budget = g() % 9;
    std::optional<std::string> best;
    std::string s;
    auto rec = [&](auto &&self, int left) -> void {
      if (!left && !s.empty()) {
        if (!best || s.size() > best->size() || (s.size() == best->size() && s > *best)) {
          best = s;
        }
        return;
      }
      for (int i = 0; i < 9; ++i) {
        if (cost[i] && cost[i] <= left) {
          s.push_back(char('1' + i));
          self(self, left - cost[i]);
          s.pop_back();
        }
      }
    };
    rec(rec, budget);
    assert(exact_cost_largest_numeral(cost, budget) == best);
    ++checks;
  }
  for (int it = 0; it < 430; ++it) {
    int n = 1 + g() % 4;
    V a(3 * n);
    for (int &x : a) {
      x = int(g() % 4);
    }
    auto calc = [&](auto &&self, V x) -> int {
      if (x.size() == 3) {
        return x[0] == x[1] && x[1] == x[2];
      }
      int best = 0;
      for (int i = 0; i < 5; ++i) {
        for (int j = i + 1; j < 5; ++j) {
          V left{x[i], x[j]}, gone;
          for (int k = 0; k < 5; ++k) {
            if (k != i && k != j) {
              gone.push_back(x[k]);
            }
          }
          left.insert(left.end(), x.begin() + 5, x.end());
          best = std::max(best, (gone[0] == gone[1] && gone[1] == gone[2]) + self(self, left));
        }
      }
      return best;
    };
    assert(five_card_triple_harvest(a) == calc(calc, a));
    ++checks;
  }
  for (int t = 0; t < 160; ++t) {
    int n = 1 + g() % 7;
    V a(n);
    for (int &x : a) {
      x = g() % 8;
    }
    I sum = 0;
    int sz = 1 << n;
    for (int start = 0; start < sz; ++start) {
      using E = std::pair<int, int>;
      std::priority_queue<E, std::vector<E>, std::greater<E>> q;
      V dist(sz, 100000);
      dist[start] = 0;
      q.emplace(0, start);
      while (!q.empty()) {
        auto [d, m] = q.top();
        q.pop();
        if (d != dist[m]) {
          continue;
        }
        int count = std::popcount(unsigned(m));
        for (int i = 0; i < n; ++i) {
          int nx = m ^ (1 << i), w = d + count * a[i];
          if (w < dist[nx]) {
            dist[nx] = w;
            q.emplace(w, nx);
          }
        }
      }
      sum += dist[0];
    }
    assert(mismatch_weighted_flip_aggregate(a) == sum * sz % 1000000007);
    ++checks;
  }
  U max = std::numeric_limits<U>::max();
  assert(repeated_bottle_exchange_plan(max, {{1, 0}}).exchanges == max);
  assert(concatenated_progression_residue(1, max, 5, 4294967295U) == max % 4294967295U);
  assert(concatenated_progression_residue(max, 0, 0, 7) == 0);
  {
    assert(repeated_bottle_exchange_plan(5, {{5, 1}, {4, 3}, {3, 1}}).exchanges == 3);
  }
  ++samples;
  {
    assert(repeated_bottle_exchange_plan(3, {{5, 1}, {5, 1}, {4, 2}}).exchanges == 0);
  }
  ++samples;
  {
    assert(repeated_bottle_exchange_plan(415, {{327, 299},
                                               {413, 396},
                                               {99, 67},
                                               {108, 51},
                                               {195, 98},
                                               {262, 180},
                                               {250, 175},
                                               {234, 187}})
               .exchanges == 11);
  }
  ++samples;
  {
    assert(progression_subset_sum_intervals(3, 4, 2).distinct == 8);
  }
  ++samples;
  {
    assert(progression_subset_sum_intervals(2, 3, -3).distinct == 2);
  }
  ++samples;
  {
    assert(progression_subset_sum_intervals(100, 14, 20).distinct == 49805);
  }
  ++samples;
  {
    assert(concatenated_progression_residue(5, 3, 4, 10007) == 5563);
  }
  ++samples;
  {
    assert(concatenated_progression_residue(4, 8, 1, 1000000) == 891011);
  }
  ++samples;
  {
    assert(concatenated_progression_residue(107, 10000000000007, 1000000000000007, 998244353) ==
           39122908);
  }
  ++samples;
  {
    std::array<int, 9> c{};
    V costs{2, 5, 5, 4, 5, 6, 3, 7, 6};
    for (int d : V{3, 7, 8, 4}) {
      c[d - 1] = costs[d - 1];
    }
    assert(exact_cost_largest_numeral(c, 20).value() == "777773");
  }
  ++samples;
  {
    std::array<int, 9> c{};
    V costs{2, 5, 5, 4, 5, 6, 3, 7, 6};
    for (int d : V{9, 8, 7, 6, 5, 4, 3, 2, 1}) {
      c[d - 1] = costs[d - 1];
    }
    assert(exact_cost_largest_numeral(c, 101).value() ==
           "71111111111111111111111111111111111111111111111111");
  }
  ++samples;
  {
    std::array<int, 9> c{};
    V costs{2, 5, 5, 4, 5, 6, 3, 7, 6};
    for (int d : V{5, 4, 6}) {
      c[d - 1] = costs[d - 1];
    }
    assert(exact_cost_largest_numeral(c, 15).value() == "654");
  }
  ++samples;
  {
    assert(subset_growth_target_time({3, 6, 8}, 9999999999LL)->time == 4999999994LL);
  }
  ++samples;
  {
    assert(subset_growth_target_time({1}, 1000000000000000000LL)->time == 999999999999999999LL);
  }
  ++samples;
  {
    assert(five_card_triple_harvest({1, 2, 1, 2, 2, 1}) == 2);
  }
  ++samples;
  {
    assert(five_card_triple_harvest({1, 1, 2, 2, 3, 3, 3, 2, 1}) == 1);
  }
  ++samples;
  {
    assert(five_card_triple_harvest({1, 1, 2, 2, 2, 3, 3, 3, 1}) == 3);
  }
  ++samples;
  {
    assert(mismatch_weighted_flip_aggregate({1000000000}) == 999999993);
  }
  ++samples;
  {
    assert(mismatch_weighted_flip_aggregate({5, 8}) == 124);
  }
  ++samples;
  {
    assert(mismatch_weighted_flip_aggregate({52, 67, 72, 25, 79}) == 269312);
  }
  ++samples;
  auto half1 = longest_halving_order_statistic({40, 20, 30}, 4, 5),
       half2 = longest_halving_order_statistic({1, 2, 3, 4, 5, 6, 7, 8, 9, 10}, 100, 50);
  assert(std::ldexp(double(half1.odd), half1.exponent) == 10 &&
         std::ldexp(double(half2.odd), half2.exponent) == 0.5);
  ++samples;
  assert(exact_cost_largest_numeral({4, 3, 2, 5, 6, 7, 2, 5, 5}, 9) == "7772" &&
         exact_cost_largest_numeral({7, 6, 5, 5, 5, 6, 8, 7, 8}, 12) == "85" &&
         !exact_cost_largest_numeral({2, 4, 6, 2, 4, 6, 4, 4, 4}, 5));
  samples += 3;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

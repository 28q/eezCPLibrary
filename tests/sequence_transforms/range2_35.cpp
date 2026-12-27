#include "daily/algorithm/DistinctAdjacentSumOutcomes.hpp"
#include "daily/algorithm/LongestIncreasingParticipation.hpp"
#include "daily/algorithm/RangeAddPairedDotIndex.hpp"
#include "daily/algorithm/SubarrayResidueEndingSums.hpp"
#include "daily/algorithm/BestAffinePickOrder.hpp"
#include "daily/algorithm/SignedIntervalHitRewards.hpp"
#include "daily/algorithm/IntervalWeightExactKnapsack.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using A = std::array<int, 3>;
using I = std::int64_t;
using P = std::pair<int, int>;
int main() {
  std::mt19937 g(351420);
  int checks = 0, samples = 0;
  for (int t = 0; t < 630; ++t) {
    int n = g() % 10, m = 1 + g() % 35;
    V a(n);
    for (int &x : a) {
      x = int(g() % 5) - 2;
    }
    std::set<V> all{a};
    std::queue<V> q;
    q.push(a);
    while (!q.empty()) {
      auto b = q.front();
      q.pop();
      for (int i = 1; i < (int)b.size(); ++i) {
        auto c = b;
        c[i - 1] += c[i];
        c.erase(c.begin() + i);
        if (all.insert(c).second) {
          q.push(c);
        }
      }
    }
    assert(distinct_adjacent_sum_outcomes(a, m) == (int)(all.size() % m));
    ++checks;
  }
  for (int t = 0; t < 740; ++t) {
    int n = g() % 12;
    V a(n), cnt(n), rank(n);
    for (int &x : a) {
      x = int(g() % 8) - 4;
    }
    int best = 0, count = 0;
    for (int s = 0; s < (1 << n); ++s) {
      int k = 0, last = -1;
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (s >> i & 1) {
          if (last >= 0 && a[last] >= a[i]) {
            ok = false;
          }
          last = i;
          ++k;
        }
      }
      if (!ok) {
        continue;
      }
      if (last >= 0) {
        rank[last] = std::max(rank[last], k);
      }
      if (k > best) {
        best = k;
        std::fill(cnt.begin(), cnt.end(), 0);
        count = 0;
      }
      if (k == best) {
        ++count;
        for (int i = 0; i < n; ++i) {
          cnt[i] += s >> i & 1;
        }
      }
    }
    auto q = longest_increasing_participation(a);
    assert(q.length == best && q.rank == rank);
    for (int i = 0; i < n; ++i) {
      assert(q.kind[i] == (cnt[i] == 0 ? 0 : cnt[i] == count ? 2 : 1));
    }
    ++checks;
  }
  for (int t = 0; t < 240; ++t) {
    int n = 1 + g() % 10, mod = t % 8 ? 1 + g() % 113 : INT32_MAX;
    V a(n), b(n);
    for (int &i : a) {
      i = int(g() % 25) - 12;
    }
    for (int &i : b) {
      i = int(g() % 25) - 12;
    }
    RangeAddPairedDotIndex p(a, b, mod);
    auto norm = [&](I x) {
      x %= mod;
      return int(x < 0 ? x + mod : x);
    };
    for (int k = 0; k < 12; ++k) {
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          I s = 0;
          for (int i = l; i < r; ++i) {
            s = (s + I(a[i]) * b[i]) % mod;
          }
          assert(p.dot(l, r) == norm(s));
          ++checks;
        }
      }
      int l = g() % n, r = l + 1 + g() % (n - l), x = t % 7 ? int(g() % 15) - 7 : INT32_MAX - 1,
          y = t % 5 ? int(g() % 15) - 7 : INT32_MIN;
      p.add(l, r, x, y);
      for (int i = l; i < r; ++i) {
        a[i] = norm(I(a[i]) + x);
        b[i] = norm(I(b[i]) + y);
      }
    }
  }
  for (int t = 0; t < 850; ++t) {
    int n = g() % 15, m = 1 + g() % 22;
    V a(n);
    for (int &x : a) {
      x = int(g() % 75) - 38;
    }
    std::vector<I> exp(n);
    for (int r = 0; r < n; ++r) {
      for (int l = 0; l <= r; ++l) {
        I s = std::accumulate(a.begin() + l, a.begin() + r + 1, I(0));
        exp[r] += (s % m + m) % m;
      }
    }
    assert(subarray_residue_ending_sums(a, m) == exp);
    ++checks;
  }
  for (int t = 0; t < 450; ++t) {
    int n = g() % 8, k = g() % (n + 2);
    std::vector<P> a(n);
    for (auto &[x, y] : a) {
      x = 1 + g() % 4;
      y = g() % 6;
    }
    I best = -1;
    auto rec = [&](auto &&self, int mask, int left, I v) -> void {
      if (!left) {
        best = std::max(best, v);
        return;
      }
      for (int i = 0; i < n; ++i) {
        if (!(mask >> i & 1)) {
          self(self, mask | (1 << i), left - 1, I(a[i].first) * v + a[i].second);
        }
      }
    };
    rec(rec, 0, k, 1);
    assert(best_affine_pick_order(a, k).value_or(-1) == best);
    ++checks;
  }
  bool over = false;
  try {
    (void)best_affine_pick_order({{INT32_MAX, 0}, {INT32_MAX, 0}, {INT32_MAX, 0}}, 3);
  } catch (const std::overflow_error &) {
    over = true;
  }
  assert(over);
  for (int t = 0; t < 770; ++t) {
    int n = g() % 10, m = n ? g() % 15 : 0;
    std::vector<A> intervals;
    for (int j = 0; j < m; ++j) {
      int l = g() % n, r = l + 1 + g() % (n - l);
      intervals.push_back({l, r, int(g() % 17) - 8});
    }
    auto score = [&](int mask) {
      I v = 0;
      for (auto [l, r, s] : intervals) {
        bool ok = false;
        for (int i = l; i < r; ++i) {
          if (mask >> i & 1) {
            ok = true;
          }
        }
        if (ok) {
          v += s;
        }
      }
      return v;
    };
    I best = 0;
    for (int s = 0; s < (1 << n); ++s) {
      best = std::max(best, score(s));
    }
    auto p = signed_interval_hit_rewards(n, intervals);
    int s = 0;
    for (int i : p.points) {
      assert(i >= 0 && i < n && !(s >> i & 1));
      s |= 1 << i;
    }
    assert(score(s) == best && p.score == best);
    ++checks;
  }
  for (int t = 0; t < 500; ++t) {
    int n = g() % 7, w = g() % 15;
    std::vector<A> a;
    for (int i = 0; i < n; ++i) {
      int l = g() % 6, r = l + g() % 4;
      a.push_back({l, r, int(g() % 16) - 6});
    }
    I best = INT64_MIN;
    auto rec = [&](auto &&self, int i, int wt, I val) -> void {
      if (wt > w) {
        return;
      }
      if (i == n) {
        if (wt == w) {
          best = std::max(best, val);
        }
        return;
      }
      self(self, i + 1, wt, val);
      auto [l, r, v] = a[i];
      for (int j = l; j <= r; ++j) {
        self(self, i + 1, wt + j, val + v);
      }
    };
    rec(rec, 0, 0, 0);
    assert(interval_weight_exact_knapsack(a, w).value_or(INT64_MIN) == best);
    ++checks;
  }
  assert(distinct_adjacent_sum_outcomes({1, -1, 1}) == 4);
  ++samples;
  assert(
      distinct_adjacent_sum_outcomes({377914575, -275478149, 0, -444175904, 719654053, -254224494,
                                      -123690081, 377914575, -254224494, -21253655}) == 321);
  ++samples;
  {
    auto z = longest_increasing_participation({2, 1, 4, 5, 3});
    V good;
    for (int i = 0; i < 5; ++i) {
      if (z.kind[i]) {
        good.push_back(i + 1);
      }
    }
    assert((good == V{1, 2, 3, 4}));
  }
  ++samples;
  {
    auto z = longest_increasing_participation({2, 5, 3, 4, 3, 4});
    V good;
    for (int i = 0; i < 6; ++i) {
      if (z.kind[i]) {
        good.push_back(i + 1);
      }
    }
    assert((good == V{1, 3, 4, 5, 6}));
  }
  {
    auto z = longest_increasing_participation({10000, 1000, 100, 1, 10});
    V good;
    for (int i = 0; i < 5; ++i) {
      if (z.kind[i]) {
        good.push_back(i + 1);
      }
    }
    assert((good == V{4, 5}));
  }
  ++samples;
  {
    RangeAddPairedDotIndex p({1, 3, 5, 6, 8}, {3, 1, 2, 1, 2});
    assert(p.dot(0, 3) == 16);
    p.add(1, 5, 3, 0);
    assert(p.dot(0, 3) == 25);
    p.add(0, 3, 1, 0);
    p.add(4, 5, 0, 2);
    assert(p.dot(0, 5) == 84);
  }
  ++samples;
  {
    RangeAddPairedDotIndex p({1000000000, 1000000000}, {1000000000, 1000000000});
    assert(p.dot(0, 1) == 716070898);
    p.add(1, 2, 1000000000, 0);
    assert(p.dot(0, 2) == 151723988);
  }
  ++samples;
  {
    auto q = subarray_residue_ending_sums({2, 5, 0}, 4);
    assert(std::accumulate(q.begin(), q.end(), I(0)) == 10LL);
  }
  ++samples;
  {
    auto q = subarray_residue_ending_sums({320, 578, 244, 604, 145, 839, 156, 857, 556, 400}, 100);
    assert(std::accumulate(q.begin(), q.end(), I(0)) == 2736LL);
  }
  ++samples;
  assert(best_affine_pick_order({{2, 3}, {1, 5}, {4, 2}}, 2) == 26LL);
  ++samples;
  assert(best_affine_pick_order({{48, 40},
                                 {34, 22},
                                 {24, 37},
                                 {45, 40},
                                 {48, 31},
                                 {49, 44},
                                 {45, 40},
                                 {44, 6},
                                 {35, 22},
                                 {39, 28}},
                                3) == 216223LL);
  ++samples;
  assert(signed_interval_hit_rewards(5, {{0, 3, 10}, {1, 4, -10}, {2, 5, 10}}).score == 20LL);
  ++samples;
  assert(
      signed_interval_hit_rewards(3, {{0, 3, 100}, {0, 1, -10}, {1, 2, -20}, {2, 3, -30}}).score ==
      90LL);
  ++samples;
  assert(signed_interval_hit_rewards(1, {{0, 1, -10}}).score == 0LL);
  ++samples;
  assert(signed_interval_hit_rewards(1, {{0, 1, 1000000000},
                                         {0, 1, 1000000000},
                                         {0, 1, 1000000000},
                                         {0, 1, 1000000000},
                                         {0, 1, 1000000000}})
             .score == 5000000000LL);
  ++samples;
  assert(signed_interval_hit_rewards(6, {{4, 5, 3},
                                         {0, 1, 10},
                                         {0, 6, -8},
                                         {2, 6, 5},
                                         {2, 4, 9},
                                         {4, 5, -2},
                                         {0, 3, -6},
                                         {3, 6, -7}})
             .score == 10LL);
  ++samples;
  assert(interval_weight_exact_knapsack({{30, 40, 120}, {30, 40, 30}, {30, 40, 1500}, {30, 40, 40}},
                                        100)
             .value_or(-1) == 1660LL);
  ++samples;
  assert(interval_weight_exact_knapsack(
             {{13, 15, 31415}, {12, 13, 92653}, {29, 33, 58979}, {95, 98, 32384}}, 100)
             .value_or(-1) == -1LL);
  ++samples;
  assert(interval_weight_exact_knapsack({{1000, 1000, 1000000000},
                                         {1000, 1000, 1000000000},
                                         {1000, 1000, 1000000000},
                                         {1000, 1000, 1000000000},
                                         {1000, 1000, 1000000000}},
                                        5000)
             .value_or(-1) == 5000000000LL);
  ++samples;
  assert(
      interval_weight_exact_knapsack(
          {{4539, 6002, 485976}, {1819, 5162, 457795}, {1854, 2246, 487643}, {1023, 4733, 393530},
           {1052, 6274, 289577}, {1874, 2436, 167747}, {1457, 4248, 452660}, {2103, 4189, 174955},
           {3057, 5061, 319316}, {4898, 4953, 394627}, {1313, 2880, 154687}, {1274, 1364, 259598},
           {3866, 5844, 233027}, {1163, 5036, 386223}, {1234, 4630, 155972}, {2845, 4978, 442858},
           {3168, 5368, 171601}, {3708, 4407, 394899}, {3924, 4122, 428313}, {2112, 4169, 441976}},
          10000)
          .value_or(-1) == 2727026LL);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

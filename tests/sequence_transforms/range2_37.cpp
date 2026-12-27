#include "daily/algorithm/PeriodicModularRiseIndex.hpp"
#include "daily/algorithm/MatchingHeightPairs.hpp"
#include "daily/algorithm/IntervalStepWalkCounts.hpp"
#include "daily/algorithm/NeighborDistinctFaceChoices.hpp"
#include "daily/algorithm/RepeatedPrefixWalkEnvelope.hpp"
#include "daily/algorithm/AdjacentColorRepeatDistribution.hpp"
#include "daily/algorithm/FixedPickResidueMaxima.hpp"
#include "daily/algorithm/AdaptiveAttemptBudget.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <cmath>
#include <bit>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using A = std::array<int, 3>;
int main() {
  std::mt19937 g(375239);
  int checks = 0, samples = 0;
  for (int t = 0; t < 560; ++t) {
    int d = 1 + g() % 8, m = 1 + g() % 12;
    V a(d);
    for (int &z : a) {
      z = int(g() % 37) - 18;
    }
    PeriodicModularRiseIndex f(a, m);
    for (int x = -10; x <= 10; ++x) {
      int rem = (x % m + m) % m, cnt = 0;
      for (int n = 1; n < 45; ++n) {
        assert(f.count(n, x) == cnt);
        ++checks;
        int nxt = ((rem + a[(n - 1) % d]) % m + m) % m;
        cnt += rem < nxt;
        rem = nxt;
      }
    }
  }
  for (int t = 0; t < 1200; ++t) {
    int n = 1 + g() % 6, x = g() % 5;
    V u(n), d(n);
    for (int j = 0; j < n; ++j) {
      u[j] = g() % 5;
      d[j] = g() % 5;
    }
    auto q = matching_height_pairs(u, d, x);
    I best = -1, s = 0;
    for (int i = 0; i < n; ++i) {
      assert(0 <= q.upper[i] && q.upper[i] <= u[i] && 0 <= q.lower[i] && q.lower[i] <= d[i] &&
             q.upper[i] + q.lower[i] == q.height);
      if (i) {
        assert(std::abs(q.upper[i] - q.upper[i - 1]) <= x);
      }
      s += u[i] + d[i];
    }
    auto dfs = [&](auto &&self, int i, int last, int H) -> void {
      if (i == n) {
        best = std::max<I>(best, H);
        return;
      }
      for (int v = 0; v <= u[i]; ++v) {
        if (H - v >= 0 && H - v <= d[i] && (i == 0 || std::abs(v - last) <= x)) {
          self(self, i + 1, v, H);
        }
      }
    };
    for (int H = 0; H <= 8; ++H) {
      dfs(dfs, 0, 0, H);
    }
    assert(q.height == best && q.removed == s - best * n);
    ++checks;
  }
  for (int t = 0; t < 1300; ++t) {
    int n = g() % 32, m = 1 + g() % 20;
    std::vector<std::pair<int, int>> a;
    std::set<int> legs;
    for (int j = g() % 8; j; --j) {
      int l = 1 + g() % 10, r = l + g() % 4;
      a.emplace_back(l, r);
      for (int x = l; x <= r; ++x) {
        legs.insert(x);
      }
    }
    V v(n);
    if (n) {
      v[0] = 1 % m;
    }
    for (int i = 0; i < n; ++i) {
      for (int z : legs) {
        if (i + z < n) {
          v[i + z] = (v[i] + v[i + z]) % m;
        }
      }
    }
    assert(interval_step_walk_counts(n, a, m) == v);
    ++checks;
  }
  for (int t = 0; t < 900; ++t) {
    int n = g() % 12, m = 1 + g() % 1000;
    std::vector<std::array<int, 2>> a(n);
    for (auto &b : a) {
      for (int &z : b) {
        z = int(g() % 5) - 2;
      }
    }
    int cnt = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      bool good = true;
      for (int i = 1; i < n; ++i) {
        if (a[i][mask >> i & 1] == a[i - 1][(mask >> (i - 1)) & 1]) {
          good = false;
        }
      }
      cnt += good;
    }
    assert(cnt % m == neighbor_distinct_face_choices(a, m));
    ++checks;
  }
  for (int t = 0; t < 900; ++t) {
    int n = g() % 25;
    V a(n);
    for (int &v : a) {
      v = int(g() % 31) - 15;
    }
    I pos = 0, lo = 0, hi = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j <= i; ++j) {
        pos += a[j];
        lo = std::min(lo, pos);
        hi = std::max(hi, pos);
      }
    }
    auto q = repeated_prefix_walk_envelope(a);
    assert(q.low == lo && q.high == hi && q.final == pos);
    ++checks;
  }
  for (int n = 1; n <= 8; ++n) {
    for (int c = 0; c <= 5; ++c) {
      V hist(n);
      auto run = [&](auto &&self, int i, int last, int k) -> void {
        if (i == n) {
          ++hist[k];
          return;
        }
        for (int x = 0; x < c; ++x) {
          self(self, i + 1, x, k + (x == last));
        }
      };
      run(run, 0, -1, 0);
      assert(hist == adjacent_color_repeat_distribution(n, c));
      ++checks;
    }
  }
  for (int t = 0; t < 900; ++t) {
    int n = g() % 12, k = g() % (n + 1), d = 1 + g() % 9;
    V a(n);
    for (int &v : a) {
      v = int(g() % 19) - 9;
    }
    std::vector<std::optional<I>> b(d);
    for (unsigned s = 0; s < (1u << n); ++s) {
      if (std::popcount(s) == k) {
        I sum = 0;
        for (int i = 0; i < n; ++i) {
          if (s >> i & 1) {
            sum += a[i];
          }
        }
        int r = int((sum % d + d) % d);
        if (!b[r] || sum > *b[r]) {
          b[r] = sum;
        }
      }
    }
    assert(b == fixed_pick_residue_maxima(a, k, d));
    ++checks;
  }
  for (int t = 0; t < 220; ++t) {
    int n = g() % 3, B = g() % 6;
    std::vector<A> a(n);
    for (auto &u : a) {
      u = {int(g() % 10), 1 + int(g() % 3), int(g() % 101)};
    }
    std::vector<bool> seen(n);
    auto dfs = [&](auto &&self, int cash) -> long double {
      long double best = 0;
      for (int i = 0; i < n; ++i) {
        if (!seen[i] && cash >= a[i][1]) {
          auto [v, c, p] = a[i];
          auto fail = self(self, cash - c);
          seen[i] = true;
          auto win = v + self(self, cash - c);
          seen[i] = false;
          best = std::max(best, fail + (win - fail) * p / 100);
        }
      }
      return best;
    };
    assert(std::abs(dfs(dfs, B) - adaptive_attempt_budget(a, B)) < 1e-12L);
    ++checks;
  }

  assert(PeriodicModularRiseIndex({3, 1, 4}, 2).count(5, 3) == 1);
  ++samples;
  assert(PeriodicModularRiseIndex({27, 18, 28, 18, 28, 46, 1000000000}, 7).count(1000000000, 1) ==
         224489796);
  assert(PeriodicModularRiseIndex({27, 18, 28, 18, 28, 46, 1000000000}, 10).count(1000000000, 2) ==
         214285714);
  assert(PeriodicModularRiseIndex({27, 18, 28, 18, 28, 46, 1000000000}, 12).count(1000000000, 3) ==
         559523809);
  ++samples;
  assert(matching_height_pairs({3, 4, 5, 2}, {1, 1, 9, 6}, 3).removed == 15LL);
  ++samples;
  assert(matching_height_pairs({3, 3, 3, 3}, {3, 3, 3, 3}, 1000000000).removed == 0LL);
  ++samples;
  assert(matching_height_pairs({1000000000, 1000000000, 1000000000, 1},
                               {1000000000, 1000000000, 1000000000, 1}, 1)
             .removed == 5999999994LL);
  ++samples;
  assert(matching_height_pairs(
             {748, 586, 972, 432, 408, 138, 656, 632, 984, 404, 155, 832, 353, 387, 567},
             {169, 329, 529, 519, 587, 249, 114, 299, 755, 772, 506, 854, 465, 374, 385}, 128)
             .removed == 9460LL);
  ++samples;
  assert(interval_step_walk_counts(5, {{1, 1}, {3, 4}}).back() == 4);
  ++samples;
  assert(interval_step_walk_counts(5, {{3, 3}, {5, 5}}).back() == 0);
  ++samples;
  assert(interval_step_walk_counts(5, {{1, 2}}).back() == 5);
  ++samples;
  assert(interval_step_walk_counts(60, {{5, 8}, {1, 3}, {10, 15}}).back() == 221823067);
  ++samples;
  assert(neighbor_distinct_face_choices({{1, 2}, {4, 2}, {3, 4}}) == 4);
  ++samples;
  assert(neighbor_distinct_face_choices({{1, 5}, {2, 6}, {3, 7}, {4, 8}}) == 16);
  ++samples;
  assert(neighbor_distinct_face_choices({{877914575, 602436426},
                                         {861648772, 623690081},
                                         {476190629, 262703497},
                                         {971407775, 628894325},
                                         {822804784, 450968417},
                                         {161735902, 822804784},
                                         {161735902, 822804784},
                                         {822804784, 161735902}}) == 48);
  ++samples;
  assert(repeated_prefix_walk_envelope({2, -1, -2}).high == 5);
  ++samples;
  assert(repeated_prefix_walk_envelope({-2, 1, 3, -1, -1}).high == 2);
  ++samples;
  assert(repeated_prefix_walk_envelope({-1000, -1000, -1000, -1000, -1000}).high == 0);
  ++samples;
  assert(fixed_pick_residue_maxima({1, 2, 3, 4}, 2, 2)[0].value_or(-1) == 6);
  ++samples;
  assert(fixed_pick_residue_maxima({1, 3, 5}, 1, 2)[0].value_or(-1) == -1);
  ++samples;
  assert(std::abs(adaptive_attempt_budget({{100, 1, 50}, {200, 1, 20}, {1000, 1, 1}}, 2) - 95.0L) <
         1e-8L);
  ++samples;
  assert(std::abs(adaptive_attempt_budget({{100, 3, 50}, {100, 2, 50}}, 7) - 125.0L) < 1e-8L);
  ++samples;
  assert(std::abs(adaptive_attempt_budget(
                      {{500, 9, 57}, {300, 4, 8}, {300, 3, 32}, {300, 7, 99}, {100, 8, 69}}, 32) -
                  953.976967020096L) < 1e-8L);
  ++samples;
  assert(std::abs(adaptive_attempt_budget({{100, 1, 100},
                                           {200, 2, 90},
                                           {300, 3, 80},
                                           {400, 4, 60},
                                           {450, 5, 50},
                                           {525, 6, 30},
                                           {650, 7, 1}},
                                          78) -
                  1976.2441416041121021L) < 1e-8L);
  ++samples;
  {
    auto a = adjacent_color_repeat_distribution(3, 2);
    I v = 0;
    for (int j = 0; j <= 1; ++j) {
      v = (v + a[j]) % 998244353;
    }
    assert(v == 6);
  }
  ++samples;
  {
    auto a = adjacent_color_repeat_distribution(100, 100);
    I v = 0;
    for (int j = 0; j <= 0; ++j) {
      v = (v + a[j]) % 998244353;
    }
    assert(v == 73074801);
  }
  ++samples;
  {
    auto a = adjacent_color_repeat_distribution(60522, 114575);
    I v = 0;
    for (int j = 0; j <= 7559; ++j) {
      v = (v + a[j]) % 998244353;
    }
    assert(v == 479519525);
  }
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

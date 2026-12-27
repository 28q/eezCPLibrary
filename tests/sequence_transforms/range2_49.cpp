#include "daily/algorithm/PeriodicDuplicateStackErasure.hpp"
#include "daily/algorithm/ChangingCrossPairMaximumSums.hpp"
#include "daily/algorithm/SelectedSubarraySumBitAnd.hpp"
#include "daily/algorithm/ConservedLowerBoundRepairs.hpp"
#include "daily/algorithm/IncrementMultipleCoverage.hpp"
#include "daily/algorithm/RightFusionDistanceTotal.hpp"
#include "daily/algorithm/FixedBracketRatingProbabilities.hpp"
#include "daily/algorithm/NonincreasingGapSubsequenceLengths.hpp"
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
  std::mt19937 g(49112);
  int checks = 0, samples = 0;
  for (int it = 0; it < 800; it++) {
    int n = 1 + g() % 9, k = g() % 15;
    V a(n), b(n);
    for (int &x : a) {
      x = int(g() % 8) - 3;
    }
    for (int &x : b) {
      x = int(g() % 9) - 4;
    }
    V st;
    for (int j = 0; j < k; j++) {
      for (int x : a) {
        auto p = std::find(st.begin(), st.end(), x);
        if (p == st.end()) {
          st.push_back(x);
        } else {
          st.erase(p, st.end());
        }
      }
    }
    assert(st == periodic_duplicate_stack_erasure(a, k));
    ++checks;
    int best = n + 1;
    for (int mask = 0; mask < (1 << n); mask++) {
      int extra = 0;
      bool ok = true;
      for (int j = 0; j < n; j++) {
        if (mask >> j & 1) {
          extra += a[j] - b[j];
        } else if (a[j] < b[j]) {
          ok = false;
        }
      }
      if (ok && extra >= 0) {
        best = std::min(best, int(std::popcount(unsigned(mask))));
      }
    }
    auto p = conserved_lower_bound_repairs(a, b);
    assert(bool(p) == (best <= n));
    if (p) {
      int hits = 0;
      assert(std::accumulate(a.begin(), a.end(), 0) ==
             std::accumulate(p->values.begin(), p->values.end(), 0));
      for (int j = 0; j < n; j++) {
        assert(p->values[j] >= b[j]);
        if (p->values[j] != a[j]) {
          hits++;
        }
      }
      assert(hits == best && int(p->changed.size()) == best);
    }
    ++checks;
    V want(n);
    for (int mask = 1; mask < (1 << n); mask++) {
      int last = -1, delta = 100, size = 0;
      bool ok = true;
      for (int j = 0; j < n; j++) {
        if (mask >> j & 1) {
          ++size;
          if (last >= 0) {
            int d = std::abs(a[j] - a[last]);
            if (d > delta) {
              ok = false;
            }
            delta = d;
          }
          last = j;
        }
      }
      if (ok) {
        want[last] = std::max(want[last], size);
      }
    }
    assert(want == nonincreasing_gap_subsequence_lengths(a));
    checks += n;
  }
  for (int t = 0; t < 160; t++) {
    int n = 1 + g() % 5, m = 1 + g() % 6;
    V a(n), b(m);
    std::vector<CrossMaxUpdate> updates;
    std::vector<I> want;
    for (int i = 0; i < 30; i++) {
      int side = g() % 2;
      V &v = side ? b : a;
      int j = g() % v.size(), y = g() % 20;
      updates.push_back({side, j, y});
      v[j] = y;
      I cost = 0;
      for (int x : a) {
        for (int z : b) {
          cost += std::max(x, z);
        }
      }
      want.push_back(cost);
    }
    assert(want == changing_cross_pair_maximum_sums(n, m, updates));
    checks += 30;
  }
  for (int t = 0; t < 220; t++) {
    int n = 1 + g() % 4;
    V a(n);
    for (int &x : a) {
      x = g() % 9;
    }
    std::vector<U> vals;
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
        vals.push_back(std::accumulate(a.begin() + l, a.begin() + r, U(0)));
      }
    }
    int k = 1 + g() % vals.size();
    U best = 0;
    for (int m = 0; m < (1 << vals.size()); m++) {
      if (std::popcount(unsigned(m)) == k) {
        U v = ~U(0);
        for (int j = 0; j < int(vals.size()); j++) {
          if (m >> j & 1) {
            v &= vals[j];
          }
        }
        best = std::max(best, v);
      }
    }
    auto q = selected_subarray_sum_bit_and(a, k);
    assert(q.mask == best && int(q.intervals.size()) == k);
    std::set<std::pair<int, int>> seen;
    U v = ~U(0);
    for (auto [l, r] : q.intervals) {
      assert(l >= 0 && r <= n && l < r && seen.emplace(l, r).second);
      v &= std::accumulate(a.begin() + l, a.begin() + r, U(0));
    }
    assert(v == best);
    ++checks;
  }
  for (int t = 0; t < 220; t++) {
    std::vector<U> a(1 + g() % 3), targets(g() % 4);
    for (auto &x : a) {
      x = g() % 11;
    }
    for (auto &x : targets) {
      x = 1 + g() % 5;
    }
    U cap = 1;
    for (U x : targets) {
      cap = std::lcm(cap, x);
    }
    U best = cap;
    auto rec = [&](auto &&self, int j, U cost) -> void {
      if (j == int(a.size())) {
        for (U x : targets) {
          if (std::none_of(a.begin(), a.end(), [&](U y) { return y % x == 0; })) {
            return;
          }
        }
        best = std::min(best, cost);
        return;
      }
      U save = a[j];
      for (U v = 0; v + cost <= best; v++) {
        a[j] = save + v;
        self(self, j + 1, cost + v);
      }
      a[j] = save;
    };
    rec(rec, 0, 0);
    assert(increment_multiple_coverage(a, targets) == best);
    ++checks;
  }
  for (int t = 0; t < 110; t++) {
    int n = 1 + g() % 8;
    V x(n), perm(n - 1);
    for (int i = 1; i < n; i++) {
      x[i] = x[i - 1] + 1 + g() % 7;
    }
    std::iota(perm.begin(), perm.end(), 0);
    I actual = 0;
    do {
      std::set<int> ids;
      for (int i = 0; i < n; i++) {
        ids.insert(i);
      }
      for (int j : perm) {
        actual += x[*ids.upper_bound(j)] - x[j];
        ids.erase(j);
      }
    } while (std::next_permutation(perm.begin(), perm.end()));
    assert(right_fusion_distance_total(x) == actual % 1000000007);
    ++checks;
  }
  for (int t = 0; t < 130; t++) {
    int n = 1 << (g() % 4);
    V a(n), ids(n);
    for (int &x : a) {
      x = 1000 + g() % 650;
    }
    std::iota(ids.begin(), ids.end(), 0);
    auto q = fixed_bracket_rating_probabilities(a);
    std::vector<std::vector<long double>> want(q.size(), std::vector<long double>(n));
    auto round = [&](auto &&self, const V &players, int r, long double mass) -> void {
      for (int i : players) {
        want[r][i] += mass;
      }
      if (players.size() == 1) {
        return;
      }
      for (int m = 0; m < (1 << (players.size() / 2)); m++) {
        V w;
        long double p = mass;
        for (int j = 0; 2 * j < int(players.size()); j++) {
          int u = players[2 * j], v = players[2 * j + 1];
          if (m >> j & 1) {
            std::swap(u, v);
          }
          w.push_back(u);
          p /= 1 + std::pow(10.0L, static_cast<long double>(a[v] - a[u]) / 400);
        }
        self(self, w, r + 1, p);
      }
    };
    round(round, ids, 0, 1);
    for (std::size_t j = 0; j < q.size(); j++) {
      for (int i = 0; i < n; i++) {
        assert(std::abs(q[j][i] - want[j][i]) < 1e-11L);
        ++checks;
      }
    }
  }
  assert(periodic_duplicate_stack_erasure({42}, std::numeric_limits<U>::max()) == V{42});
  assert(!increment_multiple_coverage({}, {3}));
  assert(increment_multiple_coverage({}, {}) == 0);
  auto maxgap = [](V a) {
    auto v = nonincreasing_gap_subsequence_lengths(a);
    return *std::max_element(v.begin(), v.end());
  };
  assert(maxgap({16, 6, 3}) == 3 && maxgap({6, 5, 3, 4, 2, 1}) == 4 &&
         maxgap({10, 20, 10, 19, 10, 20}) == 5);
  samples += 3;
  assert(selected_subarray_sum_bit_and({2, 5, 2, 5}, 2).mask == 12 &&
         selected_subarray_sum_bit_and({9, 1, 8, 2, 7, 5, 6, 4}, 4).mask == 32);
  samples += 2;
  {
    assert(periodic_duplicate_stack_erasure({1, 2, 3}, 2ULL) == V({2, 3}));
    ++samples;
  }
  {
    assert(periodic_duplicate_stack_erasure({1, 2, 3, 2, 3}, 10ULL) == V({3}));
    ++samples;
  }
  {
    assert(periodic_duplicate_stack_erasure({1, 1, 2, 2, 3, 3}, 1000000000000ULL) == V({}));
    ++samples;
  }
  {
    assert(periodic_duplicate_stack_erasure({3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5}, 97ULL) ==
           V({9, 2, 6}));
    ++samples;
  }
  {
    assert(
        changing_cross_pair_maximum_sums(2, 2, {{0, 0, 10}, {1, 0, 20}, {1, 1, 5}, {0, 0, 30}}) ==
        std::vector<I>({20LL, 50LL, 55LL, 85LL}));
    ++samples;
  }
  {
    assert(changing_cross_pair_maximum_sums(
               3, 3, {{0, 2, 10}, {1, 0, 7}, {0, 2, 5}, {1, 1, 10}, {1, 0, 1}}) ==
           std::vector<I>({30LL, 44LL, 31LL, 56LL, 42LL}));
    ++samples;
  }
  {
    assert(
        changing_cross_pair_maximum_sums(200000, 200000,
                                         {{1, 112218, 100000000},
                                          {0, 73820, 100000000},
                                          {1, 26401, 100000000},
                                          {0, 73820, 100000000}}) ==
        std::vector<I>({20000000000000LL, 39999900000000LL, 59999800000000LL, 59999800000000LL}));
    ++samples;
  }
  {
    auto p = conserved_lower_bound_repairs({2, 3, 5}, {3, 4, 1});
    assert((p ? int(p->changed.size()) : -1) == 3);
    ++samples;
  }
  {
    auto p = conserved_lower_bound_repairs({2, 3, 3}, {2, 2, 1});
    assert((p ? int(p->changed.size()) : -1) == 0);
    ++samples;
  }
  {
    auto p = conserved_lower_bound_repairs({17, 7, 1}, {25, 6, 14});
    assert((p ? int(p->changed.size()) : -1) == -1);
    ++samples;
  }
  {
    auto p = conserved_lower_bound_repairs(
        {757232153, 372327760, 440075441, 195848680, 354974235, 458054863, 463477172, 740174259,
         615762794, 632963102, 529866931, 64991604},
        {74164189, 98239366, 465611891, 362739947, 147060907, 118867039, 63189252, 78303147,
         501410831, 110823640, 122948912, 572905212});
    assert((p ? int(p->changed.size()) : -1) == 5);
    ++samples;
  }
  {
    assert(increment_multiple_coverage({8ULL, 9ULL, 11ULL}, {3, 4, 5}) == 2ULL);
    ++samples;
  }
  {
    assert(increment_multiple_coverage({14ULL, 11ULL, 59ULL}, {3, 4, 5}) == 1ULL);
    ++samples;
  }
  {
    assert(increment_multiple_coverage({8ULL, 17ULL, 5ULL, 28ULL, 39ULL, 13ULL}, {10, 20, 30}) ==
           3ULL);
    ++samples;
  }
  {
    assert(increment_multiple_coverage({123456789123456789ULL}, {999997, 999998, 999999}) ==
           876537210887543205ULL);
    ++samples;
  }
  {
    assert(right_fusion_distance_total({1, 2, 3}) == 5);
    ++samples;
  }
  {
    assert(right_fusion_distance_total({161735902, 211047202, 430302156, 450968417, 628894325,
                                        707723857, 731963982, 822804784, 880895728, 923078537,
                                        971407775, 982631932}) == 750927044);
    ++samples;
  }
  std::cout << checks << " independent comparisons and " << samples << " official fixtures\n";
}

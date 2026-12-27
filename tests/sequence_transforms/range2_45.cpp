#include "daily/algorithm/CircularNeighborConsensus.hpp"
#include "daily/algorithm/OrderedDifferenceProductTriplet.hpp"
#include "daily/algorithm/EqualMaximumEndpointIntervals.hpp"
#include "daily/algorithm/SubarrayDistinctCountOrder.hpp"
#include "daily/algorithm/DoublingStairWalkCounts.hpp"
#include "daily/algorithm/UnitDifferenceSubsequenceTotals.hpp"
#include "daily/algorithm/SubsetMinimumSpacingSum.hpp"
#include "daily/algorithm/OneSquaredTermMaxSubarray.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using T = std::array<int, 3>;
using U = std::uint64_t;
int main() {
  std::mt19937 gen(450233);
  int checks = 0, samples = 0;
  for (int it = 0; it < 850; ++it) {
    int n = gen() % 11;
    V a(n);
    for (int &x : a) {
      x = int(gen() % 11) - 5;
    }
    auto ring = circular_neighbor_consensus(a);
    std::set<int> values(a.begin(), a.end());
    assert(ring.size() == values.size());
    int o = 0;
    for (int v : values) {
      V cur(n);
      for (int i = 0; i < n; i++) {
        cur[i] = a[i] == v;
      }
      int steps = 0;
      while (std::count(cur.begin(), cur.end(), 0)) {
        V nxt(n);
        for (int i = 0; i < n; i++) {
          nxt[i] = cur[i] || cur[(i + n - 1) % n] || cur[(i + 1) % n];
        }
        cur = nxt;
        ++steps;
      }
      assert(ring[o].value == v && ring[o].rounds == steps);
      ++o;
      ++checks;
    }
    std::optional<I> trip, squared;
    T ti{}, si{};
    for (int i = 0; i < n; i++) {
      for (int j = i + 1; j < n; j++) {
        for (int k = j + 1; k < n; k++) {
          I s = I(a[i] - a[j]) * a[k];
          T x{i, j, k};
          if (!trip || s > *trip) {
            trip = s;
            ti = x;
          }
        }
      }
    }
    auto q = ordered_difference_product_triplet(a);
    assert(bool(q) == bool(trip) && (!q || (q->score == *trip && q->indices == ti)));
    ++checks;
    V ds, eq(n);
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
        auto e = a.begin() + l, f = a.begin() + r;
        std::set<int> distinct(e, f);
        ds.push_back(int(distinct.size()));
        if (a[l] == a[r - 1] && a[l] == *std::max_element(e, f)) {
          ++eq[r - 1];
        }
        for (int j = l; j < r; j++) {
          I s = 0;
          for (int t = l; t < r; t++) {
            s += t == j ? I(a[t]) * a[t] : a[t];
          }
          if (!squared || s > *squared) {
            squared = s;
            si = {l, r, j};
          }
        }
      }
    }
    auto sq = one_squared_term_max_subarray(a);
    assert(bool(sq) == bool(squared) &&
           (!sq || (sq->sum == *squared && T({sq->l, sq->r, sq->squared}) == si)));
    ++checks;
    assert(equal_maximum_endpoint_intervals(a) == eq);
    checks += n;
    SubarrayDistinctCountOrder index(a);
    std::sort(ds.begin(), ds.end());
    for (int k = -1; k <= n + 1; k++) {
      assert(index.count_at_most(k) ==
             std::count_if(ds.begin(), ds.end(), [&](int x) { return x <= k; }));
      ++checks;
    }
    for (int j = 0; j < int(ds.size()); j++) {
      assert(index.kth(j + 1) == ds[j]);
      ++checks;
    }
    assert(!index.kth(0) && !index.kth(I(ds.size()) + 1));
    constexpr I mod = 1000000007;
    I cnt = 0, sum = 0;
    V power(n + 1);
    for (int mask = 1; mask < (1 << n); mask++) {
      V b;
      for (int i = 0; i < n; i++) {
        if (mask >> i & 1) {
          b.push_back(a[i]);
        }
      }
      bool ok = true;
      for (int j = 1; j < int(b.size()); j++) {
        ok = ok && std::abs(b[j] - b[j - 1]) == 1;
      }
      if (ok) {
        cnt++;
        sum += std::accumulate(b.begin(), b.end(), I(0));
      }
      if (b.size() >= 2) {
        int m = 100;
        for (int x = 0; x < int(b.size()); x++) {
          for (int y = 0; y < x; y++) {
            m = std::min(m, std::abs(b[x] - b[y]));
          }
        }
        power[b.size()] += m;
      }
    }
    auto good = unit_difference_subsequence_totals(a);
    assert(good.count == cnt % mod && good.sum == (sum % mod + mod) % mod);
    ++checks;
    for (int k = 2; k <= n; k++) {
      assert(subset_minimum_spacing_sum(a, k) == power[k]);
      ++checks;
    }
  }
  std::array<U, 70> stair{};
  auto dfs = [&](auto &&self, int pos, int up, bool down) -> void {
    if (pos < 0 || pos > 69) {
      return;
    }
    ++stair[pos];
    if (!down && pos > 0) {
      self(self, pos - 1, up, true);
    }
    self(self, pos + (1 << up), up + 1, false);
  };
  dfs(dfs, 1, 0, false);
  for (int i = 0; i < 67; i++) {
    assert(doubling_stair_walk_counts(i) == stair[i]);
    ++checks;
  }
  int mn = std::numeric_limits<int>::min(), mx = std::numeric_limits<int>::max();
  assert(ordered_difference_product_triplet({mn, mx, mn})->score == (I(mn) - mx) * mn);
  assert(one_squared_term_max_subarray({mn, mx})->sum == I(mn) * mn + mx);
  assert(subset_minimum_spacing_sum({mn, mx}, 2) == (I(mx) - mn) % 1000000007);
  assert(doubling_stair_walk_counts(std::numeric_limits<std::uint32_t>::max()) == 33);
  auto circ = [](V a) {
    auto z = circular_neighbor_consensus(a);
    int v = 999;
    for (auto t : z) {
      v = std::min(v, t.rounds);
    }
    return v;
  };
  assert(circ({1, 2, 1, 2}) == 1);
  assert(circ({2, 1, 3, 3, 2}) == 2);
  assert(circ({5, 5, 5, 5}) == 0);
  samples += 3;
  auto trip = [](V a) { return std::max<I>(0, ordered_difference_product_triplet(a)->score); };
  assert(trip({12, 6, 1, 2, 7}) == 77);
  assert(trip({1, 10, 3, 4, 19}) == 133);
  assert(trip({1, 2, 3}) == 0);
  samples += 3;
  auto edge = [](V a) {
    auto q = equal_maximum_endpoint_intervals(a);
    return std::accumulate(q.begin(), q.end(), I(0));
  };
  assert(edge({1, 4, 3, 3, 2}) == 6);
  assert(edge({3, 3, 3}) == 6);
  assert(edge({1}) == 1);
  samples += 3;
  auto med = [](V a) {
    I n = a.size();
    return SubarrayDistinctCountOrder(a).kth((n * (n + 1) / 2 + 1) / 2);
  };
  assert(med({1, 2, 3}) == 1);
  assert(med({3, 4, 3, 4, 5}) == 2);
  assert(med({4, 3, 5, 4}) == 2);
  samples += 3;
  assert(doubling_stair_walk_counts(0) == 2 && doubling_stair_walk_counts(1) == 4);
  samples += 2;
  assert(unit_difference_subsequence_totals({1, 2, 1}).sum == 14 &&
         unit_difference_subsequence_totals({3, 4, 5}).sum == 40);
  samples += 2;
  assert(subset_minimum_spacing_sum({1, 2, 3, 4}, 3) == 4 &&
         subset_minimum_spacing_sum({2, 2}, 2) == 0 &&
         subset_minimum_spacing_sum({4, 3, -1}, 2) == 10);
  samples += 3;
  std::cout << checks << " independent comparisons and " << samples << " LeetCode fixtures\n";
}

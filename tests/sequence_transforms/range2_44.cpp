#include "daily/algorithm/EndpointChargePartitionExtrema.hpp"
#include "daily/algorithm/AverageSumPartition.hpp"
#include "daily/algorithm/OrderedWidthWindowPicks.hpp"
#include "daily/algorithm/MaximumSignedSubarrayMinProduct.hpp"
#include "daily/algorithm/DisjointTargetSumIntervals.hpp"
#include "daily/algorithm/EqualRunWithDeletionBudget.hpp"
#include "daily/algorithm/EndpointDifferenceMaxSum.hpp"
#include "daily/algorithm/MaximinContiguousParts.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using P = std::pair<int, int>;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 rng(124430);
  for (int t = 0; t < 600; t++) {
    int n = 1 + rng() % 10;
    V a(n), b(n);
    for (int i = 0; i < n; i++) {
      a[i] = int(rng() % 15) - 7;
      b[i] = int(rng() % 8);
    }
    std::vector<std::pair<I, I>> v(n, {100000, -100000});
    std::vector<long double> av(n + 1, -1e9L);
    std::vector<I> m(n + 1, -1);
    for (int mask = 0; mask < (1 << (n - 1)); mask++) {
      int j = 0, k = 0;
      I charge = 0, minimum = 100000;
      long double sum = 0;
      for (int i = 0; i < n; i++) {
        if (i + 1 == n || (mask >> i & 1)) {
          ++k;
          charge += a[j] + a[i];
          sum += static_cast<long double>(std::accumulate(a.begin() + j, a.begin() + i + 1, I(0))) /
                 (i - j + 1);
          minimum = std::min(minimum, std::accumulate(b.begin() + j, b.begin() + i + 1, I(0)));
          j = i + 1;
        }
      }
      v[k - 1].first = std::min(v[k - 1].first, charge);
      v[k - 1].second = std::max(v[k - 1].second, charge);
      av[k] = std::max(av[k], sum);
      m[k] = std::max(m[k], minimum);
    }
    assert(v == endpoint_charge_partition_extrema(a));
    checks += n;
    for (int k = 1; k <= n; k++) {
      for (bool at_most : {false, true}) {
        auto p = average_sum_partition(a, k, at_most);
        auto target = at_most ? *std::max_element(av.begin() + 1, av.begin() + k + 1) : av[k];
        assert(std::fabs(p.score - target) < 1e-10L);
        long double val = 0;
        assert(p.cuts.front() == 0 && p.cuts.back() == n &&
               (at_most ? int(p.cuts.size()) <= k + 1 : int(p.cuts.size()) == k + 1));
        for (size_t i = 1; i < p.cuts.size(); i++) {
          int x = p.cuts[i - 1], y = p.cuts[i];
          assert(x < y);
          val += static_cast<long double>(std::accumulate(a.begin() + x, a.begin() + y, I(0))) /
                 (y - x);
        }
        assert(std::fabs(val - target) < 1e-10L);
        ++checks;
      }
      auto p = maximin_contiguous_parts(b, k);
      assert(p.minimum == m[k] && int(p.cuts.size()) == k + 1 && p.cuts.front() == 0 &&
             p.cuts.back() == n);
      for (int j = 1; j <= k; j++) {
        int x = p.cuts[j - 1], y = p.cuts[j];
        assert(x < y && std::accumulate(b.begin() + x, b.begin() + y, I(0)) >= m[k]);
      }
      ++checks;
    }
    V widths(rng() % 5);
    for (int &x : widths) {
      x = 1 + rng() % 4;
    }
    auto ans = ordered_width_window_picks(a, widths);
    std::optional<std::pair<I, V>> ow;
    V starts;
    auto dfs = [&](auto &&self, int i, I s) -> void {
      if (starts.size() == widths.size()) {
        if (!ow || s > ow->first || (s == ow->first && starts < ow->second)) {
          ow = std::pair{s, starts};
        }
        return;
      }
      int w = widths[starts.size()];
      for (int j = i; j + w <= n; j++) {
        starts.push_back(j);
        self(self, j + w, s + std::accumulate(a.begin() + j, a.begin() + j + w, I(0)));
        starts.pop_back();
      }
    };
    dfs(dfs, 0, 0);
    assert(bool(ans) == bool(ow) && (!ans || (ans->sum == ow->first && ans->starts == ow->second)));
    ++checks;
    I mx = -1;
    P xx{0, 0};
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
        I v = std::accumulate(a.begin() + l, a.begin() + r, I(0)) *
              *std::min_element(a.begin() + l, a.begin() + r);
        if (v > mx) {
          mx = v;
          xx = {l, r};
        }
      }
    }
    auto prod = maximum_signed_subarray_min_product(a);
    assert(prod && prod->product == std::uint64_t(mx) && P(prod->l, prod->r) == xx);
    ++checks;
    for (int k = -8; k <= 8; k++) {
      V d(n + 1);
      for (int r = 1; r <= n; r++) {
        d[r] = d[r - 1];
        for (int l = 0; l < r; l++) {
          if (std::accumulate(a.begin() + l, a.begin() + r, I(0)) == k) {
            d[r] = std::max(d[r], d[l] + 1);
          }
        }
      }
      auto p = disjoint_target_sum_intervals(a, k);
      assert(int(p.size()) == d[n]);
      int prev = 0;
      for (auto [l, r] : p) {
        assert(prev <= l && l < r && r <= n &&
               std::accumulate(a.begin() + l, a.begin() + r, I(0)) == k);
        prev = r;
      }
      ++checks;
    }
    for (int k = 0; k <= n; k++) {
      int best = 0;
      P span{0, 0};
      std::optional<I> sum;
      P ends;
      for (int l = 0; l < n; l++) {
        for (int r = l + 1; r <= n; r++) {
          auto cnt = std::count(a.begin() + l, a.begin() + r, a[l]);
          if (a[l] == a[r - 1] && r - l - cnt <= k && cnt > best) {
            best = cnt;
            span = {l, r};
          }
          if (r > l + 1 && std::abs(a[l] - a[r - 1]) == k) {
            auto s = std::accumulate(a.begin() + l, a.begin() + r, I(0));
            if (!sum || s > *sum) {
              sum = s;
              ends = {l, r};
            }
          }
        }
      }
      auto eq = equal_run_with_deletion_budget(a, k);
      assert(eq.kept == best && P(eq.l, eq.r) == span && eq.value == a[eq.l]);
      V removed;
      for (int i = eq.l; i < eq.r; i++) {
        if (a[i] != eq.value) {
          removed.push_back(i);
        }
      }
      assert(removed == eq.removed);
      auto p = endpoint_difference_max_sum(a, k);
      assert(bool(p) == bool(sum) && (!p || (p->sum == *sum && P(p->l, p->r) == ends)));
      checks += 2;
    }
  }
  bool overflow = false;
  try {
    maximum_signed_subarray_min_product(V(6, std::numeric_limits<int>::max()));
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  assert(!maximum_signed_subarray_min_product({}));
  assert(average_sum_partition({}, 0).score == 0);
  assert(endpoint_charge_partition_extrema({}).empty());
  auto charge = [&](V a, int k, I d) {
    auto p = endpoint_charge_partition_extrema(a).at(k - 1);
    assert(p.second - p.first == d);
    ++samples;
  };
  charge({1, 3, 5, 1}, 2, 4);
  charge({1, 3}, 2, 0);
  assert(average_sum_partition({9, 1, 2, 3, 9}, 3).score == 20);
  assert(average_sum_partition({1, 2, 3, 4, 5, 6, 7}, 4).score == 20.5L);
  samples += 2;
  assert(ordered_width_window_picks({1, 2, 1, 2, 6, 7, 5, 1}, {2, 2, 2})->starts == V({0, 3, 5}));
  assert(ordered_width_window_picks({1, 2, 1, 2, 1, 2, 1, 2, 1}, {2, 2, 2})->starts ==
         V({0, 2, 4}));
  samples += 2;
  assert(maximum_signed_subarray_min_product({1, 2, 3, 2})->product == 14);
  assert(maximum_signed_subarray_min_product({2, 3, 3, 1, 2})->product == 18);
  assert(maximum_signed_subarray_min_product({3, 1, 5, 6, 4, 2})->product == 60);
  samples += 3;
  assert(disjoint_target_sum_intervals({1, 1, 1, 1, 1}, 2).size() == 2);
  assert(disjoint_target_sum_intervals({-1, 3, 5, 1, 4, 2, -9}, 6).size() == 2);
  samples += 2;
  assert(equal_run_with_deletion_budget({1, 3, 2, 3, 1, 3}, 3).kept == 3);
  assert(equal_run_with_deletion_budget({1, 1, 2, 2, 1, 1}, 2).kept == 4);
  samples += 2;
  assert(endpoint_difference_max_sum({1, 2, 3, 4, 5, 6}, 1)->sum == 11);
  assert(endpoint_difference_max_sum({-1, 3, 2, 4, 5}, 3)->sum == 11);
  assert(endpoint_difference_max_sum({-1, -2, -3, -4}, 2)->sum == -6);
  samples += 3;
  auto yokan = [&](V a, int length, int cuts, int score) {
    a.insert(a.begin(), 0);
    a.push_back(length);
    V gaps;
    for (size_t i = 1; i < a.size(); i++) {
      gaps.push_back(a[i] - a[i - 1]);
    }
    assert(maximin_contiguous_parts(gaps, cuts + 1).minimum == score);
    ++samples;
  };
  yokan({8, 13, 26}, 34, 1, 13);
  yokan({7, 11, 16, 20, 28, 34, 38}, 45, 2, 12);
  yokan({28, 54, 81}, 100, 1, 46);
  yokan({28, 54, 81}, 100, 2, 26);
  yokan({51,  69,  102, 127, 233, 295, 350, 388, 417, 466,
         469, 523, 553, 587, 720, 739, 801, 855, 926, 954},
        1000, 4, 170);
  std::cout << checks << " independent comparisons, " << samples << " official fixtures\n";
}

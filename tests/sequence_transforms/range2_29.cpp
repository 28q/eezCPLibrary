#include "daily/algorithm/ClosingTimeLastJobChoice.hpp"
#include "daily/algorithm/RisingLoadDeadlineSchedule.hpp"
#include "daily/algorithm/DistinctBlockPartitionPrefixes.hpp"
#include "daily/algorithm/EqualExtremeThreeBlockCuts.hpp"
#include "daily/algorithm/FourBlockSumSpread.hpp"
#include "daily/algorithm/ContainedSubsetSumSpectrum.hpp"
#include "daily/algorithm/WeightedOutwardSeatAssignment.hpp"
#include "daily/algorithm/PrefixCappedIncreasingQueries.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using P = std::pair<int, int>;
int main() {
  std::mt19937 rng(290741);
  int checks = 0, samples = 0;
  for (int t = 0; t < 750; ++t) {
    int n = rng() % 9, T = rng() % 15;
    std::vector<P> a(n);
    for (auto &[x, y] : a) {
      x = rng() % 9;
      y = int(rng() % 15) - 4;
    }
    int best = 0;
    for (int m = 1; m < (1 << n); ++m) {
      for (int last = 0; last < n; ++last) {
        if (m >> last & 1) {
          int v = 0, tm = 0;
          for (int i = 0; i < n; ++i) {
            if (m >> i & 1) {
              v += a[i].second;
              if (i != last) {
                tm += a[i].first;
              }
            }
          }
          if (tm < T) {
            best = std::max(best, v);
          }
        }
      }
    }
    assert(closing_time_last_job_value(a, T) == best);
    ++checks;
  }
  for (int t = 0; t < 250; ++t) {
    int n = rng() % 8;
    std::vector<P> a(n);
    for (auto &[x, y] : a) {
      x = rng() % 15;
      y = rng() % 9;
    }
    V v(n);
    std::iota(v.begin(), v.end(), 0);
    auto peak = [&](const V &p) {
      int best = 0;
      for (int i = 0; i < n; ++i) {
        best = std::max(best, a[p[i]].first + i * a[p[i]].second);
      }
      return best;
    };
    int val = 11000;
    do {
      val = std::min(val, peak(v));
    } while (std::next_permutation(v.begin(), v.end()));
    auto q = rising_load_deadline_schedule(a);
    assert(q.peak == val && peak(q.order) == val);
    std::sort(q.order.begin(), q.order.end());
    assert(v == q.order);
    ++checks;
  }
  for (int t = 0; t < 710; ++t) {
    int n = rng() % 10, m = 1 + rng() % 26;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 6) - 3;
    }
    V expected(n + 1);
    expected[0] = 1 % m;
    for (int k = 1; k <= n; ++k) {
      for (int mask = 0; mask < (1 << (k - 1)); ++mask) {
        std::set<int> seen;
        bool ok = true;
        for (int i = 0; i < k; ++i) {
          if (!seen.insert(a[i]).second) {
            ok = false;
          }
          if (mask >> i & 1) {
            seen.clear();
          }
        }
        if (ok) {
          expected[k] = (expected[k] + 1) % m;
        }
      }
    }
    assert(distinct_block_partition_prefixes(a, m) == expected);
    ++checks;
  }
  for (int t = 0; t < 1100; ++t) {
    int n = rng() % 14;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 6) - 2;
    }
    if (n && t % 13 == 0) {
      a[rng() % n] = INT32_MAX;
    }
    std::set<P> expected, actual;
    for (int l = 1; l < n; ++l) {
      for (int r = l + 1; r < n; ++r) {
        int x = *std::max_element(a.begin(), a.begin() + l),
            y = *std::min_element(a.begin() + l, a.begin() + r),
            z = *std::max_element(a.begin() + r, a.end());
        if (x == y && y == z) {
          expected.emplace(l, r);
        }
      }
    }
    auto p = equal_extreme_three_block_cuts(a);
    for (auto [l, f, g] : p.ranges) {
      assert(f < g);
      for (int r = f; r < g; ++r) {
        assert(actual.emplace(l, r).second);
      }
    }
    assert(actual == expected && p.count == (I)expected.size());
    ++checks;
  }
  for (int t = 0; t < 600; ++t) {
    int n = rng() % 13;
    V a(n);
    for (int &i : a) {
      i = 1 + rng() % 9;
    }
    auto p = four_block_sum_spread(a);
    assert(bool(p) == (n >= 4));
    if (p) {
      auto spread = [&](int i, int j, int k) {
        V v{0, i, j, k, n};
        I mn = INT64_MAX, mx = 0;
        for (int h = 0; h < 4; ++h) {
          I x = std::accumulate(a.begin() + v[h], a.begin() + v[h + 1], I(0));
          mn = std::min(mn, x);
          mx = std::max(mx, x);
        }
        return mx - mn;
      };
      I b = INT64_MAX;
      for (int i = 1; i < n; ++i) {
        for (int j = i + 1; j < n; ++j) {
          for (int k = j + 1; k < n; ++k) {
            b = std::min(b, spread(i, j, k));
          }
        }
      }
      auto [i, j, k] = p->cuts;
      assert(i > 0 && i < j && j < k && k < n && spread(i, j, k) == b && p->spread == b);
    }
    ++checks;
  }
  for (int t = 0; t < 500; ++t) {
    int n = rng() % 10, S = rng() % 13, mod = 1 + rng() % 37;
    V a(n), cnt(S + 1);
    for (int &i : a) {
      i = rng() % 5;
    }
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        for (int m = 0; m < (1 << (r - l)); ++m) {
          int sum = 0;
          for (int i = l; i < r; ++i) {
            if (m >> (i - l) & 1) {
              sum += a[i];
            }
          }
          if (sum <= S) {
            cnt[sum] = (cnt[sum] + 1) % mod;
          }
        }
      }
    }
    assert(contained_subset_sum_spectrum(a, S, mod) == cnt);
    ++checks;
  }
  for (int t = 0; t < 260; ++t) {
    int n = rng() % 9;
    V a(n), v(n);
    for (int &i : a) {
      i = rng() % 12;
    }
    std::iota(v.begin(), v.end(), 0);
    I b = 0;
    do {
      I s = 0;
      for (int i = 0; i < n; ++i) {
        s += a[i] * std::abs(i - v[i]);
      }
      b = std::max(b, s);
    } while (std::next_permutation(v.begin(), v.end()));
    assert(weighted_outward_seat_assignment(a) == b);
    ++checks;
  }
  for (int t = 0; t < 560; ++t) {
    int n = rng() % 10;
    V a(n), cnt;
    for (int &i : a) {
      i = int(rng() % 9) - 4;
    }
    std::vector<P> qs;
    for (int j = 0; j < 9; ++j) {
      int r = rng() % (n + 1), x = int(rng() % 11) - 5;
      qs.emplace_back(r, x);
      int best = 0;
      for (int s = 0; s < (1 << r); ++s) {
        bool ok = true;
        int end = -1000, k = 0;
        for (int i = 0; i < r; ++i) {
          if (s >> i & 1) {
            if (a[i] <= end || a[i] > x) {
              ok = false;
            }
            end = a[i];
            ++k;
          }
        }
        if (ok) {
          best = std::max(best, k);
        }
      }
      cnt.push_back(best);
    }
    assert(prefix_capped_increasing_queries(a, qs) == cnt);
    ++checks;
  }
  assert((closing_time_last_job_value({{10, 10}, {100, 100}}, 60) == 110));
  ++samples;
  assert((closing_time_last_job_value({{10, 10}, {10, 20}, {10, 30}}, 60) == 60));
  ++samples;
  assert((closing_time_last_job_value({{30, 10}, {30, 20}, {30, 30}}, 60) == 50));
  ++samples;
  assert((closing_time_last_job_value({{15, 23},
                                       {20, 18},
                                       {13, 17},
                                       {24, 12},
                                       {18, 29},
                                       {19, 27},
                                       {23, 21},
                                       {18, 20},
                                       {27, 15},
                                       {22, 25}},
                                      100) == 145));
  ++samples;
  assert((rising_load_deadline_schedule({{5, 6}, {12, 4}, {14, 7}, {21, 2}}).peak == 23));
  ++samples;
  assert((rising_load_deadline_schedule({{100, 1}, {100, 1}, {100, 1}, {100, 1}, {100, 1}, {1, 30}})
              .peak == 105));
  ++samples;
  assert((distinct_block_partition_prefixes({1, 2, 1, 2, 2}).back() == 5));
  ++samples;
  assert((distinct_block_partition_prefixes({1, 2, 3, 4, 5, 6}).back() == 32));
  ++samples;
  assert((four_block_sum_spread({3, 2, 4, 1, 2})->spread == 2));
  ++samples;
  assert((four_block_sum_spread({10, 71, 84, 33, 6, 47, 23, 25, 52, 64})->spread == 36));
  ++samples;
  assert((four_block_sum_spread({1, 2, 3, 1000000000, 4, 5, 6})->spread == 999999994));
  ++samples;
  assert((contained_subset_sum_spectrum({2, 2, 4}, 4).back() == 5));
  ++samples;
  assert((contained_subset_sum_spectrum({9, 9, 9, 9, 9}, 8).back() == 0));
  ++samples;
  assert((contained_subset_sum_spectrum({3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, 10).back() == 152));
  ++samples;
  assert((weighted_outward_seat_assignment({1, 3, 4, 2}) == 20));
  ++samples;
  assert((weighted_outward_seat_assignment({5, 5, 6, 1, 1, 1}) == 58));
  ++samples;
  assert((weighted_outward_seat_assignment({8, 6, 9, 1, 2, 1}) == 85));
  ++samples;
  assert(
      (prefix_capped_increasing_queries({2, 4, 1, 3, 3}, {{2, 5}, {5, 2}, {5, 3}}) == V{2, 1, 2}));
  ++samples;
  assert((prefix_capped_increasing_queries(
              {2, 5, 6, 5, 2, 1, 7, 9, 7, 2},
              {{7, 8}, {5, 2}, {2, 3}, {2, 6}, {7, 3}, {8, 9}, {9, 6}, {8, 7}}) ==
          V{4, 1, 1, 2, 1, 5, 3, 4}));
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder samples\n";
}

#include <bit>
#include "daily/algorithm/GapLimitedSubsequenceSum.hpp"
#include "daily/algorithm/NonemptySubsequenceDotProduct.hpp"
#include "daily/algorithm/TwoTargetSumShortestRanges.hpp"
#include "daily/algorithm/SmallerSideSplitRewards.hpp"
#include "daily/algorithm/CappedSlopeBuildingPeak.hpp"
#include "daily/algorithm/SubarrayLengthSumBudget.hpp"
#include "daily/algorithm/SubarrayValueGapComponents.hpp"
#include "daily/algorithm/AdjacentIncreasingRunPair.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using P = std::pair<int, int>;
static int game(const V &a, int l, int r) {
  if (r - l <= 1) {
    return 0;
  }
  int best = 0;
  for (int i = l + 1; i < r; ++i) {
    int x = std::accumulate(a.begin() + l, a.begin() + i, 0),
        y = std::accumulate(a.begin() + i, a.begin() + r, 0);
    if (x <= y) {
      best = std::max(best, x + game(a, l, i));
    }
    if (x >= y) {
      best = std::max(best, y + game(a, i, r));
    }
  }
  return best;
}
int main() {
  std::mt19937 rng(337541);
  int checks = 0;
  for (int t = 0; t < 850; ++t) {
    int n = rng() % 12, k = rng() % (n + 2);
    V a(n);
    for (int &i : a) {
      i = int(rng() % 19) - 10;
    }
    I best = INT64_MIN;
    for (int s = 1; s < (1 << n); ++s) {
      I sum = 0;
      int prev = -1;
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (s >> i & 1) {
          if (prev >= 0 && i - prev > k) {
            ok = false;
          }
          prev = i;
          sum += a[i];
        }
      }
      if (ok) {
        best = std::max(best, sum);
      }
    }
    auto q = gap_limited_subsequence_sum(a, k);
    assert(bool(q) == bool(n));
    if (q) {
      int prev = -1;
      I v = 0;
      assert(!q->indices.empty());
      for (int i : q->indices) {
        assert(i >= 0 && i < n && i > prev && (prev < 0 || i - prev <= k));
        prev = i;
        v += a[i];
      }
      assert(q->sum == best && v == best);
    }
    ++checks;
  }
  for (int t = 0; t < 900; ++t) {
    int n = rng() % 7, m = rng() % 7;
    V a(n), b(m);
    for (int &x : a) {
      x = int(rng() % 13) - 6;
    }
    for (int &x : b) {
      x = int(rng() % 13) - 6;
    }
    I best = INT64_MIN;
    for (int s = 1; s < (1 << n); ++s) {
      for (int u = 1; u < (1 << m); ++u) {
        if (std::popcount((unsigned)s) == std::popcount((unsigned)u)) {
          int i = 0, j = 0;
          I v = 0;
          while (i < n && j < m) {
            while (i < n && !(s >> i & 1)) {
              ++i;
            }
            while (j < m && !(u >> j & 1)) {
              ++j;
            }
            if (i < n && j < m) {
              v += a[i++] * b[j++];
            }
          }
          best = std::max(best, v);
        }
      }
    }
    auto q = nonempty_subsequence_dot_product(a, b);
    assert(bool(q) == bool(n && m));
    if (q) {
      assert(*q == best);
    }
    ++checks;
  }
  bool over = false;
  try {
    (void)nonempty_subsequence_dot_product(V(3, INT32_MAX), V(3, INT32_MAX));
  } catch (const std::overflow_error &) {
    over = true;
  }
  assert(over);
  for (int t = 0; t < 970; ++t) {
    int n = rng() % 12, goal = int(rng() % 11) - 5;
    V a(n);
    for (int &x : a) {
      x = int(rng() % 9) - 4;
    }
    std::vector<P> intervals;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        if (std::accumulate(a.begin() + l, a.begin() + r, 0) == goal) {
          intervals.emplace_back(l, r);
        }
      }
    }
    int best = n + 1;
    for (auto [l, r] : intervals) {
      for (auto [i, j] : intervals) {
        if (r <= i) {
          best = std::min(best, r - l + j - i);
        }
      }
    }
    auto q = two_target_sum_shortest_ranges(a, goal);
    assert(bool(q) == (best != n + 1));
    if (q) {
      auto [l, r] = (*q)[0];
      auto [i, j] = (*q)[1];
      assert(r <= i && r - l + j - i == best &&
             std::find(intervals.begin(), intervals.end(), P{l, r}) != intervals.end() &&
             std::find(intervals.begin(), intervals.end(), P{i, j}) != intervals.end());
    }
    ++checks;
  }
  assert(!two_target_sum_shortest_ranges({1}, INT64_MIN));
  assert(!two_target_sum_shortest_ranges({-2}, INT64_MAX));
  for (int t = 0; t < 850; ++t) {
    int n = rng() % 11;
    V a(n);
    for (int &i : a) {
      i = 1 + rng() % 10;
    }
    assert(smaller_side_split_rewards(a) == game(a, 0, n));
    ++checks;
  }
  for (int t = 0; t < 800; ++t) {
    int n = 1 + rng() % 9;
    std::vector<P> caps;
    V best(n, -1), v(n);
    for (int i = 0; i < n; ++i) {
      if (rng() % 2) {
        caps.emplace_back(i, rng() % 8);
      }
    }
    auto rec = [&](auto &&self, int i) -> void {
      if (i == n) {
        for (auto [j, h] : caps) {
          if (v[j] > h) {
            return;
          }
        }
        for (int j = 0; j < n; ++j) {
          best[j] = std::max(best[j], v[j]);
        }
        return;
      }
      for (int x = std::max(0, v[i - 1] - 1); x <= v[i - 1] + 1; ++x) {
        v[i] = x;
        self(self, i + 1);
      }
    };
    rec(rec, 1);
    auto q = capped_slope_building_peak(n, caps);
    assert(q.position >= 0 && q.position < n && best[q.position] == q.height &&
           q.height == *std::max_element(best.begin(), best.end()));
    ++checks;
  }
  for (int t = 0; t < 1030; ++t) {
    int n = rng() % 15, K = int(rng() % 100) - 7;
    V a(n);
    for (int &i : a) {
      i = rng() % 7;
    }
    I cnt = 0;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        if ((r - l) * std::accumulate(a.begin() + l, a.begin() + r, 0) < K) {
          ++cnt;
        }
      }
    }
    assert(subarray_length_sum_budget(a, K) == cnt);
    ++checks;
  }
  for (int t = 0; t < 870; ++t) {
    int n = rng() % 12;
    V a(n);
    for (int &i : a) {
      i = int(rng() % 10) - 4;
    }
    if (n && t % 10 == 0) {
      a.front() = INT32_MAX;
      a.back() = INT32_MIN;
    }
    I cnt = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j <= n; ++j) {
        std::set<int> s(a.begin() + i, a.begin() + j);
        for (auto it = std::next(s.begin()); it != s.end(); ++it) {
          if (I(*it) - *std::prev(it) > 1) {
            ++cnt;
          }
        }
      }
    }
    assert(subarray_value_gap_components(a) == cnt);
    ++checks;
  }
  for (int t = 0; t < 1200; ++t) {
    int n = rng() % 15;
    V a(n);
    for (int &i : a) {
      i = rng() % 6;
    }
    auto run = [&](int l, int k) {
      for (int i = l + 1; i < l + k; ++i) {
        if (a[i] <= a[i - 1]) {
          return false;
        }
      }
      return true;
    };
    int b = 0;
    for (int l = 0; l < n; ++l) {
      for (int k = 1; l + 2 * k <= n; ++k) {
        if (run(l, k) && run(l + k, k)) {
          b = std::max(b, k);
        }
      }
    }
    auto q = adjacent_increasing_run_pair(a);
    assert(q.length == b && q.left >= 0 && q.left + 2 * b <= n && run(q.left, b) &&
           run(q.left + b, b));
    ++checks;
  }
  std::cout << checks << " independent checks\n";
}

#include "daily/algorithm/DoubleFloorHalveMeeting.hpp"
#include "daily/algorithm/AdditiveJumpExitBatches.hpp"
#include "daily/algorithm/DivisibleRankSubsequenceCounts.hpp"
#include "daily/algorithm/SparseDyadicClearCost.hpp"
#include "daily/algorithm/RepeatedPrefixThresholdIndex.hpp"
#include "daily/algorithm/RightSupportPeakRaises.hpp"
#include "daily/algorithm/RangeAddMonotoneSplitPeak.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint64_t;
using P = std::pair<int, int>;
static int double_meet(const V &a) {
  V sum(65);
  for (int x : a) {
    std::queue<int> q;
    q.push(x);
    V d(65, -1);
    d[x] = 0;
    while (!q.empty()) {
      int i = q.front();
      q.pop();
      for (int j : {i / 2, 2 * i}) {
        if (j >= 1 && j <= 64 && d[j] < 0) {
          d[j] = d[i] + 1;
          q.push(j);
        }
      }
    }
    for (int v = 1; v <= 64; ++v) {
      sum[v] += d[v] < 0 ? 1000 : d[v];
    }
  }
  return *std::min_element(sum.begin() + 1, sum.end());
}
static L clear(const std::vector<U> &p, int l, int r, int a, int b) {
  int ct = 0;
  for (U x : p) {
    ct += l <= (int)x && (int)x < r;
  }
  int v = ct ? b * (r - l) * ct : a;
  if (r - l == 1) {
    return v;
  }
  return std::min<L>(v, clear(p, l, (l + r) / 2, a, b) + clear(p, (l + r) / 2, r, a, b));
}
static int support(V a, int k) {
  std::set<V> states{a};
  int ans = *std::max_element(a.begin(), a.end());
  for (int t = 0; t < k; ++t) {
    std::set<V> next;
    for (auto v : states) {
      for (int i = 0; i + 1 < (int)v.size(); ++i) {
        if (v[i] <= v[i + 1]) {
          auto u = v;
          ++u[i];
          ans = std::max(ans, u[i]);
          next.insert(u);
        }
      }
    }
    states.swap(next);
  }
  return ans;
}
static int split_peak(const V &a) {
  int res = INT_MAX;
  for (int t = -45; t <= 45; ++t) {
    std::set<int> states;
    for (int b = -45; b <= t; ++b) {
      if (a[0] - b <= t) {
        states.insert(b);
      }
    }
    for (int i = 1; i < (int)a.size(); ++i) {
      std::set<int> next;
      for (int b = std::max(-45, a[i] - t); b <= t; ++b) {
        for (int prev : states) {
          if (prev <= b && a[i - 1] - prev >= a[i] - b) {
            next.insert(b);
            break;
          }
        }
      }
      states.swap(next);
    }
    if (!states.empty()) {
      res = t;
      break;
    }
  }
  return res;
}
int main() {
  std::mt19937 rng(330);
  int checks = 0;
  for (int t = 0; t < 650; ++t) {
    int n = rng() % 8;
    V a(n);
    for (int &v : a) {
      v = 1 + rng() % 16;
    }
    auto m = double_floor_halve_meeting(a);
    assert(m.operations == double_meet(a));
    int steps = 0;
    for (int i = 0; i < n; ++i) {
      auto [hh, dd] = m.halve_double.at(i);
      int x = a[i];
      for (int j = 0; j < hh; ++j) {
        x /= 2;
      }
      for (int j = 0; j < dd; ++j) {
        x *= 2;
      }
      assert(x == m.target);
      steps += hh + dd;
    }
    assert(steps == m.operations);
    ++checks;
    std::vector<P> queries;
    if (n) {
      for (int j = 0; j < 20; ++j) {
        queries.emplace_back(rng() % n, rng() % 13);
      }
    }
    auto jumps = additive_jump_exit_batches(a, queries);
    for (int j = 0; j < (int)queries.size(); ++j) {
      auto [p, k] = queries[j];
      int count = 0, last = -1;
      while (p < n) {
        last = p;
        p += a[p] + k;
        ++count;
      }
      assert(jumps[j].count == count && jumps[j].last == last);
      ++checks;
    }
    int mod = 1 + rng() % 22;
    auto dp = divisible_rank_subsequence_counts(a, mod);
    V ways(n + 1);
    for (int mask = 0; mask < (1 << n); ++mask) {
      int count = 0;
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          ++count;
          ok = ok && a[i] % count == 0;
        }
      }
      if (ok) {
        ways[count] = (ways[count] + 1) % mod;
      }
    }
    assert(ways == dp);
    ++checks;
    int height = rng() % 5, b = rng() % 7, em = rng() % 6;
    std::vector<U> pos;
    for (int i = 0; i < n; ++i) {
      pos.push_back(rng() % (1 << height));
    }
    assert(sparse_dyadic_clear_cost(height, pos, em, b) == clear(pos, 0, 1 << height, em, b));
    ++checks;
    for (int &v : a) {
      v = (int)(rng() % 7) - 3;
    }
    RepeatedPrefixThresholdIndex idx(a);
    for (int k = 1; k <= 17; ++k) {
      for (int side : {0, 1}) {
        auto hit = side ? idx.loss(k) : idx.gain(k);
        int sum = 0, time = -1;
        if (n) {
          for (int j = 0; j < 100 * n; ++j) {
            sum += a[j % n] * (side ? -1 : 1);
            if (sum >= k) {
              time = j;
              break;
            }
          }
        }
        assert(hit.has_value() == (time >= 0));
        if (hit) {
          assert(hit->cycles * n + hit->offset == time);
        }
        ++checks;
      }
    }
    if (n) {
      int budget = rng() % 6;
      auto plan = right_support_peak_raises(a, budget);
      assert(plan.height == support(a, budget));
      V cur = a;
      int used = 0;
      for (auto [i, num] : plan.increases) {
        assert(num > 0 && i >= 0 && i + 1 < n);
        for (L j = 0; j < num; ++j) {
          assert(cur[i] <= cur[i + 1]);
          ++cur[i];
          ++used;
        }
      }
      assert(used <= budget && cur[plan.index] == plan.height);
      ++checks;
      if (n <= 5 && t < 130) {
        RangeAddMonotoneSplitPeak p(a);
        for (int it = 0; it < 5; ++it) {
          assert(p.minimum_peak() == split_peak(a));
          int l = rng() % (n + 1), r = l + rng() % (n - l + 1), d = (int)(rng() % 5) - 2;
          p.add(l, r, d);
          for (int i = l; i < r; ++i) {
            a[i] += d;
          }
          ++checks;
        }
      }
    }
  }
  RepeatedPrefixThresholdIndex idx({-1, 0});
  auto w = idx.loss(LLONG_MAX);
  assert(w && w->cycles == LLONG_MAX - 1 && w->offset == 0);
  assert(sparse_dyadic_clear_cost(32, {1}, 0, LLONG_MAX) == LLONG_MAX);
  bool overflow = false;
  try {
    (void)sparse_dyadic_clear_cost(0, {0, 0}, 0, LLONG_MAX);
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  std::cout << checks << " independent checks passed\n";
}

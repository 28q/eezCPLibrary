#include "daily/algorithm/ExactOnceRandomSegmentCover.hpp"
#include "daily/algorithm/ConsecutiveWindowRepairIndex.hpp"
#include "daily/algorithm/SingleMultiplierSubarrayPlan.hpp"
#include "daily/algorithm/TwoPaintOrderOmissions.hpp"
#include "daily/algorithm/MexOverwriteMaximumSumPlan.hpp"
#include "daily/algorithm/OrderedDoublingExponents.hpp"
#include "daily/algorithm/PointBonusSubarraySpectrum.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using P = std::pair<int, int>;
constexpr int mod = 998244353;
static int prob(int n, const std::vector<RandomPaintSegment> &a) {
  L total = 0, den = 1;
  for (auto e : a) {
    den = den * e.q % mod;
  }
  for (int mask = 0; mask < (1 << (int)a.size()); ++mask) {
    V counts(n);
    L ways = 1;
    for (int i = 0; i < (int)a.size(); ++i) {
      auto [l, r, p, q] = a[i];
      if (mask >> i & 1) {
        ways = ways * p % mod;
        while (l < r) {
          ++counts[l++];
        }
      } else {
        ways = ways * (q - p) % mod;
      }
    }
    if (std::all_of(counts.begin(), counts.end(), [](int x) { return x == 1; })) {
      total = (total + ways) % mod;
    }
  }
  L result = 1;
  for (int b = mod - 2; b; b /= 2) {
    if (b & 1) {
      result = result * den % mod;
    }
    den = den * den % mod;
  }
  return static_cast<int>(total * result % mod);
}
static int fix(const V &a, int l, int k) {
  int best = k;
  for (int off = -20; off <= 20; ++off) {
    int wrong = 0;
    for (int i = 0; i < k; ++i) {
      wrong += a[l + i] != off + i;
    }
    best = std::min(best, wrong);
  }
  return best;
}
static L kadane_brute(const V &v) {
  L best = 0;
  for (int l = 0; l < (int)v.size(); ++l) {
    L s = 0;
    for (int r = l; r < (int)v.size(); ++r) {
      s += v[r];
      best = std::max(best, s);
    }
  }
  return best;
}
static int covered(int n, const std::vector<P> &intervals, int x, int y) {
  V c(n);
  for (int i = 0; i < (int)intervals.size(); ++i) {
    if (i != x && i != y) {
      auto [l, r] = intervals[i];
      while (l < r) {
        c[l++] = 1;
      }
    }
  }
  return std::accumulate(c.begin(), c.end(), 0);
}
static void mex(V &a, int l, int r) {
  std::set<int> nums(a.begin() + l, a.begin() + r);
  int x = 0;
  while (nums.count(x)) {
    ++x;
  }
  std::fill(a.begin() + l, a.begin() + r, x);
}
static int mex_brute(const V &a) {
  int n = a.size(), best = 0;
  std::queue<V> q;
  q.push(a);
  std::set<V> seen{a};
  while (!q.empty()) {
    V v = q.front();
    q.pop();
    best = std::max(best, std::accumulate(v.begin(), v.end(), 0));
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        auto u = v;
        mex(u, l, r);
        if (seen.insert(u).second) {
          q.push(u);
        }
      }
    }
  }
  return best;
}
int main() {
  std::mt19937 rng(8181);
  long long checks = 0;
  for (int t = 0; t < 700; ++t) {
    int n = 1 + rng() % 7, m = rng() % 8;
    std::vector<RandomPaintSegment> intervals;
    std::vector<P> cover;
    for (int i = 0; i < m; ++i) {
      int l = rng() % n, r = l + 1 + rng() % (n - l), q = 1 + rng() % 3, p = rng() % (q + 1);
      intervals.push_back({l, r, p, q});
      cover.emplace_back(l, r);
    }
    assert(exact_once_random_segment_cover(n, intervals) == prob(n, intervals));
    ++checks;
    if (m >= 2) {
      auto z = two_paint_order_omissions(n, cover);
      assert(0 <= z.first && z.first < z.second && z.second < m);
      int best = 0;
      for (int i = 0; i < m; ++i) {
        for (int j = 0; j < i; ++j) {
          best = std::max(best, covered(n, cover, i, j));
        }
      }
      assert(best == z.covered && covered(n, cover, z.first, z.second) == best);
      ++checks;
    }
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 9) - 4;
    }
    int k = 1 + rng() % n;
    ConsecutiveWindowRepairIndex q(a, k);
    for (int i = 0; i + k <= n; ++i) {
      assert(q.window_cost(i) == fix(a, i, k));
      ++checks;
    }
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        int sum = 0;
        for (int end = l + k; end <= r; ++end) {
          int b = k;
          for (int s = l; s + k <= end; ++s) {
            b = std::min(b, fix(a, s, k));
          }
          sum += b;
        }
        assert(q.prefix_repair_total(l, r) == sum);
        ++checks;
      }
    }
    int mult = (int)(rng() % 7) - 3;
    auto mplan = single_multiplier_subarray_plan(a, mult);
    assert(0 <= mplan.l && mplan.l <= mplan.mul_l && mplan.mul_l <= mplan.mul_r &&
           mplan.mul_r <= mplan.r && mplan.r <= n);
    auto v = a;
    for (int i = mplan.mul_l; i < mplan.mul_r; ++i) {
      v[i] *= mult;
    }
    assert(mplan.score == std::accumulate(v.begin() + mplan.l, v.begin() + mplan.r, L(0)));
    L best = 0;
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        v = a;
        for (int i = l; i < r; ++i) {
          v[i] *= mult;
        }
        best = std::max(best, kadane_brute(v));
      }
    }
    assert(best == mplan.score);
    ++checks;
    auto bonus = point_bonus_subarray_spectrum(a, mult);
    std::vector<L> b(n + 1);
    for (int mask = 0; mask < (1 << n); ++mask) {
      v = a;
      int used = 0;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          v[i] += mult;
          ++used;
        }
      }
      b[used] = std::max(b[used], kadane_brute(v));
    }
    assert(b == bonus);
    ++checks;
    for (int &x : a) {
      x = 1 + rng() % 9;
    }
    auto d = ordered_doubling_exponents(a);
    std::vector<L> previous(22, 0), next(22);
    for (int i = 0; i < n; ++i) {
      std::fill(next.begin(), next.end(), 1000000);
      for (int e = 0; e <= 21; ++e) {
        L z = ((L)a[i]) << e;
        if (!i) {
          next[e] = e;
        } else {
          for (int j = 0; j <= 21; ++j) {
            if ((((L)a[i - 1]) << j) <= z) {
              next[e] = std::min(next[e], previous[j] + e);
            }
          }
        }
      }
      previous = next;
    }
    assert(d.operations == *std::min_element(previous.begin(), previous.end()));
    assert((int)d.exponent.size() == n &&
           std::accumulate(d.exponent.begin(), d.exponent.end(), L(0)) == d.operations);
    for (int i = 1; i < n; ++i) {
      assert(((L)a[i] << d.exponent[i]) >= ((L)a[i - 1] << d.exponent[i - 1]));
    }
    ++checks;
  }
  for (int t = 0; t < 130; ++t) {
    int n = rng() % 5;
    V a(n);
    for (int &x : a) {
      x = rng() % 8;
    }
    auto p = mex_overwrite_maximum_sum_plan(a);
    assert(p.score == mex_brute(a));
    for (auto [l, r] : p.operations) {
      assert(l >= 0 && l < r && r <= n);
      mex(a, l, r);
    }
    assert(p.score == std::accumulate(a.begin(), a.end(), L(0)));
    ++checks;
  }
  auto maxplan = mex_overwrite_maximum_sum_plan(V(18));
  assert(maxplan.score == 324 && maxplan.operations.size() < 500000);
  assert(exact_once_random_segment_cover(0, {}) == 1);
  assert(point_bonus_subarray_spectrum({}, 2) == std::vector<L>{0});
  std::cout << checks << " independent checks passed\n";
}

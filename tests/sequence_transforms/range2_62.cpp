#include "daily/algorithm/DistinctValueSumThresholdWindow.hpp"
#include "daily/algorithm/AlternatingTargetXorCuts.hpp"
#include "daily/algorithm/QuotaCompleteDistinctWindows.hpp"
#include "daily/algorithm/SpacedZigzagScore.hpp"
#include "daily/algorithm/OneReplacementNondecreasingRun.hpp"
#include "daily/algorithm/BoundedEvenOddWindowRatio.hpp"
#include "daily/algorithm/RandomOrderedDifferenceMoments.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <map>
#include <iostream>
#include <functional>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::vector<std::uint32_t>;
using I = std::int64_t;
int main() {
  int tests = 0, samples = 0;
  std::mt19937 g(622788);
  for (int it = 0; it < 1700; ++it) {
    int n = g() % 10, K = 1 + g() % 5, m = 1 + g() % 5, gap = 1 + g() % 6, A = g() % 5,
        B = 1 + g() % 6, T = int(g() % 16) - 2;
    unsigned u = g() % 6, v = g() % 6;
    V a(n), val(n);
    U b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = int(g() % 10) - 5;
      val[i] = g() % 7;
      b[i] = g() % 8;
    }
    V ratio(n), quota(n);
    int shortest = n + 1;
    for (int l = 0; l < n; ++l) {
      int ev = 0, sum = 0;
      std::set<int> vals;
      std::map<int, int> freq;
      for (int r = l; r < n; ++r) {
        ++freq[a[r]];
        ev += (a[r] % 2 == 0);
        int od = r - l + 1 - ev;
        if (od && ev * B <= od * A) {
          ++ratio[r];
        }
        if (vals.insert(val[r]).second) {
          sum += val[r];
        }
        if (sum >= T) {
          shortest = std::min(shortest, r - l + 1);
        }
        bool ok = int(freq.size()) == K;
        for (auto [x, num] : freq) {
          (void)x;
          ok = ok && num >= m;
        }
        quota[r] += ok;
      }
    }
    auto p = distinct_value_sum_threshold_window(val, T);
    assert((p ? p->second - p->first : n + 1) == shortest);
    if (p) {
      std::set<int> keys(val.begin() + p->first, val.begin() + p->second);
      assert(std::accumulate(keys.begin(), keys.end(), 0) >= T);
    }
    assert(bounded_even_odd_window_ratio(a, A, B) == ratio);
    assert(quota_complete_distinct_windows(a, K, m) == quota);
    tests += 3;
    int odd = 0, even = (n == 0);
    std::optional<I> zig;
    for (int mask = 1; mask < (1 << n); ++mask) {
      int dir = 0, last = -1;
      bool ok = true;
      I sum = 0;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          if (last >= 0) {
            int d = (a[last] < a[i]) - (a[last] > a[i]);
            if (d == 0 || d == dir || i - last < gap) {
              ok = false;
            }
            dir = d;
          }
          sum += a[i];
          last = i;
        }
      }
      if (ok) {
        zig = std::max(zig.value_or(-100000), sum);
      }
      if (!(mask >> (n - 1))) {
        continue;
      }
      int parts = 0;
      unsigned xr = 0;
      ok = true;
      for (int i = 0; i < n; ++i) {
        xr ^= b[i];
        if (mask >> i & 1) {
          if (xr != (parts % 2 ? v : u)) {
            ok = false;
          }
          xr = 0;
          ++parts;
        }
      }
      if (ok) {
        (parts % 2 ? odd : even)++;
      }
    }
    auto z = spaced_zigzag_score(a, gap);
    assert(bool(z) == bool(zig));
    if (z) {
      I sc = 0;
      int pre = -1, dir = 0;
      for (int j : z->positions) {
        sc += a[j];
        if (pre >= 0) {
          int d = (a[pre] < a[j]) - (a[pre] > a[j]);
          assert(j - pre >= gap && d && d != dir);
          dir = d;
        }
        pre = j;
      }
      assert(sc == *zig && z->score == sc);
    }
    auto c = alternating_target_xor_cuts(b, u, v);
    assert(c.even == even && c.odd == odd);
    tests += 2;
    int len = 0;
    for (int j = 0; j < n; ++j) {
      for (int x = -6; x <= 5; ++x) {
        auto cp = a;
        cp[j] = x;
        int l = 0;
        for (int r = 0; r < n; ++r) {
          if (r && cp[r - 1] > cp[r]) {
            l = r;
          }
          len = std::max(len, r - l + 1);
        }
      }
    }
    auto nr = one_replacement_nondecreasing_run(a);
    assert(nr.end - nr.left == len);
    if (nr.index >= 0) {
      a[nr.index] = nr.value;
    }
    assert(std::is_sorted(a.begin() + nr.left, a.begin() + nr.end));
    ++tests;
  }
  constexpr I M = 998244353;
  for (int it = 0; it < 100; ++it) {
    int n = 1 + g() % 5;
    V init(n);
    for (int &x : init) {
      x = int(g() % 11) - 5;
    }
    std::vector<I> ct(n + 1), sq(n + 1), ss(n + 1);
    std::function<void(const V &)> rec = [&](const V &a) {
      int k = int(a.size());
      I sum = std::accumulate(a.begin(), a.end(), I(0));
      ++ct[k];
      sq[k] += sum * sum;
      for (int v : a) {
        ss[k] += v * v;
      }
      if (k <= 1) {
        return;
      }
      for (int i = 0; i < k; ++i) {
        for (int j = 0; j < k; ++j) {
          if (i != j) {
            V z;
            for (int a0 = 0; a0 < k; ++a0) {
              if (a0 != i && a0 != j) {
                z.push_back(a[a0]);
              }
            }
            z.push_back(a[i] - a[j]);
            rec(z);
          }
        }
      }
    };
    rec(init);
    auto out = random_ordered_difference_moments(init);
    for (int k = 1; k <= n; ++k) {
      assert(sq[k] % M == ct[k] * out[k].sum_square % M &&
             ss[k] % M == ct[k] * out[k].squares_sum % M);
      ++tests;
    }
  }
  auto sample = [&](bool ok) {
    assert(ok);
    ++samples;
  };
  auto sw = [](V a, int t) {
    auto p = distinct_value_sum_threshold_window(a, t);
    return p ? p->second - p->first : -1;
  };
  sample(sw({2, 2, 3, 1}, 4) == 2);
  sample(sw({3, 2, 3, 4}, 5) == 2);
  sample(sw({5, 5, 4}, 5) == 1);
  auto ac = [](U a, unsigned u, unsigned v) {
    auto c = alternating_target_xor_cuts(a, u, v);
    return c.odd + c.even;
  };
  sample(ac({2, 3, 1, 4}, 1, 5) == 1);
  sample(ac({1, 0, 0}, 1, 0) == 3);
  auto sum = [](V a) { return std::accumulate(a.begin(), a.end(), 0); };
  sample(sum(quota_complete_distinct_windows({1, 2, 1, 2, 2}, 2, 2)) == 2);
  sample(sum(quota_complete_distinct_windows({3, 1, 2, 4}, 2, 1)) == 3);
  sample(spaced_zigzag_score({5, 4, 2}, 2)->score == 7);
  sample(spaced_zigzag_score({3, 5, 4, 2, 4}, 1)->score == 14);
  sample(spaced_zigzag_score({5}, 1)->score == 5);
  auto nr = [](V a) {
    auto p = one_replacement_nondecreasing_run(a);
    return p.end - p.left;
  };
  sample(nr({1, 2, 3, 1, 2}) == 4);
  sample(nr({2, 2, 2, 2, 2}) == 5);
  sample(sum(bounded_even_odd_window_ratio({1, 2, 1, 2}, 3, 2)) == 7);
  sample(sum(bounded_even_odd_window_ratio({2, 2, 1}, 2, 1)) == 3);
  sample(sum(bounded_even_odd_window_ratio({2, 2, 2}, 1, 1)) == 0);
  sample(random_ordered_difference_moments({4, 5, 0})[1].sum_square == 665496263);
  sample(random_ordered_difference_moments({450, 2026, 3, 21, 100})[1].sum_square == 669406799);
  std::cout << tests << " independent comparisons, " << samples << " official cases\n";
}

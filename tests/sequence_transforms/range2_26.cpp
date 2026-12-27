#include "daily/algorithm/MinimumWidthLimitedStripCuts.hpp"
#include "daily/algorithm/UniqueEndpointRaiseCovers.hpp"
#include "daily/algorithm/ThresholdOverflowResetSubarrays.hpp"
#include "daily/algorithm/OrderedCapacityExpeditions.hpp"
#include "daily/algorithm/IndependentExamPrefixDrops.hpp"
#include "daily/algorithm/RoundedBlockPenaltySubarray.hpp"
#include "daily/algorithm/StrictPeakExcavationSpectrum.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <random>
#include <numeric>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using P = std::pair<int, int>;
using I = std::int64_t;
static int endpoints(const V &a, int h) {
  int n = a.size();
  V cur = a;
  int cnt = 0;
  auto rec = [&](auto &&self, int start, int ends) -> void {
    if (start == n) {
      cnt += std::all_of(cur.begin(), cur.end(), [&](int x) { return x == h; });
      return;
    }
    self(self, start + 1, ends);
    for (int r = start; r < n; ++r) {
      if (!(ends >> r & 1)) {
        for (int k = start; k <= r; ++k) {
          ++cur[k];
        }
        self(self, start + 1, ends | (1 << r));
        for (int k = start; k <= r; ++k) {
          --cur[k];
        }
      }
    }
  };
  rec(rec, 0, 0);
  return cnt;
}
static std::vector<I> excavate(const V &a) {
  int n = a.size();
  std::vector<I> out((n + 1) / 2 + 1, 1000);
  V v = a;
  auto rec = [&](auto &&self, int i, int spent) -> void {
    if (i == n) {
      int peaks = 0;
      for (int j = 0; j < n; ++j) {
        if ((!j || v[j] > v[j - 1]) && (j + 1 == n || v[j] > v[j + 1])) {
          ++peaks;
        }
      }
      for (int k = 0; k <= peaks; ++k) {
        out[k] = std::min<I>(out[k], spent);
      }
      return;
    }
    for (int z = -2; z <= a[i]; ++z) {
      v[i] = z;
      self(self, i + 1, spent + a[i] - z);
    }
    v[i] = a[i];
  };
  rec(rec, 0, 0);
  return out;
}
int main() {
  std::mt19937 rng(61022);
  int checks = 0;
  for (int t = 0; t < 860; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 10) - 5;
    }
    int minlen = 1 + rng() % 6, S = rng() % 6, best = 100;
    for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {
      int l = 0, ct = 0;
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (i + 1 == n || (mask >> i & 1)) {
          auto [u, v] = std::minmax_element(a.begin() + l, a.begin() + i + 1);
          ok = ok && (i + 1 - l >= minlen && *v - *u <= S);
          l = i + 1;
          ++ct;
        }
      }
      if (ok) {
        best = std::min(best, ct);
      }
    }
    auto p = minimum_width_limited_strip_cuts(a, minlen, S);
    assert(p.has_value() == (best != 100));
    if (p) {
      assert((int)p->size() == best);
      int l = 0;
      for (int r : *p) {
        assert(r >= l + minlen && r <= n);
        auto [u, v] = std::minmax_element(a.begin() + l, a.begin() + r);
        assert(*v - *u <= S);
        l = r;
      }
      assert(l == n);
    }
    ++checks;
    int sz = 1 + rng() % 8, charge = rng() % 8;
    auto q = rounded_block_penalty_subarray(a, sz, charge);
    best = 0;
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        int s = std::accumulate(a.begin() + l, a.begin() + r, 0) - ((r - l + sz - 1) / sz) * charge;
        best = std::max(best, s);
        if (l == q.l && r == q.r) {
          assert(s == q.score);
        }
      }
    }
    assert(q.score == best);
    ++checks;
    for (int &x : a) {
      x = rng() % 8;
    }
    const int limit = rng() % 12;
    auto resets = threshold_overflow_reset_subarrays(a, limit);
    int positive = 0;
    for (int l = 0; l < n; ++l) {
      int acc = 0, ct = 0;
      for (int r = l; r < n; ++r) {
        acc += a[r];
        if (acc > limit) {
          acc = 0;
        }
        ct += acc > 0;
      }
      assert(resets.from.at(l) == ct);
      positive += ct;
    }
    assert(positive == resets.total);
    ++checks;
    std::vector<P> workers(rng() % 6);
    for (auto &[z, k] : workers) {
      z = rng() % 9;
      k = 1 + rng() % 6;
    }
    V dp(n + 1, 100);
    dp[0] = 0;
    for (int l = 0; l < n; ++l) {
      for (auto [power, limit] : workers) {
        for (int r = l; r < n && r - l < limit && a[r] <= power; ++r) {
          dp[r + 1] = std::min(dp[r + 1], dp[l] + 1);
        }
      }
    }
    auto batch = ordered_capacity_expeditions(a, workers);
    assert(batch.has_value() == (dp[n] < 100));
    if (batch) {
      assert((int)batch->size() == dp[n]);
      int prev = 0;
      for (auto [w, l, r] : *batch) {
        assert(prev == l && r > l && r <= n);
        auto [power, cap] = workers.at(w);
        assert(r - l <= cap && *std::max_element(a.begin() + l, a.begin() + r) <= power);
        prev = r;
      }
      assert(prev == n);
    }
    ++checks;
    int budget = rng() % 16;
    auto drops = independent_exam_prefix_drops(a, budget);
    for (int i = 0; i < n; ++i) {
      int mn = 100;
      for (int mask = 0; mask < (1 << i); ++mask) {
        int sum = a[i], omit = 0;
        for (int j = 0; j < i; ++j) {
          if (mask >> j & 1) {
            sum += a[j];
          } else {
            ++omit;
          }
        }
        if (sum <= budget) {
          mn = std::min(mn, omit);
        }
      }
      assert(drops[i] == (mn == 100 ? -1 : mn));
      ++checks;
    }
    if (n <= 5) {
      for (int &x : a) {
        x = (int)(rng() % 4) - 1;
      }
      int target = (int)(rng() % 4) - 1, mod = 1 + rng() % 7;
      assert(unique_endpoint_raise_covers(a, target, mod) == endpoints(a, target) % mod);
      ++checks;
      if (t < 420) {
        assert(strict_peak_excavation_spectrum(a) == excavate(a));
        ++checks;
      }
    }
  }
  std::cout << checks << " independent checks passed\n";
}

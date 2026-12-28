#include "daily/algorithm/AlternatingSumCappedProduct.hpp"
#include "daily/algorithm/MinimaxBlockXorCuts.hpp"
#include "daily/algorithm/LargestWindowSpreadIntervals.hpp"
#include "daily/algorithm/CappedSubsetTargetProfile.hpp"
#include "daily/algorithm/EqualEndpointsInteriorSums.hpp"
#include "daily/algorithm/StrictBowlEndpoints.hpp"
#include "daily/algorithm/BalancedParityXorWindow.hpp"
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
  std::mt19937 g(612991);
  int tests = 0, samples = 0;
  for (int it = 0; it < 1600; ++it) {
    int n = g() % 10, q = g() % 12, K = g() % 17, alt = int(g() % 29) - 14, lim = g() % 80,
        bal = int(g() % 11) - 5;
    unsigned xr = g() % 16;
    V a(n), v(n);
    U b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = g() % 9;
      b[i] = g() % 16;
      v[i] = int(g() % 11) - 5;
    }
    std::optional<int> prod;
    std::vector<bool> caps(n);
    I mx = 1LL << 32;
    for (int m = 0; m < (1 << n); ++m) {
      I p = 1;
      int s = 0, j = 0;
      V ss(n);
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          p *= a[i];
          s += (j++ % 2 ? -1 : 1) * a[i];
          for (int x = 1; x <= n; ++x) {
            ss[x - 1] += std::min(x, a[i]);
          }
        }
      }
      if (j && s == alt && p <= lim) {
        prod = std::max(prod.value_or(-1), int(p));
      }
      for (int x = 0; x < n; ++x) {
        if (ss[x] == K) {
          caps[x] = true;
        }
      }
      if (!n) {
        if (!q) {
          mx = 0;
        }
        continue;
      }
      if (!(m >> (n - 1)) || j != q) {
        continue;
      }
      unsigned peak = 0, t = 0;
      for (int i = 0; i < n; ++i) {
        t ^= b[i];
        if (m >> i & 1) {
          peak = std::max(peak, t);
          t = 0;
        }
      }
      mx = std::min<I>(mx, peak);
    }
    assert(alternating_sum_capped_product(a, alt, lim) == prod);
    assert(capped_subset_target_profile(a, K) == caps);
    auto f = minimax_block_xor_cuts(b, q);
    assert((f ? I(f->peak) : 1LL << 32) == mx);
    if (f) {
      int pos = 0;
      unsigned actual = 0;
      for (int r : f->ends) {
        unsigned t = 0;
        assert(pos < r);
        while (pos < r) {
          t ^= b[pos++];
        }
        actual = std::max(actual, t);
      }
      assert(pos == n && int(f->ends.size()) == q && actual == f->peak);
    }
    tests += 3;
    std::set<std::pair<int, int>> bowls;
    V counts(n), spread;
    int longest = 0;
    for (int l = 0; l < n; ++l) {
      for (int r = l; r < n; ++r) {
        int p = 0;
        unsigned x = 0;
        for (int j = l; j <= r; ++j) {
          p += b[j] % 2 ? -1 : 1;
          x ^= b[j];
        }
        if (p == bal && x == xr) {
          longest = std::max(longest, r - l + 1);
        }
        auto mm = std::minmax_element(v.begin() + l, v.begin() + r + 1);
        spread.push_back(*mm.second - *mm.first);
        if (r - l >= 2) {
          if (std::min(v[l], v[r]) > *std::max_element(v.begin() + l + 1, v.begin() + r)) {
            bowls.emplace(l, r + 1);
          }
          counts[r] +=
              (v[l] == v[r] && v[l] == std::accumulate(v.begin() + l + 1, v.begin() + r, 0));
        }
      }
    }
    int count = g() % 51;
    std::sort(spread.rbegin(), spread.rend());
    spread.resize(std::min(spread.size(), std::size_t(count)));
    auto got = largest_window_spread_intervals(v, count);
    assert(got.size() == spread.size());
    std::set<std::pair<int, int>> uniq;
    for (std::size_t i = 0; i < got.size(); ++i) {
      auto z = got[i];
      assert(z.spread == spread[i] && uniq.emplace(z.left, z.end).second);
      auto mm = std::minmax_element(v.begin() + z.left, v.begin() + z.end);
      assert(*mm.second - *mm.first == z.spread);
    }
    auto list = strict_bowl_endpoints(v);
    assert(decltype(bowls)(list.begin(), list.end()) == bowls && list.size() == bowls.size());
    auto pp = balanced_parity_xor_window(b, xr, bal);
    assert((pp ? pp->second - pp->first : 0) == longest);
    assert(equal_endpoints_interior_sums(v) == counts);
    tests += 4;
  }
  auto sample = [&](bool ok) {
    assert(ok);
    ++samples;
  };
  sample(alternating_sum_capped_product({1, 2, 3}, 2, 10) == 6);
  sample(minimax_block_xor_cuts({1, 2, 3}, 2)->peak == 1);
  sample(minimax_block_xor_cuts({2, 3, 3, 2}, 3)->peak == 2);
  sample(minimax_block_xor_cuts({1, 1, 2, 3, 1}, 2)->peak == 0);
  auto total = [](V a, int k) {
    I s = 0;
    for (auto z : largest_window_spread_intervals(a, k)) {
      s += z.spread;
    }
    return s;
  };
  sample(total({1, 3, 2}, 2) == 4);
  sample(total({4, 2, 5, 1}, 3) == 12);
  sample(capped_subset_target_profile({4, 3, 2, 4}, 5) ==
         std::vector<bool>({false, false, true, true}));
  auto eq = [](V a) {
    auto x = equal_endpoints_interior_sums(a);
    return std::accumulate(x.begin(), x.end(), 0);
  };
  sample(eq({9, 3, 3, 3, 9}) == 2);
  sample(eq({1, 2, 3, 4, 5}) == 0);
  sample(eq({-4, 4, 0, 0, -8, -4}) == 1);
  sample(strict_bowl_endpoints({2, 5, 3, 1, 4}).size() == 2);
  sample(strict_bowl_endpoints({5, 1, 2, 3, 4}).size() == 3);
  sample(strict_bowl_endpoints({1000000000, 999999999, 999999998}).empty());
  auto balanced = [](U a) {
    auto p = balanced_parity_xor_window(a);
    return p ? p->second - p->first : 0;
  };
  sample(balanced({3, 1, 3, 2, 0}) == 4);
  sample(balanced({3, 2, 8, 5, 4, 14, 9, 15}) == 8);
  sample(balanced({0}) == 0);
  assert(alternating_sum_capped_product({100, 100, 0}, 0, 1) == 0);
  assert(minimax_block_xor_cuts({0xffffffffu}, 1)->peak == 0xffffffffu);
  tests += 2;
  std::cout << tests << " independent comparisons, " << samples << " official cases\n";
}

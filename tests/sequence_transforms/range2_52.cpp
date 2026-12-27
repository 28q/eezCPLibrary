#include "daily/algorithm/LowerMedianWindowCounts.hpp"
#include "daily/algorithm/CarryFreeWindowStarts.hpp"
#include "daily/algorithm/WeightedFixedSpanCoverage.hpp"
#include "daily/algorithm/HistogramAnchorRectangles.hpp"
#include "daily/algorithm/ProductSignIntervalProfile.hpp"
#include "daily/algorithm/AlternatingCouponRepeatCosts.hpp"
#include "daily/algorithm/OneTwoStepFinishLaw.hpp"
#include "daily/algorithm/NondecreasingResidueChangeWords.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <numeric>
using namespace eez::daily;
using V = std::vector<int>;
using M = ModInt<998244353>;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 g(521922);
  for (int z = 0; z < 1300; ++z) {
    int n = int(g() % 11), v = int(g() % 8) - 4;
    V a(n), h(n);
    std::vector<std::uint32_t> u(n);
    std::vector<std::pair<int, int>> points;
    for (int i = 0; i < n; ++i) {
      a[i] = int(g() % 7) - 3;
      h[i] = int(g() % 9);
      u[i] = (g() % 6 == 0 ? (1u << 31) : 0u) | std::uint32_t(g() % 16);
      points.emplace_back(a[i], h[i]);
    }
    auto med = lower_median_window_counts(a, v);
    auto carry = carry_free_window_starts(u);
    auto hist = histogram_anchor_rectangles(h);
    auto signs = product_sign_interval_profile(a);
    V rhs(n), xmin(n);
    std::vector<std::int64_t> area(n);
    std::array<std::uint64_t, 3> cnt{};
    std::array<std::optional<std::pair<int, int>>, 3> longest{};
    for (int r = 0; r < n; ++r) {
      xmin[r] = r;
      for (int l = 0; l <= r; ++l) {
        V c(a.begin() + l, a.begin() + r + 1);
        std::sort(c.begin(), c.end());
        rhs[r] += c[(r - l) / 2] == v;
        int sgn = 1, m = 100;
        bool ok = true;
        std::uint32_t mask = 0;
        for (int j = l; j <= r; ++j) {
          sgn *= int(a[j] > 0) - int(a[j] < 0);
          m = std::min(m, h[j]);
          if (mask & u[j]) {
            ok = false;
          }
          mask |= u[j];
        }
        if (ok) {
          xmin[r] = std::min(xmin[r], l);
        }
        for (int j = l; j <= r; ++j) {
          area[j] = std::max(area[j], std::int64_t(m) * (r - l + 1));
        }
        auto t = sgn + 1;
        ++cnt[t];
        if (!longest[t] || r - l + 1 > longest[t]->second - longest[t]->first) {
          longest[t] = std::pair{l, r + 1};
        }
      }
    }
    assert(rhs == med && carry == xmin);
    assert(signs.count == cnt && signs.longest == longest);
    checks += 4;
    for (int i = 0; i < n; ++i) {
      auto [s, l, r] = hist[i];
      assert(s == area[i] && l <= i && i < r && r <= n &&
             s == std::int64_t(r - l) * (*std::min_element(h.begin() + l, h.begin() + r)));
      ++checks;
    }
    int k = int(g() % 4), w = int(g() % 6), best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      if (std::popcount(unsigned(mask)) <= k) {
        int sum = 0;
        for (auto [p, val] : points) {
          bool hit = false;
          for (int j = 0; j < n; ++j) {
            if ((mask >> j & 1) && a[j] <= p && p <= a[j] + w) {
              hit = true;
            }
          }
          if (hit) {
            sum += val;
          }
        }
        best = std::max(best, sum);
      }
    }
    auto q = weighted_fixed_span_coverage(points, w, k);
    assert(q.weight == best && int(q.starts.size()) <= k);
    int replay = 0;
    for (auto [p, val] : points) {
      bool hit = false;
      for (int s : q.starts) {
        if (s <= p && p <= s + w) {
          hit = true;
        }
      }
      if (hit) {
        replay += val;
      }
    }
    assert(replay == best);
    ++checks;
  }
  assert((lower_median_window_counts({std::numeric_limits<int>::max()},
                                     std::numeric_limits<int>::max()) == V{1}));
  auto edge = weighted_fixed_span_coverage(
      {{std::numeric_limits<int>::min(), 1}, {std::numeric_limits<int>::max(), 2}},
      std::numeric_limits<std::int64_t>::max(), 1);
  assert(edge.weight == 3);
  for (int h = 0; h < 40; ++h) {
    for (int p = 0; p <= 100; p += 10) {
      auto ans = one_two_step_finish_law(h, p);
      std::vector<M> cur(h + 1);
      cur[0] = 1;
      M expectation = 0;
      for (int i = 0; i <= h; ++i) {
        M finish = cur[h];
        assert(ans.probability[i] == int(finish.value()));
        expectation += M(i) * finish;
        ++checks;
        std::vector<M> next(h + 1);
        for (int j = 0; j < h; ++j) {
          next[j + 1] += cur[j] * M(100 - p) / M(100);
          next[std::min(h, j + 2)] += cur[j] * M(p) / M(100);
        }
        cur.swap(next);
      }
      assert(ans.expected == int(expectation.value()));
      ++checks;
    }
  }
  for (int n = 1; n <= 8; ++n) {
    auto z = alternating_coupon_repeat_costs(n);
    M a = 0, b = 0;
    assert(z[n].current == 0 && z[n].other == 0);
    for (int i = n - 1; i >= 0; --i) {
      M p = M(i) / M(n), even = M(1) / (M(1) + p), odd = p * even;
      // Geometric repeat count T: E[ceil(T/2)] and E[floor(T/2)] follow summing tail probabilities.
      M own = p / (M(1) - p * p) + even * b + odd * a;
      M other = p * p / (M(1) - p * p) + even * a + odd * b;
      assert(z[i].current == int(own.value()) && z[i].other == int(other.value()));
      a = own;
      b = other;
      ++checks;
    }
  }
  for (int n = 1; n <= 8; ++n) {
    for (int m = 0; m <= 12; ++m) {
      int cnt = 0;
      auto rec = [&](auto &&self, int i, int last) -> void {
        if (i == n) {
          ++cnt;
          return;
        }
        for (int x = std::max(last, 0); x <= m; ++x) {
          if (last < 0 || x % 3 != last % 3) {
            self(self, i + 1, x);
          }
        }
      };
      rec(rec, 0, -1);
      assert(nondecreasing_residue_change_words(n, m) == cnt);
      ++checks;
    }
  }
  auto lower = [&](V a, int k) {
    auto z = lower_median_window_counts(a, k);
    return std::accumulate(z.begin(), z.end(), 0);
  };
  assert(lower({3, 2, 1, 4, 5}, 4) == 3 && lower({2, 3, 1}, 3) == 1);
  samples += 2;
  auto nice = [&](std::vector<std::uint32_t> u) {
    auto z = carry_free_window_starts(u);
    int b = 0;
    for (int i = 0; i < int(u.size()); ++i) {
      b = std::max(b, i - z[i] + 1);
    }
    return b;
  };
  assert(nice({1, 3, 8, 48, 10}) == 3 && nice({3, 1, 5, 11, 13}) == 1);
  samples += 2;
  auto prizes = [&](V a, int w) {
    std::vector<std::pair<int, int>> t;
    for (int x : a) {
      t.emplace_back(x, 1);
    }
    return weighted_fixed_span_coverage(t, w, 2).weight;
  };
  assert(prizes({1, 1, 2, 2, 3, 3, 5}, 2) == 7 && prizes({1, 2, 3, 4}, 0) == 2);
  samples += 2;
  assert(histogram_anchor_rectangles({1, 4, 3, 7, 4, 5})[3].area == 15 &&
         histogram_anchor_rectangles({5, 5, 4, 5, 4, 1, 1, 1})[0].area == 20);
  samples += 2;
  auto pos = [&](V a) {
    auto t = product_sign_interval_profile(a).longest[2];
    return t ? t->second - t->first : 0;
  };
  assert(pos({1, -2, -3, 4}) == 4 && pos({0, 1, -2, -3, -4}) == 3 && pos({-1, -2, -3, 0, 1}) == 2);
  samples += 3;
  {
    auto v = carry_free_window_starts({2, 5, 4, 6});
    std::int64_t total = 0;
    for (int j = 0; j < int(v.size()); ++j) {
      total += j - v[j] + 1;
    }
    assert(total == 5);
  }
  ++samples;
  {
    auto v = carry_free_window_starts({0, 0, 0, 0, 0, 0, 0, 0, 0});
    std::int64_t total = 0;
    for (int j = 0; j < int(v.size()); ++j) {
      total += j - v[j] + 1;
    }
    assert(total == 45);
  }
  ++samples;
  {
    auto v = carry_free_window_starts(
        {885, 8, 1, 128, 83, 32, 256, 206, 639, 16, 4, 128, 689, 32, 8, 64, 885, 969, 1});
    std::int64_t total = 0;
    for (int j = 0; j < int(v.size()); ++j) {
      total += j - v[j] + 1;
    }
    assert(total == 37);
  }
  ++samples;
  {
    auto q = alternating_coupon_repeat_costs(1);
    assert(q[0].current == 0 && q[0].other == 0);
  }
  ++samples;
  {
    auto q = alternating_coupon_repeat_costs(2);
    assert(q[0].current == 332748118 && q[0].other == 665496236);
  }
  ++samples;
  {
    auto q = alternating_coupon_repeat_costs(3);
    assert(q[0].current == 174692763 && q[0].other == 324429416);
  }
  ++samples;
  assert(one_two_step_finish_law(3, 10).expected == 229596204);
  ++samples;
  assert(one_two_step_finish_law(5, 100).expected == 3);
  ++samples;
  assert(one_two_step_finish_law(280, 59).expected == 567484387);
  ++samples;
  assert(nondecreasing_residue_change_words(3, 4) == 8);
  ++samples;
  assert(nondecreasing_residue_change_words(276, 10000000) == 909213205);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

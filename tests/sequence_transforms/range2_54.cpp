#include "daily/algorithm/SingletonBearingWindowCounts.hpp"
#include "daily/algorithm/OneReplacementLisPrefixes.hpp"
#include "daily/algorithm/BestMeanWindowByStart.hpp"
#include "daily/algorithm/VisibleSkylineThreshold.hpp"
#include "daily/algorithm/DynamicAddMultiplyFold.hpp"
#include "daily/algorithm/PeriodicPickWeightOptimum.hpp"
#include "daily/algorithm/OrderedNumeralConcatenationTotals.hpp"
#include <bit>
#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint64_t;
int main() {
  std::mt19937 g(549172);
  int checks = 0, samples = 0;
  for (int it = 0; it < 900; ++it) {
    int n = 1 + g() % 9;
    V a(n);
    for (int &v : a) {
      v = int(g() % 9) - 4;
    }
    auto cnt = singleton_bearing_window_counts(a);
    auto lis = one_replacement_lis_prefixes(a);
    auto means = best_mean_window_by_start(a);
    for (int r = 0; r < n; ++r) {
      int desired = 0;
      for (int l = 0; l <= r; ++l) {
        std::map<int, int> f;
        for (int j = l; j <= r; ++j) {
          ++f[a[j]];
        }
        desired += std::any_of(f.begin(), f.end(), [](auto e) { return e.second == 1; });
      }
      assert(cnt[r] == desired);
      auto copy = a;
      int best = 0;
      for (int pos = 0; pos <= r; ++pos) {
        for (int repl = -5; repl <= 5; ++repl) {
          copy[pos] = repl;
          V d(r + 1, 1);
          for (int j = 0; j <= r; ++j) {
            for (int i = 0; i < j; ++i) {
              if (copy[i] < copy[j]) {
                d[j] = std::max(d[j], 1 + d[i]);
              }
            }
          }
          copy[pos] = a[pos];
          best = std::max(best, *std::max_element(d.begin(), d.end()));
        }
      }
      assert(lis[r] == best);
      int end = r + 1;
      I sum = a[r], cur = 0;
      for (int j = r; j < n; ++j) {
        cur += a[j];
        if (cur * (end - r) >= sum * (j + 1 - r)) {
          sum = cur;
          end = j + 1;
        }
      }
      assert(means[r].sum == sum && means[r].end == end);
      checks += 3;
    }
    V w(1 + g() % 4);
    for (int &x : w) {
      x = int(g() % 7) - 3;
    }
    auto sel = periodic_pick_weight_optimum(a, w);
    I best = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      I score = 0;
      int j = 0;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          score += a[i] * w[j++ % w.size()];
        }
      }
      best = std::max(best, score);
    }
    assert(sel.score == best);
    I replay = 0;
    for (std::size_t j = 0; j < sel.indices.size(); ++j) {
      assert(sel.indices[j] >= 0 && sel.indices[j] < n &&
             (!j || sel.indices[j - 1] < sel.indices[j]));
      replay += a[sel.indices[j]] * w[j % w.size()];
    }
    assert(replay == best);
    ++checks;
    for (int &x : a) {
      x = int(g() % 128);
    }
    int base = 2 + g() % 7, mod = 1 + g() % 101;
    auto sums = ordered_numeral_concatenation_totals(a, base, mod);
    for (int j = 0; j < n; ++j) {
      int desire = 0;
      for (int i = 0; i < j; ++i) {
        int pow = base;
        while (pow <= a[j]) {
          pow *= base;
        }
        desire = (desire + a[i] * pow + a[j]) % mod;
      }
      assert(sums[j] == desire);
      ++checks;
    }
    std::vector<std::pair<int, int>> buildings;
    int x = 0;
    for (int i = 0; i < n; ++i) {
      x += int(g() % 5) + 1;
      buildings.emplace_back(x, int(g() % 15));
    }
    auto sk = visible_skyline_threshold(buildings);
    I num = -1, den = 1;
    for (int j = 0; j < n; ++j) {
      for (int i = 0; i < j; ++i) {
        auto [p, h] = buildings[i];
        auto [q, v] = buildings[j];
        I c = q * h - p * v, d = q - p;
        if (c * den > num * d) {
          num = c;
          den = d;
        }
      }
    }
    assert(bool(sk) == (num >= 0));
    if (sk) {
      assert(num * sk->denominator == den * sk->numerator && sk->front + 1 == sk->back);
    }
    ++checks;
    V b(n);
    for (int &v : a) {
      v = 1 + g() % 4;
    }
    for (int &v : b) {
      v = 1 + g() % 5;
    }
    DynamicAddMultiplyFold index(a, b);
    for (int turn = 0; turn < 20; ++turn) {
      int i = g() % n;
      if (g() % 2) {
        a[i] = 1 + g() % 5;
        index.set_add(i, a[i]);
      } else {
        b[i] = 1 + g() % 5;
        index.set_factor(i, b[i]);
      }
      int l = g() % (n + 1), r = l + g() % (n - l + 1);
      U start = g() % 6, bestv = 0;
      for (int mask = 0; mask < (1 << (r - l)); ++mask) {
        U v = start;
        for (int j = l; j < r; ++j) {
          if (mask >> (j - l) & 1) {
            v *= U(b[j]);
          } else {
            v += U(a[j]);
          }
        }
        bestv = std::max(v, bestv);
      }
      assert(index.maximum(l, r, start) == bestv);
      ++checks;
    }
  }
  bool overflow = false;
  try {
    DynamicAddMultiplyFold({1}, {2}).maximum(0, 1, std::numeric_limits<U>::max());
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  assert((one_replacement_lis_prefixes(
              {std::numeric_limits<int>::max(), std::numeric_limits<int>::min()}) == V{1, 2}));
  assert(!visible_skyline_threshold({{1, 1}, {2, 100}}));
  {
    auto z = singleton_bearing_window_counts({2, 2, 1, 2, 1});
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 12);
  }
  ++samples;
  {
    auto z = singleton_bearing_window_counts({4, 4, 4, 4});
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 4);
  }
  ++samples;
  {
    auto z = singleton_bearing_window_counts({1, 2, 1, 4, 3, 3, 3, 2, 2, 4});
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 47);
  }
  ++samples;
  {
    assert(one_replacement_lis_prefixes({3, 2, 2, 4}).back() == 3);
  }
  ++samples;
  {
    assert(one_replacement_lis_prefixes({4, 5, 3, 6, 7}).back() == 4);
  }
  ++samples;
  {
    auto z = best_mean_window_by_start({1, 1, 4, 5, 3});
    std::vector<double> answers{2.8, 3.33333333, 4.5, 5, 3};
    for (int j = 0; j < int(z.size()); ++j) {
      assert(std::abs(double(z[j].sum) / (z[j].end - j) - answers[j]) < 1e-7);
    }
  }
  ++samples;
  {
    auto z = best_mean_window_by_start({999999, 1, 1000000});
    std::vector<double> answers{999999, 500000.5, 1000000};
    for (int j = 0; j < int(z.size()); ++j) {
      assert(std::abs(double(z[j].sum) / (z[j].end - j) - answers[j]) < 1e-7);
    }
  }
  ++samples;
  {
    auto z = visible_skyline_threshold({{3, 2}, {5, 4}, {7, 5}});
    assert(z && std::abs(double(z->numerator) / z->denominator - 1.5) < 1e-7);
  }
  ++samples;
  {
    auto z = visible_skyline_threshold({{1, 1}, {2, 100}});
    assert(!z);
  }
  ++samples;
  {
    auto z = visible_skyline_threshold({{1, 1}, {2, 2}, {3, 3}});
    assert(z && std::abs(double(z->numerator) / z->denominator - 0) < 1e-7);
  }
  ++samples;
  {
    auto z = visible_skyline_threshold({{10, 10}, {17, 5}, {20, 100}, {27, 270}});
    assert(z && std::abs(double(z->numerator) / z->denominator - 17.142857142857142) < 1e-7);
  }
  ++samples;
  {
    DynamicAddMultiplyFold z({3, 2, 4}, {1, 2, 2});
    assert(z.maximum(0, 3) == 12);
    z.set_add(0, 1);
    assert(z.maximum(0, 3) == 7);
  }
  ++samples;
  {
    DynamicAddMultiplyFold z({65, 32, 12, 5, 8, 312}, {4, 1, 3, 15, 16, 2});
    assert(z.maximum(1, 6) == 46080);
    assert(z.maximum(0, 5) == 69840);
    z.set_add(4, 6);
    z.set_factor(3, 9);
    assert(z.maximum(1, 6) == 27648);
    assert(z.maximum(2, 5) == 1728);
  }
  ++samples;
  {
    assert(periodic_pick_weight_optimum({1, 5, 3, 2, 7}, {1, 2}).score == 28LL);
  }
  ++samples;
  {
    assert(periodic_pick_weight_optimum({1000000000, 1000000000}, {1, 2}).score == 3000000000LL);
  }
  ++samples;
  {
    auto z = ordered_numeral_concatenation_totals({3, 14, 15});
    assert(std::accumulate(z.begin(), z.end(), I(0)) % 998244353 == 2044);
  }
  ++samples;
  {
    auto z = ordered_numeral_concatenation_totals({1001, 5, 1000000, 1000000000, 100000});
    assert(std::accumulate(z.begin(), z.end(), I(0)) % 998244353 == 625549048);
  }
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

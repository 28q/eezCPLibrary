#include "daily/algorithm/PrefixValueSetEquality.hpp"
#include "daily/algorithm/CardFlipVisibleSumCosts.hpp"
#include "daily/algorithm/UniformFillOrderExpectation.hpp"
#include "daily/algorithm/RankedMixtureConcentration.hpp"
#include "daily/algorithm/RangeDisjointPairTripleStats.hpp"
#include "daily/algorithm/AlternatingDiceFinishRace.hpp"
#include "daily/algorithm/TwoColorsPerWindowWordCount.hpp"
#include <cassert>
#include <cmath>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint64_t;
using P = std::pair<int, int>;
int main() {
  constexpr I mod = 998244353;
  auto power = [&](I x, I e) {
    I z = 1;
    while (e) {
      if (e & 1) {
        z = z * x % mod;
      }
      x = x * x % mod;
      e /= 2;
    }
    return z;
  };
  std::mt19937 g(501229);
  int checks = 0, samples = 0;
  for (int it = 0; it < 720; it++) {
    int n = g() % 10, m = g() % 10;
    V a(n), b(m);
    for (int &x : a) {
      x = int(g() % 11) - 5;
    }
    for (int &x : b) {
      x = int(g() % 11) - 5;
    }
    PrefixValueSetEquality q(a, b);
    for (int i = 0; i <= n; i++) {
      for (int j = 0; j <= m; j++) {
        assert(q.equal(i, j) == (std::set<int>(a.begin(), a.begin() + i) ==
                                 std::set<int>(b.begin(), b.begin() + j)));
        ++checks;
      }
    }
    std::vector<P> cards(n);
    int w = 0;
    for (auto &[x, y] : cards) {
      x = g() % 6;
      y = g() % 7;
      w += std::max(x, y);
    }
    V want(w + 1, -1);
    for (int mask = 0; mask < (1 << n); mask++) {
      int sum = 0, c = 0;
      for (int j = 0; j < n; j++) {
        if (mask >> j & 1) {
          sum += cards[j].second;
          ++c;
        } else {
          sum += cards[j].first;
        }
      }
      if (want[sum] < 0 || c < want[sum]) {
        want[sum] = c;
      }
    }
    assert(want == card_flip_visible_sum_costs(cards));
    checks += w + 1;
    std::vector<P> ranges;
    std::vector<P> wantf;
    for (int l = 0; l <= n; l++) {
      for (int r = l; r <= n; r++) {
        ranges.emplace_back(l, r);
        std::multiset<int> cells(a.begin() + l, a.begin() + r);
        int pairs = 0, trip = 0;
        while (!cells.empty()) {
          auto x = *cells.begin();
          cells.erase(cells.begin());
          auto p = cells.find(x);
          if (p != cells.end()) {
            ++pairs;
            cells.erase(p);
          }
        }
        for (int i = l; i < r; i++) {
          for (int j = i + 1; j < r; j++) {
            for (int k = j + 1; k < r; k++) {
              trip += a[i] == a[j] && a[i] == a[k];
            }
          }
        }
        wantf.emplace_back(pairs, trip);
      }
    }
    auto stat = range_disjoint_pair_triple_stats(a, ranges);
    for (std::size_t j = 0; j < stat.size(); j++) {
      assert(stat[j].disjoint_pairs == wantf[j].first &&
             stat[j].equal_triples == U(wantf[j].second));
      ++checks;
    }
  }
  for (int it = 0; it < 180; it++) {
    int n = 1 + g() % 6, m = 1 + g() % 4;
    V a(n), v(n);
    for (int &x : a) {
      x = g() % (m + 1);
    }
    std::vector<I> sums(n);
    I ways = 0;
    auto rec = [&](auto &&self, int i) -> void {
      if (i == n) {
        V s = v;
        std::sort(s.begin(), s.end());
        for (int j = 0; j < n; j++) {
          sums[j] += s[j];
        }
        ++ways;
        return;
      }
      for (int y = 1; y <= m; y++) {
        if (a[i] == 0 || a[i] == y) {
          v[i] = y;
          self(self, i + 1);
        }
      }
    };
    rec(rec, 0);
    for (int i = 0; i < n; i++) {
      assert(uniform_fill_order_expectation(a, m, i + 1) == sums[i] * power(ways, mod - 2) % mod);
      ++checks;
    }
  }
  for (int it = 0; it < 260; it++) {
    std::vector<P> a(g() % 6), b(g() % 6);
    for (auto *p : {&a, &b}) {
      for (auto &[s, w] : *p) {
        s = g() % 10;
        w = g() % 10;
        if (!s && !w) {
          s = 1;
        }
      }
    }
    std::vector<P> frac;
    for (auto [s, w] : a) {
      for (auto [x, y] : b) {
        frac.emplace_back(s + x, s + w + x + y);
      }
    }
    std::sort(frac.begin(), frac.end(),
              [](P x, P y) { return x.first * y.second > y.first * x.second; });
    for (int k = 0; k <= int(frac.size()) + 1; k++) {
      auto p = ranked_mixture_concentration(a, b, k);
      if (k > 0 && k <= int(frac.size())) {
        assert(p && std::abs(*p - static_cast<long double>(frac[k - 1].first) /
                                      frac[k - 1].second) < 1e-12L);
      } else {
        assert(!p);
      }
      ++checks;
    }
  }
  for (int goal = 1; goal <= 7; goal++) {
    for (int p = 1; p <= 4; p++) {
      for (int q = 1; q <= 4; q++) {
        std::vector<std::vector<I>> a(goal + 1, std::vector<I>(goal + 1)), b = a;
        for (int i = 0; i < goal; i++) {
          b[goal][i] = 1;
        }
        for (int x = goal - 1; x >= 0; x--) {
          for (int y = goal - 1; y >= 0; y--) {
            I l = 0, r = 0;
            for (int d = 1; d <= p; d++) {
              l += b[std::min(goal, x + d)][y];
            }
            for (int d = 1; d <= q; d++) {
              r += a[x][std::min(goal, y + d)];
            }
            a[x][y] = l % mod * power(p, mod - 2) % mod;
            b[x][y] = r % mod * power(q, mod - 2) % mod;
            assert(alternating_dice_finish_race(goal, x, y, p, q) == a[x][y]);
            ++checks;
          }
        }
      }
    }
  }
  for (int n = 0; n <= 8; n++) {
    for (int c = 0; c <= 4; c++) {
      for (int k = 1; k <= n + 1; k++) {
        int words = 1;
        for (int j = 0; j < n; j++) {
          words *= c;
        }
        int count = 0;
        for (int w = 0; w < words; w++) {
          int t = w;
          V v(n);
          for (int &i : v) {
            i = t % c;
            t /= c;
          }
          bool ok = true;
          for (int j = k; j <= n; j++) {
            if (std::set<int>(v.begin() + j - k, v.begin() + j).size() > 2) {
              ok = false;
            }
          }
          count += ok;
        }
        assert(two_colors_per_window_word_count(n, k, c) == count);
        ++checks;
      }
    }
  }
  {
    PrefixValueSetEquality z({1, 2, 3, 4, 5}, {1, 2, 2, 4, 3});
    assert(z.equal(1, 1) == true);
    assert(z.equal(2, 2) == true);
    assert(z.equal(2, 3) == true);
    assert(z.equal(3, 3) == false);
    assert(z.equal(4, 4) == false);
    assert(z.equal(4, 5) == true);
    assert(z.equal(5, 5) == false);
    ++samples;
  }
  {
    auto z = card_flip_visible_sum_costs({{0, 2}, {1, 0}, {0, 3}});
    z.resize(7, -1);
    assert(z == V({1, 0, 2, 1, 1, 3, 2}));
    ++samples;
  }
  {
    auto z = card_flip_visible_sum_costs({{1, 1}, {0, 1}});
    z.resize(4, -1);
    assert(z == V({-1, 0, 1, -1}));
    ++samples;
  }
  {
    auto z = card_flip_visible_sum_costs({{0, 1}, {0, 3}, {1, 0}, {0, 5}, {0, 2}});
    z.resize(13, -1);
    assert(z == V({1, 0, 1, 1, 1, 2, 1, 2, 2, 2, 3, 3, 4}));
    ++samples;
  }
  {
    assert(uniform_fill_order_expectation({2, 0, 4}, 5, 2) == 3);
    ++samples;
  }
  {
    assert(uniform_fill_order_expectation({0, 0}, 3, 1) == 221832080);
    ++samples;
  }
  {
    assert(uniform_fill_order_expectation({6, 5, 0, 2, 0, 0, 0, 15, 0, 0}, 20, 7) == 617586310);
    ++samples;
  }
  {
    auto z = ranked_mixture_concentration({{1, 2}, {4, 1}, {1, 4}}, {{1, 4}}, 1);
    assert(z && std::abs(100 * *z - 50.000000000000000L) < 1e-8L);
    ++samples;
  }
  {
    auto z = ranked_mixture_concentration({{6, 4}, {10, 1}}, {{5, 8}, {9, 6}}, 2);
    assert(z && std::abs(100 * *z - 62.500000000000000L) < 1e-8L);
    ++samples;
  }
  {
    auto z = ranked_mixture_concentration({{5, 4}, {1, 6}, {7, 4}, {9, 8}},
                                          {{2, 2}, {5, 6}, {6, 7}, {5, 3}, {8, 1}}, 10);
    assert(z && std::abs(100 * *z - 54.166666666666664L) < 1e-8L);
    ++samples;
  }
  {
    auto z = range_disjoint_pair_triple_stats({1, 2, 3, 2, 3, 1, 3, 1, 2, 3},
                                              {{5, 10}, {4, 8}, {2, 6}, {3, 4}, {0, 6}, {0, 10}});
    V got;
    for (auto a : z) {
      got.push_back(a.disjoint_pairs);
    }
    assert(got == V({2, 2, 1, 0, 3, 4}));
    ++samples;
  }
  {
    assert(alternating_dice_finish_race(4, 2, 3, 3, 2) == 665496236);
    ++samples;
  }
  {
    assert(alternating_dice_finish_race(6, 4, 2, 1, 1) == 1);
    ++samples;
  }
  {
    assert(alternating_dice_finish_race(100, 1, 1, 10, 10) == 264077814);
    ++samples;
  }
  {
    assert(two_colors_per_window_word_count(3, 3, 3) == 21);
    ++samples;
  }
  {
    assert(two_colors_per_window_word_count(10, 5, 2) == 1024);
    ++samples;
  }
  {
    assert(two_colors_per_window_word_count(998, 244, 353) == 952364159);
    ++samples;
  }
  std::cout << checks << " independent comparisons and " << samples << " AtCoder fixtures\n";
}

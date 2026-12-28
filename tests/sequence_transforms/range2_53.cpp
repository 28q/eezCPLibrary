#include "daily/algorithm/NearlyEqualNeighborTransfers.hpp"
#include "daily/algorithm/FixedColorContactWords.hpp"
#include "daily/algorithm/DigitPartitionProductPrefixes.hpp"
#include "daily/algorithm/DifferentMiddleSandwichTriples.hpp"
#include "daily/algorithm/OrderedNonemptyRunSubsequences.hpp"
#include "daily/algorithm/OrderedMaskedDigitRows.hpp"
#include "daily/algorithm/TwoManhattanBudgetSequences.hpp"
#include "daily/algorithm/SharedTrayDrainRefillCount.hpp"
#include <cassert>
#include <bit>
#include <functional>
#include <cstdlib>
#include <iostream>
#include <random>
#include <set>
#include <queue>
#include <numeric>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
int main() {
  std::mt19937 g(531932);
  int checks = 0, samples = 0;
  for (int it = 0; it < 700; ++it) {
    int n = 1 + g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 7) - 3;
    }
    auto plan = nearly_equal_neighbor_transfers(a);
    I total = std::accumulate(a.begin(), a.end(), I(0));
    I base = total / n;
    if (total < 0 && total % n) {
      --base;
    }
    int r = int(total - base * n);
    I best = std::numeric_limits<I>::max();
    for (int mask = 0; mask < 1 << n; ++mask) {
      if (std::popcount(unsigned(mask)) == r) {
        I partial = 0, cost = 0;
        for (int i = 0; i < n; ++i) {
          partial += I(a[i]) - base - (mask >> i & 1);
          cost += std::abs(partial);
        }
        best = std::min(best, cost);
      }
    }
    assert(plan.moves == best &&
           std::accumulate(plan.target.begin(), plan.target.end(), I(0)) == total);
    assert(*std::max_element(plan.target.begin(), plan.target.end()) -
               *std::min_element(plan.target.begin(), plan.target.end()) <=
           1);
    for (int i = 0; i < n; ++i) {
      assert(I(a[i]) + (i ? plan.flow_right[i - 1] : 0) - (i + 1 < n ? plan.flow_right[i] : 0) ==
             plan.target[i]);
    }
    ++checks;
    auto z = different_middle_sandwich_triples(a);
    for (int i = 0; i < n; ++i) {
      int ways = 0;
      for (int j = 0; j < i; ++j) {
        for (int k = i + 1; k < n; ++k) {
          ways += (a[j] == a[k] && a[i] != a[j]);
        }
      }
      assert(z[i] == ways);
      ++checks;
    }
    V order{-1, 0, 2};
    int blocks = 0;
    for (int mask = 0; mask < 1 << n; ++mask) {
      V runs;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          if (runs.empty() || runs.back() != a[i]) {
            runs.push_back(a[i]);
          }
        }
      }
      blocks += runs == order;
    }
    assert(ordered_nonempty_run_subsequences(a, order, 17) == blocks % 17);
    ++checks;
    int radix = 2 + g() % 5, mod = 1 + g() % 251;
    for (int &x : a) {
      x = g() % radix;
    }
    auto dp = digit_partition_product_prefixes(a, radix, mod);
    for (int i = 0; i < n; ++i) {
      I sum = 0;
      for (int cuts = 0; cuts < 1 << i; ++cuts) {
        I prod = 1, num = 0;
        for (int j = 0; j <= i; ++j) {
          num = (num * radix + a[j]) % mod;
          if (j == i || (cuts >> j & 1)) {
            prod = prod * num % mod;
            num = 0;
          }
        }
        sum += prod;
      }
      assert(dp[i] == sum % mod);
      ++checks;
    }
  }
  for (int r = 0; r <= 4; ++r) {
    for (int g0 = 0; g0 <= 4; ++g0) {
      for (int b = 0; b <= 3; ++b) {
        V a(r + g0 + b, 2);
        std::fill_n(a.begin(), r, 0);
        std::fill_n(a.begin() + r, g0, 1);
        V hist(std::min(r, g0) + 1);
        do {
          int k = 0;
          for (std::size_t i = 1; i < a.size(); ++i) {
            k += !a[i - 1] && a[i] == 1;
          }
          ++hist[k];
        } while (std::next_permutation(a.begin(), a.end()));
        for (int k = 0; k < int(hist.size()); ++k) {
          assert(fixed_color_contact_words(r, g0, b, k) == hist[k]);
          ++checks;
        }
      }
    }
  }
  for (int it = 0; it < 300; ++it) {
    int n = 1 + g() % 4, w = 1 + g() % 3, base = 2 + g() % 2;
    std::vector<std::string> a(n, std::string(w, '0'));
    int blanks = 0;
    for (auto &s : a) {
      for (char &ch : s) {
        if (g() % 3 == 0 && blanks < 6) {
          ch = '?';
          ++blanks;
        } else {
          ch = char('0' + g() % base);
        }
      }
    }
    int expected = 0;
    auto rec = [&](auto &&self, int i, int j) -> void {
      if (i == n) {
        expected += std::adjacent_find(a.begin(), a.end(), std::greater_equal<>()) == a.end();
        return;
      }
      if (j == w) {
        self(self, i + 1, 0);
        return;
      }
      if (a[i][j] != '?') {
        self(self, i, j + 1);
        return;
      }
      for (int d = 0; d < base; ++d) {
        a[i][j] = char('0' + d);
        self(self, i, j + 1);
      }
      a[i][j] = '?';
    };
    rec(rec, 0, 0);
    assert(ordered_masked_digit_rows(a, base) == expected);
    ++checks;
  }
  for (int k = 0; k < 650; ++k) {
    int n = g() % 5, A = g() % 6, B = g() % 6;
    V x(n), y(n);
    for (int &i : x) {
      i = int(g() % 7) - 3;
    }
    for (int &i : y) {
      i = int(g() % 7) - 3;
    }
    int cnt = 0;
    auto rec = [&](auto &&self, int i, int a, int b) -> void {
      if (i == n) {
        ++cnt;
        return;
      }
      for (int v = x[i] - a; v <= x[i] + a; ++v) {
        if (std::abs(v - y[i]) <= b) {
          self(self, i + 1, a - std::abs(v - x[i]), b - std::abs(v - y[i]));
        }
      }
    };
    rec(rec, 0, A, B);
    assert(two_manhattan_budget_sequences(x, y, A, B) == cnt);
    ++checks;
  }
  for (int n = 1; n <= 5; ++n) {
    int count = 1;
    for (int i = 0; i < n; ++i) {
      count *= 4;
    }
    for (int code = 0; code < count; ++code) {
      V a(n);
      int c = code;
      for (int &x : a) {
        x = c % 4;
        c /= 4;
      }
      int s = std::accumulate(a.begin(), a.end(), 0);
      std::set<V> reach{a};
      std::queue<V> q;
      q.push(a);
      while (!q.empty()) {
        auto u = q.front();
        q.pop();
        V b = u;
        for (int &x : b) {
          if (x) {
            --x;
          }
        }
        if (reach.insert(b).second) {
          q.push(b);
        }
        if (std::accumulate(u.begin(), u.end(), 0) + n <= s) {
          for (int &x : u) {
            ++x;
          }
          if (reach.insert(u).second) {
            q.push(u);
          }
        }
      }
      assert(shared_tray_drain_refill_count(a) == reach.size());
      ++checks;
    }
  }
  assert(nearly_equal_neighbor_transfers({}).moves == 0 && ordered_masked_digit_rows({}) == 1 &&
         ordered_nonempty_run_subsequences({}, {}) == 1 && shared_tray_drain_refill_count({}) == 1);
  auto special = [&](V a) { return ordered_nonempty_run_subsequences(a, {0, 1, 2}); };
  assert(special({0, 1, 2, 2}) == 3 && special({2, 2, 0, 0}) == 0 &&
         special({0, 1, 2, 0, 1, 2}) == 7);
  samples += 3;
  assert(nearly_equal_neighbor_transfers({2, 7, 6}).moves == 4);
  ++samples;
  assert(nearly_equal_neighbor_transfers({-2, -5, -2}).moves == 2);
  ++samples;
  assert(nearly_equal_neighbor_transfers({1, 1, 1, 1, -7}).moves == 13);
  ++samples;
  assert(fixed_color_contact_words(2, 1, 1, 1) == 6);
  ++samples;
  assert(fixed_color_contact_words(1000000, 1000000, 1000000, 1000000) == 80957240);
  ++samples;
  assert(digit_partition_product_prefixes({2, 3, 4}).back() == 418);
  ++samples;
  assert(digit_partition_product_prefixes({5, 9, 1, 5}).back() == 17800);
  ++samples;
  assert(digit_partition_product_prefixes({9, 9, 8, 2, 4, 4, 3, 5, 3}).back() == 258280134);
  ++samples;
  assert(ordered_masked_digit_rows({"?0", "??", "05"}) == 4);
  ++samples;
  assert(ordered_masked_digit_rows({"0", "0"}) == 0);
  ++samples;
  assert(ordered_masked_digit_rows({"1?22??37?4", "1??8?0??49", "3?02??8044", "51?4?8?7??",
                                    "5?9?20???2", "68?7?6?800", "?3??2???23", "?442312158",
                                    "??2??921?8", "????5?96??"}) == 137811792);
  ++samples;
  assert(two_manhattan_budget_sequences({0}, {3}, 5, 5) == 8);
  ++samples;
  assert(two_manhattan_budget_sequences({2, 6, 5}, {2, 1, 2}, 10, 10) == 632);
  ++samples;
  assert(two_manhattan_budget_sequences({3, 1, 4, 1, 5, 9, 2, 6, 5, 3},
                                        {2, 7, 1, 8, 2, 8, 1, 8, 2, 8}, 100, 100) == 145428186);
  ++samples;
  assert(shared_tray_drain_refill_count({3, 1, 3}) % 998244353 == 7);
  ++samples;
  assert(shared_tray_drain_refill_count({0}) % 998244353 == 1);
  ++samples;
  assert(shared_tray_drain_refill_count({1, 3, 5, 7, 9}) % 998244353 == 36);
  ++samples;
  assert(shared_tray_drain_refill_count({766294629, 440423913, 59187619, 725560240, 585990756,
                                         965580535, 623321125, 550925213, 122410708, 549392044}) %
             998244353 ==
         666174028);
  ++samples;
  {
    auto ans = different_middle_sandwich_triples({1, 2, 1, 3, 2});
    assert(std::accumulate(ans.begin(), ans.end(), I(0)) == 3);
  }
  ++samples;
  {
    auto ans = different_middle_sandwich_triples({1, 2, 3, 4, 5, 6, 7});
    assert(std::accumulate(ans.begin(), ans.end(), I(0)) == 0);
  }
  ++samples;
  {
    auto ans = different_middle_sandwich_triples({9, 7, 11, 7, 3, 8, 1, 13, 11, 11, 11, 6, 13});
    assert(std::accumulate(ans.begin(), ans.end(), I(0)) == 20);
  }
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

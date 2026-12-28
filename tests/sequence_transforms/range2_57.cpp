#include "daily/algorithm/RangeProductResidueProfile.hpp"
#include "daily/algorithm/DisjointConstantWindowRepairs.hpp"
#include "daily/algorithm/GapRatioQuadruples.hpp"
#include "daily/algorithm/CappedSubsequenceExtremaTotals.hpp"
#include "daily/algorithm/PrefixComparableThreeSplits.hpp"
#include "daily/algorithm/ResidueLengthMaximumWindow.hpp"
#include "daily/algorithm/EscalatingPrefixPartition.hpp"
#include "daily/algorithm/MinimumLengthSegmentsMaxSum.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <random>
using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;
using V = std::vector<int>;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 g(572771);
  for (int it = 0; it < 550; ++it) {
    int n = 1 + g() % 9, m = 1 + g() % 7;
    V a(n), b(n);
    for (int &x : a) {
      x = int(g() % 12) - 5;
    }
    for (int &x : b) {
      x = g() % 7;
    }
    const V original = a;
    RangeProductResidueProfile idx(a, m);
    for (int turn = 0; turn < 12; ++turn) {
      int pos = g() % n;
      a[pos] = int(g() % 15) - 7;
      idx.set(pos, a[pos]);
      int l = g() % (n + 1), r = l + g() % (n - l + 1);
      auto z = idx.query(l, r);
      std::vector<U> win(m), pre(m), suf(m);
      for (int i = l; i < r; ++i) {
        int p = 1 % m;
        for (int j = i; j < r; ++j) {
          p = (p * (a[j] % m) + m * m) % m;
          ++win[p];
          if (i == l) {
            ++pre[p];
          }
          if (j + 1 == r) {
            ++suf[p];
          }
        }
      }
      assert(z.windows == win && z.prefix == pre && z.suffix == suf);
      ++checks;
    }
    a = original;
    int w = 1 + g() % n, k = g() % (1 + n / w);
    auto z = disjoint_constant_window_repairs(a, w, k);
    I lb = std::numeric_limits<I>::max();
    auto rec = [&](auto &&self, int at, int left, I score) -> void {
      if (!left) {
        lb = std::min(lb, score);
        return;
      }
      for (int i = at; i + w <= n; ++i) {
        int bcost = 1000;
        for (int t = i; t < i + w; ++t) {
          int cost = 0;
          for (int j = i; j < i + w; ++j) {
            cost += std::abs(a[j] - a[t]);
          }
          bcost = std::min(bcost, cost);
        }
        self(self, i + w, left - 1, score + bcost);
      }
    };
    rec(rec, 0, k, 0);
    assert(z && z->cost == lb && int(z->start_value.size()) == k);
    I replay = 0;
    int prev = 0;
    for (auto [s, x] : z->start_value) {
      assert(s >= prev && s + w <= n);
      for (int j = s; j < s + w; ++j) {
        replay += std::abs(a[j] - x);
      }
      prev = s + w;
    }
    assert(replay == lb);
    ++checks;
    int cap = g() % (n + 2);
    auto ext = capped_subsequence_extrema_totals(a, cap);
    I lo = 0, hi = 0;
    for (int mask = 1; mask < (1 << n); ++mask) {
      if (std::popcount(unsigned(mask)) <= cap) {
        V part;
        for (int j = 0; j < n; ++j) {
          if (mask >> j & 1) {
            part.push_back(a[j]);
          }
        }
        lo += *std::min_element(part.begin(), part.end());
        hi += *std::max_element(part.begin(), part.end());
      }
    }
    constexpr int p = 1000000007;
    assert(ext.minimum == (lo % p + p) % p && ext.maximum == (hi % p + p) % p);
    ++checks;
    U ways = 0;
    for (int i = 1; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        bool f = i <= j - i && std::equal(a.begin(), a.begin() + i, a.begin() + i);
        bool s = j - i <= n - j && std::equal(a.begin() + i, a.begin() + j, a.begin() + j);
        ways += (s || f);
      }
    }
    assert(prefix_comparable_three_splits(a) == ways);
    ++checks;
    int res = g() % m;
    std::optional<I> score;
    for (int i = 0; i < n; ++i) {
      I x = 0;
      for (int j = i; j < n; ++j) {
        x += a[j];
        if ((j - i + 1) % m == res && (!score || x > *score)) {
          score = x;
        }
      }
    }
    auto mx = residue_length_maximum_window(a, m, res);
    assert(bool(mx) == bool(score));
    if (mx) {
      I val = 0;
      for (int i = mx->l; i < mx->r; ++i) {
        val += a[i];
      }
      assert(mx->r > mx->l && (mx->r - mx->l) % m == res && val == *score && mx->sum == val);
    }
    ++checks;
    auto seg = minimum_length_segments_max_sum(a, k, w);
    I opt = std::numeric_limits<I>::min();
    auto rec2 = [&](auto &&self, int l, int rem, I sum) -> void {
      if (!rem) {
        opt = std::max(opt, sum);
        return;
      }
      for (int i = l; i < n; ++i) {
        I acc = 0;
        for (int j = i; j < n; ++j) {
          acc += a[j];
          if (j - i + 1 >= w) {
            self(self, j + 1, rem - 1, sum + acc);
          }
        }
      }
    };
    rec2(rec2, 0, k, 0);
    assert(seg && seg->sum == opt && int(seg->ranges.size()) == k);
    I re = 0;
    prev = 0;
    for (auto [l, r] : seg->ranges) {
      assert(prev <= l && l + w <= r && r <= n);
      for (int i = l; i < r; ++i) {
        re += a[i];
      }
      prev = r;
    }
    assert(re == opt);
    ++checks;
    for (int &v : a) {
      v = int(g() % 7);
    }
    int fee = g() % 9;
    auto ep = escalating_prefix_partition(a, b, fee);
    I shortest = std::numeric_limits<I>::max();
    auto price = [&](const V &ends) {
      I cost = 0, x = 0;
      int start = 0, phase = 0;
      for (int end : ends) {
        I y = 0;
        for (int i = start; i < end; ++i) {
          x += a[i];
          y += b[i];
        }
        cost += (x + fee * (++phase)) * y;
        start = end;
      }
      return cost;
    };
    for (int mask = 0; mask < 1 << (n - 1); ++mask) {
      V ends;
      for (int i = 0; i < n; ++i) {
        if (i == n - 1 || (mask >> i & 1)) {
          ends.push_back(i + 1);
        }
      }
      shortest = std::min(shortest, price(ends));
    }
    assert(ep.cost == shortest && price(ep.ends) == shortest && ep.ends.back() == n);
    ++checks;
    for (int &v : a) {
      v = 1 + g() % 6;
    }
    int gap = 1 + g() % 3;
    U count = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = i + gap; j < n; ++j) {
        for (int u = j + gap; u < n; ++u) {
          for (int v = u + gap; v < n; ++v) {
            count += a[i] * a[u] == a[j] * a[v];
          }
        }
      }
    }
    assert(gap_ratio_quadruples(a, gap) == count);
    ++checks;
  }
  assert(!minimum_length_segments_max_sum({1, 2}, 2, 2));
  assert(!disjoint_constant_window_repairs({1, 2}, 2, 2));
  assert(!residue_length_maximum_window({1}, 3));
  assert(escalating_prefix_partition({}, {}, 100).cost == 0);
  {
    RangeProductResidueProfile t({1, 2, 3, 4, 5}, 3);
    assert((t.query(0, 5).windows == std::vector<U>{9, 2, 4}));
    t.set(2, 2);
    assert(t.query(0, 5).prefix[2] == 2);
    t.set(3, 3);
    assert(t.query(3, 5).prefix[0] == 2);
    t.set(0, 1);
    assert(t.query(0, 5).prefix[1] == 2);
  }
  samples += 2;
  assert(disjoint_constant_window_repairs({5, -2, 1, 3, 7, 3, 6, 4, -1}, 3, 2)->cost == 8 &&
         disjoint_constant_window_repairs({9, -2, -2, -2, 1, 5}, 2, 2)->cost == 3);
  samples += 2;
  assert(gap_ratio_quadruples({1, 2, 3, 4, 3, 6, 1}) == 1 &&
         gap_ratio_quadruples({3, 4, 3, 4, 3, 4, 3, 4}) == 3);
  samples += 2;
  auto ex = [](V a, int k) {
    auto t = capped_subsequence_extrema_totals(a, k);
    return t.maximum + t.minimum;
  };
  assert(ex({1, 2, 3}, 2) == 24 && ex({5, 0, 6}, 1) == 22 && ex({1, 1, 1}, 2) == 12);
  samples += 3;
  assert(prefix_comparable_three_splits({1, 1, 2, 1}) == 2 &&
         prefix_comparable_three_splits({1, 2, 3, 4}) == 0);
  samples += 2;
  assert(residue_length_maximum_window({1, 2}, 1)->sum == 3 &&
         residue_length_maximum_window({-1, -2, -3, -4, -5}, 4)->sum == -10 &&
         residue_length_maximum_window({-5, 1, 2, -3, 4}, 2)->sum == 4);
  samples += 3;
  assert(escalating_prefix_partition({3, 1, 4}, {4, 6, 6}, 1).cost == 110 &&
         escalating_prefix_partition({4, 8, 5, 1, 14, 2, 2, 12, 1}, {7, 2, 8, 4, 2, 2, 1, 1, 2}, 7)
                 .cost == 985);
  samples += 2;
  assert(minimum_length_segments_max_sum({1, 2, -1, 3, 3, 4}, 2, 2)->sum == 13 &&
         minimum_length_segments_max_sum({-10, 3, -1, -2}, 4, 1)->sum == -10);
  samples += 2;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

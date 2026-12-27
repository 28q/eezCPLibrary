#include "daily/algorithm/RequiredInsertVariation.hpp"
#include "daily/algorithm/QuotientGrowthTargetPrizes.hpp"
#include "daily/algorithm/DecreasingLengthRisingSumChain.hpp"
#include "daily/algorithm/SignedStepMinimumSpan.hpp"
#include "daily/algorithm/DisjointNonnegativeRetention.hpp"
#include "daily/algorithm/TwoSidedLengthBlockDecode.hpp"
#include "daily/algorithm/HeapNeighborSequenceFill.hpp"
#include "daily/algorithm/RankedRunPaintScores.hpp"
#include "daily/algorithm/RangeMinCollapseOutcomes.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using P = std::pair<int, int>;
static L insert_cost(V a, V b) {
  std::sort(b.begin(), b.end());
  L best = std::numeric_limits<L>::max();
  do {
    auto f = [&](auto &&self, int i, int j, int last, bool started, L cost) -> void {
      if (i == (int)a.size() && j == (int)b.size()) {
        best = std::min(best, cost);
        return;
      }
      if (i < (int)a.size()) {
        self(self, i + 1, j, a[i], true, cost + (started ? std::abs(last - a[i]) : 0));
      }
      if (j < (int)b.size()) {
        self(self, i, j + 1, b[j], true, cost + (started ? std::abs(last - b[j]) : 0));
      }
    };
    f(f, 0, 0, 0, false, 0);
  } while (std::next_permutation(b.begin(), b.end()));
  return best;
}
static int growth(const V &a, const V &p, int k) {
  std::set<V> states{V(a.size(), 1)};
  for (int turn = 0; turn < k; ++turn) {
    auto next = states;
    for (auto s : states) {
      for (int i = 0; i < (int)a.size(); ++i) {
        for (int x = 1; x <= s[i]; ++x) {
          if (s[i] + s[i] / x <= a[i]) {
            auto u = s;
            u[i] += u[i] / x;
            next.insert(u);
          }
        }
      }
    }
    states.swap(next);
  }
  int best = 0;
  for (auto v : states) {
    int t = 0;
    for (int i = 0; i < (int)a.size(); ++i) {
      if (v[i] == a[i]) {
        t += p[i];
      }
    }
    best = std::max(best, t);
  }
  return best;
}
static bool chain(const V &a, int i, int len, L left) {
  if (!len) {
    return true;
  }
  for (int j = i; j + len <= (int)a.size(); ++j) {
    L s = std::accumulate(a.begin() + j, a.begin() + j + len, L(0));
    if (left < s && chain(a, j + len, len - 1, s)) {
      return true;
    }
  }
  return false;
}
static int packed(const V &a, int i) {
  if (i == (int)a.size()) {
    return 0;
  }
  int result = packed(a, i + 1), sum = 0;
  for (int j = i; j < (int)a.size(); ++j) {
    sum += a[j];
    if (sum >= 0) {
      result = std::max(result, j + 1 - i + packed(a, j + 1));
    }
  }
  return result;
}
static bool dec(const V &a, int i) {
  if (i == (int)a.size()) {
    return true;
  }
  for (int r = i + 2; r <= (int)a.size(); ++r) {
    if ((a[i] == r - i - 1 || a[r - 1] == r - i - 1) && dec(a, r)) {
      return true;
    }
  }
  return false;
}
static bool heap_fill(const V &a, int cap, int i, int prev) {
  if (i == (int)a.size()) {
    return true;
  }
  for (int x = 1; x <= cap; ++x) {
    if ((!a[i] || x == a[i]) && (!i || x / 2 == prev || prev / 2 == x) &&
        heap_fill(a, cap, i + 1, x)) {
      return true;
    }
  }
  return false;
}
static std::set<V> collapse(const V &a) {
  std::queue<V> q;
  q.push(a);
  std::set<V> seen{a};
  while (!q.empty()) {
    auto s = q.front();
    q.pop();
    for (int l = 0; l < (int)s.size(); ++l) {
      for (int r = l + 2; r <= (int)s.size(); ++r) {
        V v(s.begin(), s.begin() + l);
        v.push_back(*std::min_element(s.begin() + l, s.begin() + r));
        v.insert(v.end(), s.begin() + r, s.end());
        if (seen.insert(v).second) {
          q.push(v);
        }
      }
    }
  }
  return seen;
}
int main() {
  std::mt19937 rng(60503);
  int checks = 0;
  for (int t = 0; t < 800; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 11) - 5;
    }
    if (n <= 5) {
      V b(rng() % 4);
      for (auto &x : b) {
        x = (int)(rng() % 13) - 6;
      }
      assert(required_insert_variation(a, b) == insert_cost(a, b));
      ++checks;
    }
    int best = 0;
    for (int k = 1; k * (k + 1) / 2 <= n; ++k) {
      if (chain(a, 0, k, std::numeric_limits<L>::min())) {
        best = k;
      }
    }
    assert(decreasing_length_rising_sum_chain(a) == best);
    ++checks;
    auto keep = disjoint_nonnegative_retention(a);
    assert(keep.kept == packed(a, 0));
    int pos = 0, sum = 0;
    for (auto [l, r] : keep.blocks) {
      assert(pos <= l && l < r && r <= n && std::accumulate(a.begin() + l, a.begin() + r, 0) >= 0);
      pos = r;
      sum += r - l;
    }
    assert(sum == keep.kept);
    ++checks;
    for (int &x : a) {
      x = (int)(rng() % 6) - 1;
    }
    auto dd = two_sided_length_block_decode(a);
    assert(dd.has_value() == dec(a, 0));
    if (dd) {
      pos = 0;
      for (auto block : *dd) {
        auto [l, r, f] = block;
        assert(l == pos && r > l + 1 && r <= n && (f == l || f == r - 1) && a[f] == r - l - 1);
        pos = r;
      }
      assert(pos == n);
    }
    ++checks;
    int cap = 1 + rng() % 10;
    for (int &x : a) {
      x = rng() % 2 ? 0 : rng() % (cap + 1);
    }
    auto fill = heap_neighbor_sequence_fill(a, cap);
    assert(fill.has_value() == heap_fill(a, cap, 0, 0));
    if (fill) {
      for (int i = 0; i < n; ++i) {
        int z = (*fill)[i];
        assert(1 <= z && z <= cap && (!a[i] || a[i] == z));
        if (i) {
          assert(z / 2 == (*fill)[i - 1] || (*fill)[i - 1] / 2 == z);
        }
      }
    }
    ++checks;
    for (int &x : a) {
      x = rng() % 8;
    }
    best = 999;
    for (int mask = 0; mask < (1 << n); ++mask) {
      int x = 0, lo = 0, hi = 0;
      for (int i = 0; i < n; ++i) {
        x += (mask >> i & 1) ? a[i] : -a[i];
        lo = std::min(lo, x);
        hi = std::max(hi, x);
      }
      best = std::min(best, hi - lo);
    }
    assert(signed_step_minimum_span(a) == best);
    ++checks;
    if (n <= 4) {
      V p(n);
      for (int &x : a) {
        x = 1 + rng() % 8;
      }
      for (int &x : p) {
        x = rng() % 12;
      }
      int k = rng() % 6;
      assert(quotient_growth_target_prizes(a, p, k).reward == growth(a, p, k));
      ++checks;
    }
    std::vector<V> mat(n);
    for (int i = 0; i < n; ++i) {
      mat[i].resize(n - i);
      for (int &x : mat[i]) {
        x = (int)(rng() % 21) - 10;
      }
    }
    std::vector<L> scores;
    for (int mask = 0; mask < (1 << n); ++mask) {
      L sc = 0;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          int j = i;
          while (j + 1 < n && (mask >> (j + 1) & 1)) {
            ++j;
          }
          sc += mat[i][j - i];
          i = j;
        }
      }
      scores.push_back(sc);
    }
    std::sort(scores.rbegin(), scores.rend());
    int k = rng() % (2 + (1 << n));
    scores.resize(std::min<std::size_t>(scores.size(), k));
    assert(ranked_run_paint_scores(mat, k) == scores);
    ++checks;
    if (n <= 7) {
      std::iota(a.begin(), a.end(), -3);
      std::shuffle(a.begin(), a.end(), rng);
      auto states = collapse(a);
      for (int m : {1, 2, 17, 998244353}) {
        assert(range_min_collapse_outcomes(a, m) == (int)(states.size() % m));
        ++checks;
      }
    }
  }
  for (auto [a, k] : std::vector<std::pair<V, int>>{{{1}, 1},
                                                    {{1, 2, 3}, 1},
                                                    {{1, 1, 2, 2, 3}, 2},
                                                    {{1, 2, 1, 1, 3, 2, 6}, 3},
                                                    {{9, 6, 7, 9, 7}, 1}}) {
    assert(decreasing_length_rising_sum_chain(a) == k);
    ++checks;
  }
  std::cout << checks << " independent checks passed\n";
}

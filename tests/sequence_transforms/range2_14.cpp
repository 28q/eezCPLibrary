#include "daily/algorithm/AbsoluteFoldZeroPlan.hpp"
#include "daily/algorithm/RankedBlockSumCuts.hpp"
#include "daily/algorithm/GoodSubarrayOverrideIndex.hpp"
#include "daily/algorithm/MonochromeSubsequenceBlockCount.hpp"
#include "daily/algorithm/ParityFairIntervalErasure.hpp"
#include "daily/algorithm/PuncturedMaximumSubarray.hpp"
#include "daily/algorithm/OrderedJobPeakPartition.hpp"
#include "daily/algorithm/DuplicatePenaltyPartition.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static bool fold(V s) {
  std::queue<V> q;
  std::set<V> known;
  std::sort(s.begin(), s.end());
  q.push(s);
  known.insert(s);
  while (!q.empty()) {
    auto v = q.front();
    q.pop();
    if (v.empty() || !v.back()) {
      return true;
    }
    for (int i = 0; i <= v.back(); ++i) {
      auto a = v;
      for (int &x : a) {
        x = std::abs(x - i);
      }
      std::sort(a.begin(), a.end());
      if (known.insert(a).second) {
        q.push(a);
      }
    }
  }
  return false;
}
static L good(const V &a) {
  L s = 0;
  for (int l = 0; l < (int)a.size(); ++l) {
    bool ok = true;
    for (int r = l; r < (int)a.size(); ++r) {
      ok &= a[r] >= r - l + 1;
      s += ok;
    }
  }
  return s;
}
static L duplicate(const V &a, int l, int r, int price) {
  std::map<int, int> ct;
  for (int i = l; i < r; ++i) {
    ++ct[a[i]];
  }
  L s = price;
  for (auto [x, n] : ct) {
    (void)x;
    if (n >= 2) {
      s += n;
    }
  }
  return s;
}
int main() {
  std::mt19937 g(1405921);
  int cnt = 0;
  for (int i = 0; i < 7; ++i) {
    for (int j = 0; j < 7; ++j) {
      for (int k = 0; k < 7; ++k) {
        V a{i, j, k};
        auto p = absolute_fold_zero_plan(a);
        assert(bool(p) == fold(a));
        if (p) {
          for (int x : *p) {
            for (int &y : a) {
              y = std::abs(y - x);
            }
          }
          assert((a == V(3, 0)) && p->size() <= 32);
        }
        ++cnt;
      }
    }
  }
  for (int rep = 0; rep < 480; ++rep) {
    int n = g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 9) - 4;
    }
    int fee = g() % 6;
    L ranked = n ? LLONG_MIN : 0, policy = n ? LLONG_MAX : 0;
    std::vector<L> byday(n + 1, LLONG_MAX);
    if (!n) {
      byday[0] = 0;
    }
    if (n) {
      for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
        int j = 0, days = 0;
        L rs = 0, jobs = 0, ds = 0;
        for (int i = 0; i < n; ++i) {
          if (i + 1 == n || (mask >> i & 1)) {
            ++days;
            rs += days * std::accumulate(a.begin() + j, a.begin() + i + 1, L(0));
            jobs += *std::max_element(a.begin() + j, a.begin() + i + 1);
            ds += duplicate(a, j, i + 1, fee);
            j = i + 1;
          }
        }
        ranked = std::max(ranked, rs);
        byday[days] = std::min(byday[days], jobs);
        policy = std::min(policy, ds);
      }
    }
    auto rc = ranked_block_sum_cuts(a);
    assert(rc.value == ranked);
    if (n) {
      assert(!rc.starts.empty() && rc.starts[0] == 0);
      L replay = 0;
      auto ss = rc.starts;
      ss.push_back(n);
      for (int j = 1; j < (int)ss.size(); ++j) {
        assert(ss[j - 1] < ss[j]);
        replay += j * std::accumulate(a.begin() + ss[j - 1], a.begin() + ss[j], L(0));
      }
      assert(replay == ranked);
    }
    ++cnt;
    auto dup = duplicate_penalty_partition(a, fee);
    assert(dup.cost == policy);
    int l = 0;
    L c = 0;
    for (int r : dup.ends) {
      assert(l < r && r <= n);
      c += duplicate(a, l, r, fee);
      l = r;
    }
    assert(l == n && c == policy);
    ++cnt;
    for (int d = 0; d <= n + 1; ++d) {
      auto p = ordered_job_peak_partition(a, d), q = ordered_job_peak_partition(a, d, false);
      bool ok = d <= n && byday[d] != LLONG_MAX;
      assert(bool(p) == ok && bool(q) == ok);
      if (p) {
        assert(p->cost == byday[d] && q->cost == p->cost && q->ends.empty() &&
               (int)p->ends.size() == d);
        int l2 = 0;
        L s = 0;
        for (int end : p->ends) {
          assert(l2 < end && end <= n);
          s += *std::max_element(a.begin() + l2, a.begin() + end);
          l2 = end;
        }
        assert(l2 == n && s == p->cost);
      }
      ++cnt;
    }
    V positive(n);
    for (int &x : positive) {
      x = 1 + g() % std::max(1, n + 1);
    }
    GoodSubarrayOverrideIndex ix(positive);
    assert(ix.original() == good(positive));
    ++cnt;
    for (int i = 0; i < n; ++i) {
      int old = positive[i];
      for (int v = 1; v <= n + 1; ++v) {
        positive[i] = v;
        assert(ix.with_point(i, v) == good(positive));
        ++cnt;
      }
      positive[i] = old;
    }
    for (int width = 1; width <= n + 1; ++width) {
      int len = 0, count = 0, mod = 1 + g() % 10;
      for (int mask = 0; mask < (1 << n); ++mask) {
        V w;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            w.push_back(a[i]);
          }
        }
        if ((int)w.size() % width) {
          continue;
        }
        bool ok = true;
        for (int i = 0; i < (int)w.size(); ++i) {
          ok &= w[i] == w[i - i % width];
        }
        if (ok && ((int)w.size() >= len)) {
          if ((int)w.size() > len) {
            len = (int)w.size();
            count = 0;
          }
          ++count;
        }
      }
      auto p = monochrome_subsequence_blocks(a, width, mod);
      assert(p.length == len && p.ways == count % mod);
      ++cnt;
    }
    auto f = parity_fair_interval_erasure(a);
    L ways = 0;
    int one = 0, shortest = INT_MAX;
    for (int lo = 0; lo < n; ++lo) {
      for (int r = lo + 1; r <= n; ++r) {
        V b;
        for (int j = 0; j < n; ++j) {
          if (j < lo || j >= r) {
            b.push_back(a[j]);
          }
        }
        L delta = 0;
        for (int j = 0; j < (int)b.size(); ++j) {
          delta += j % 2 ? -L(b[j]) : L(b[j]);
        }
        if (!delta) {
          ++ways;
          one += lo + 1 == r;
          shortest = std::min(shortest, r - lo);
        }
        if (f.shortest == std::make_optional(std::pair(lo, r))) {
          assert(!delta);
        }
      }
    }
    assert(f.count == ways && f.single_count == one && bool(f.shortest) == (ways > 0));
    if (f.shortest) {
      assert(f.shortest->second - f.shortest->first == shortest);
    }
    ++cnt;
    for (int budget = 0; budget <= std::min(4, n); ++budget) {
      auto p = punctured_maximum_subarray(a, budget);
      if (!n) {
        assert(!p);
        ++cnt;
        continue;
      }
      L best = LLONG_MIN;
      int holes = INT_MAX;
      for (int lo = 0; lo < n; ++lo) {
        for (int r = lo + 1; r <= n; ++r) {
          int w = r - lo;
          for (unsigned mask = 1; mask < (1u << w); ++mask) {
            int d = w - std::popcount(mask);
            if (d > budget) {
              continue;
            }
            L value = 0;
            for (int j = 0; j < w; ++j) {
              if (mask >> j & 1) {
                value += a[lo + j];
              }
            }
            if (value > best) {
              best = value;
              holes = d;
            } else if (value == best) {
              holes = std::min(holes, d);
            }
          }
        }
      }
      assert(p && p->sum == best && (int)p->erased.size() == holes);
      auto check = std::accumulate(a.begin() + p->left, a.begin() + p->right, L(0));
      assert(std::is_sorted(p->erased.begin(), p->erased.end()));
      for (int j : p->erased) {
        assert(j >= p->left && j < p->right);
        check -= a[j];
      }
      assert(check == best);
      ++cnt;
    }
  }
  assert(absolute_fold_zero_plan({INT_MAX, 1}).value().size() <= 32);
  bool overflow = false;
  try {
    ranked_block_sum_cuts(V(100000, INT_MAX));
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  assert(ordered_job_peak_partition({INT_MIN, INT_MAX}, 2)->cost == -1);
  assert((duplicate_penalty_partition({7, 7, 7, 7}, INT_MAX).cost == L(INT_MAX) + 4));
  cnt += 4;
  std::cout << cnt << " range edit 14 oracle comparisons passed\n";
}

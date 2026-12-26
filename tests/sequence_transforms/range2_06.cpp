#include "daily/algorithm/StrictShelfHarvest.hpp"
#include "daily/algorithm/GreaterCountStreamSplit.hpp"
#include "daily/algorithm/SameParityClassRepairs.hpp"
#include "daily/algorithm/CircularTripleSliceDraft.hpp"
#include "daily/algorithm/TimedMultipliersEndPicks.hpp"
#include "daily/algorithm/IncreasingSubrangeEditIndex.hpp"
#include "daily/algorithm/AlternatingOrXorLeaves.hpp"
#include "daily/algorithm/OrderedPilePrefixAllocation.hpp"
#include "daily/algorithm/ExactStackTopChanges.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static std::vector<V> words(int n, int base) {
  std::vector<V> w(1);
  while (n--) {
    std::vector<V> t;
    for (auto a : w) {
      a.push_back(0);
      for (int i = 0; i < base; ++i) {
        a.back() = i;
        t.push_back(a);
      }
    }
    w.swap(t);
  }
  return w;
}
static int shelf(const V &a, int p, int need) {
  if (p == (int)a.size()) {
    return 0;
  }
  int best = 0;
  for (int x = need; x <= a[p]; ++x) {
    best = std::max(best, x + shelf(a, p + 1, x + 1));
  }
  return best;
}
static int draft(const V &a) {
  if (a.empty()) {
    return 0;
  }
  int best = INT_MIN;
  for (int j = 0; j < (int)a.size(); ++j) {
    V b;
    for (int i = 0; i < (int)a.size(); ++i) {
      if (i != j && i != (j + 1) % (int)a.size() && i != (j + (int)a.size() - 1) % (int)a.size()) {
        b.push_back(a[i]);
      }
    }
    best = std::max(best, a[j] + draft(b));
  }
  return best;
}
static int mult(const V &a, const V &w, int i, int l, int r) {
  return i == (int)w.size() ? 0
                            : std::max(w[i] * a[l] + mult(a, w, i + 1, l + 1, r),
                                       w[i] * a[r - 1] + mult(a, w, i + 1, l, r - 1));
}
static int quota(const std::vector<V> &piles, int rem, int j) {
  if (j == (int)piles.size()) {
    return rem == 0 ? 0 : INT_MIN / 4;
  }
  int v = INT_MIN / 4, sum = 0;
  for (int c = 0; c <= std::min(rem, (int)piles[j].size()); ++c) {
    v = std::max(v, sum + quota(piles, rem - c, j + 1));
    if (c < (int)piles[j].size()) {
      sum += piles[j][c];
    }
  }
  return v;
}
static std::optional<int> top(const V &a, int k) {
  using S = std::pair<V, V>;
  std::set<S> w{{a, {}}};
  for (int j = 0; j < k; ++j) {
    std::set<S> nxt;
    for (auto [stack, bag] : w) {
      if (!stack.empty()) {
        auto p = stack, q = bag;
        q.push_back(p[0]);
        std::sort(q.begin(), q.end());
        p.erase(p.begin());
        nxt.emplace(p, q);
      }
      for (int i = 0; i < (int)bag.size(); ++i) {
        auto p = stack, q = bag;
        p.insert(p.begin(), q[i]);
        q.erase(q.begin() + i);
        nxt.emplace(p, q);
      }
    }
    w.swap(nxt);
  }
  std::optional<int> best;
  for (auto &[p, q] : w) {
    if (!p.empty() && (!best || *best < p[0])) {
      best = p[0];
    }
  }
  return best;
}
int main() {
  int tests = 0;
  std::mt19937 rng(270006);
  for (int n = 1; n <= 6; ++n) {
    for (auto a : words(n, 3)) {
      auto s = strict_shelf_harvest(a);
      int best = 0;
      for (int l = 0; l < n; ++l) {
        best = std::max(best, shelf(a, l, 1));
      }
      assert(s.total == best);
      int sum = 0, last = 0;
      for (int i = 0; i < (int)s.taken.size(); ++i) {
        assert(last < s.taken[i] && s.taken[i] <= a[s.first + i]);
        last = s.taken[i];
        sum += last;
      }
      assert(sum == best);
      ++tests;
      auto split = greater_count_stream_split(a);
      std::array<V, 2> p;
      for (int i = 0; i < n; ++i) {
        V counts(2);
        for (int j = 0; j < 2; ++j) {
          for (int x : p[j]) {
            counts[j] += a[x] > a[i];
          }
        }
        int dest = i < 2 ? i
                         : (counts[0] > counts[1]        ? 0
                            : counts[0] < counts[1]      ? 1
                            : p[0].size() <= p[1].size() ? 0
                                                         : 1);
        p[dest].push_back(i);
      }
      assert(split == p);
      ++tests;
      auto plan = same_parity_class_repairs(a);
      best = n + 1;
      for (int x = 0; x < 5; ++x) {
        for (int y = 0; y < 5; ++y) {
          if (x != y) {
            int q = 0;
            for (int i = 0; i < n; ++i) {
              q += a[i] != (i % 2 ? y : x);
            }
            best = std::min(best, q);
          }
        }
      }
      int mism = 0;
      for (int i = 0; i < n; ++i) {
        mism += a[i] != (i % 2 ? plan.odd : plan.even);
      }
      assert(plan.even != plan.odd && plan.changes == mism && best == mism);
      ++tests;
      for (int &x : a) {
        --x;
      }
      if (n % 3 == 0) {
        assert(circular_triple_slice_draft(a) == draft(a));
        ++tests;
      }
      IncreasingSubrangeEditIndex index(a);
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          int sum = 0, mx = INT_MIN;
          for (int i = l; i < r; ++i) {
            mx = std::max(mx, a[i]);
            sum += mx - a[i];
          }
          assert(index.cost(l, r) == sum);
          ++tests;
        }
      }
      if (n <= 4) {
        for (int k = 0; k <= 7; ++k) {
          assert(exact_stack_top_changes(a, k) == top(a, k));
          ++tests;
        }
      }
      for (int q = 0; q < 5; ++q) {
        int m = rng() % (n + 1);
        V w(m);
        for (int &x : w) {
          x = (int)(rng() % 9) - 4;
        }
        assert(timed_multipliers_end_picks(a, w) == mult(a, w, 0, 0, n));
        ++tests;
      }
    }
  }
  for (int lvl = 0; lvl <= 5; ++lvl) {
    int n = 1 << lvl;
    std::vector<std::uint32_t> a(n);
    for (auto &x : a) {
      x = rng();
    }
    AlternatingOrXorLeaves seg(a);
    for (int q = 0; q < 80; ++q) {
      int pos = rng() % n;
      auto x = rng();
      a[pos] = x;
      auto v = seg.assign(pos, x);
      auto t = a;
      bool odd = true;
      while (t.size() > 1) {
        std::vector<std::uint32_t> b;
        for (std::size_t i = 0; i < t.size(); i += 2) {
          b.push_back(odd ? (t[i] | t[i + 1]) : (t[i] ^ t[i + 1]));
        }
        t.swap(b);
        odd = !odd;
      }
      assert(v == t[0] && seg.value() == v);
      ++tests;
    }
  }
  for (int q = 0; q < 2500; ++q) {
    int n = rng() % 6;
    std::vector<V> p(n);
    int total = 0;
    for (auto &row : p) {
      row.resize(rng() % 4);
      total += (int)row.size();
      for (auto &x : row) {
        x = (int)(rng() % 13) - 6;
      }
    }
    int k = rng() % (total + 3);
    auto s = ordered_pile_prefix_allocation(p, k);
    assert(bool(s) == (k <= total));
    if (s) {
      assert(*s == quota(p, k, 0));
    }
    ++tests;
  }
  assert(!exact_stack_top_changes({}, 0) && !exact_stack_top_changes({10}, UINT64_MAX));
  assert(exact_stack_top_changes({-1, -2}, UINT64_MAX) == -1);
  bool threw = false;
  try {
    (void)timed_multipliers_end_picks(V(3, INT_MIN), V(3, INT_MIN));
  } catch (const std::overflow_error &) {
    threw = true;
  }
  assert(threw);
  IncreasingSubrangeEditIndex bounds({INT_MAX, INT_MIN});
  assert(bounds.cost(0, 2) == 4294967295LL);
  assert(strict_shelf_harvest({INT_MAX, INT_MAX}).total == 2LL * INT_MAX - 1);
  std::cout << tests << " range edit 06 oracle comparisons passed\n";
}

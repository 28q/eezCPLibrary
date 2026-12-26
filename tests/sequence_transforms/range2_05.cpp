#include "daily/algorithm/BlockMaximumBroadcast.hpp"
#include "daily/algorithm/AdjacentSumPalindromeMerges.hpp"
#include "daily/algorithm/ZeroAndSegmentPacking.hpp"
#include "daily/algorithm/SameCostEndPairRemoval.hpp"
#include "daily/algorithm/MaximumStrictMountainRetention.hpp"
#include "daily/algorithm/CoupledSuffixDialAlignment.hpp"
#include "daily/algorithm/FixedWidthStampWordCount.hpp"
#include "daily/algorithm/OrderedBrushGapIndex.hpp"
#include "daily/algorithm/AdjacentPairDecrementEquality.hpp"
#include "daily/algorithm/ThreeModeSwitchBudget.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static std::vector<V> words(int n, int b) {
  std::vector<V> w(1);
  while (n--) {
    std::vector<V> t;
    for (auto x : w) {
      x.push_back(0);
      for (int j = 0; j < b; ++j) {
        x.back() = j;
        t.push_back(x);
      }
    }
    w.swap(t);
  }
  return w;
}
static V ends(int n, int mask) {
  V r;
  for (int i = 1; i <= n; ++i) {
    if (i == n || (mask >> (i - 1) & 1)) {
      r.push_back(i);
    }
  }
  return r;
}
static int broadcast(const V &a, const V &e, int k) {
  int l = 0, total = 0;
  for (int r : e) {
    if (r - l > k) {
      return INT_MIN;
    }
    total += *std::max_element(a.begin() + l, a.begin() + r) * (r - l);
    l = r;
  }
  assert(l == (int)a.size());
  return total;
}
static bool pal(const V &a, const V &e) {
  V sums;
  int l = 0;
  for (int r : e) {
    sums.push_back(std::accumulate(a.begin() + l, a.begin() + r, 0));
    l = r;
  }
  return std::equal(sums.begin(), sums.end(), sums.rbegin());
}
static unsigned andcost(const V &a, const V &e) {
  unsigned s = 0;
  int l = 0;
  for (int r : e) {
    unsigned g = ~0u;
    while (l < r) {
      g &= a[l++];
    }
    s += g;
  }
  return s;
}
static int popends(V a, std::optional<int> score = {}) {
  if (a.size() < 2) {
    return 0;
  }
  int best = 0;
  for (auto p : {std::pair(0, 1), std::pair(0, (int)a.size() - 1),
                 std::pair((int)a.size() - 2, (int)a.size() - 1)}) {
    auto [i, j] = p;
    int v = a[i] + a[j];
    if (!score || v == *score) {
      V b = a;
      b.erase(b.begin() + j);
      b.erase(b.begin() + i);
      best = std::max(best, 1 + popends(b, v));
    }
  }
  return best;
}
static bool mountain(const V &a) {
  int n = (int)a.size(), i = 0;
  while (i + 1 < n && a[i] < a[i + 1]) {
    ++i;
  }
  if (i < 1 || i + 1 >= n) {
    return false;
  }
  while (i + 1 < n && a[i] > a[i + 1]) {
    ++i;
  }
  return i == n - 1;
}
static int hunger(const V &src) {
  std::set<V> seen{src};
  std::vector<V> layer{src};
  for (int depth = 0; !layer.empty(); ++depth) {
    std::vector<V> next;
    for (auto a : layer) {
      if (std::all_of(a.begin(), a.end(), [&](int x) { return x == a[0]; })) {
        return depth;
      }
      for (int i = 1; i < (int)a.size(); ++i) {
        if (a[i] && a[i - 1]) {
          auto b = a;
          --b[i];
          --b[i - 1];
          if (seen.insert(b).second) {
            next.push_back(b);
          }
        }
      }
    }
    layer.swap(next);
  }
  return -1;
}
static int stamp(int n, int b, int k) {
  const V blank(n, -1);
  std::set<V> seen{blank};
  std::vector<V> work{blank};
  int full = 0;
  while (!work.empty()) {
    V a = work.back();
    work.pop_back();
    full += std::find(a.begin(), a.end(), -1) == a.end();
    for (int l = 0; l + k <= n; ++l) {
      for (int v = 0; v < b; ++v) {
        V t = a;
        std::fill(t.begin() + l, t.begin() + l + k, v);
        if (seen.insert(t).second) {
          work.push_back(t);
        }
      }
    }
  }
  return full;
}
static std::map<V, int> brushes(int n) {
  const V blank(n, -1);
  std::map<V, int> d{{blank, 0}};
  std::queue<V> q;
  q.push(blank);
  while (!q.empty()) {
    V a = q.front();
    q.pop();
    for (int l = 0; l < n; ++l) {
      for (int c = 0; c < 3; ++c) {
        auto b = a;
        for (int r = l; r < n && a[r] <= c; ++r) {
          b[r] = c;
          if (d.emplace(b, d[a] + 1).second) {
            q.push(b);
          }
        }
      }
    }
  }
  return d;
}
static std::map<V, int> dials(int n) {
  V zero(n);
  std::map<V, int> d{{zero, 0}};
  std::queue<V> q;
  q.push(zero);
  while (!q.empty()) {
    V a = q.front();
    q.pop();
    for (int i = 0; i < n; ++i) {
      V b = a;
      for (int j = i; j < n; ++j) {
        b[j] = (b[j] + 1) % 10;
      }
      if (d.emplace(b, d[a] + 1).second) {
        q.push(b);
      }
      b = a;
      b[i] = (b[i] + 9) % 10;
      if (d.emplace(b, d[a] + 1).second) {
        q.push(b);
      }
    }
  }
  return d;
}
int main() {
  int tests = 0;
  std::mt19937 gen(270005);
  for (int n = 1; n <= 6; ++n) {
    auto w = words(n, 3);
    auto colors = brushes(n);
    for (auto a : w) {
      int np = INT_MAX;
      unsigned andbest = UINT_MAX;
      int groups = 0;
      V h = a;
      for (int &x : h) {
        ++x;
      }
      auto op = adjacent_sum_palindrome_merges(h);
      auto zp = zero_and_segment_packing(std::vector<std::uint32_t>(a.begin(), a.end()));
      for (int m = 0; m < 1 << (n - 1); ++m) {
        auto e = ends(n, m);
        if (pal(h, e)) {
          np = std::min(np, n - (int)e.size());
        }
        auto score = andcost(a, e);
        if (score < andbest) {
          andbest = score;
          groups = 0;
        }
        if (score == andbest) {
          groups = std::max(groups, (int)e.size());
        }
      }
      assert(op.merges == np && pal(h, op.ends) && np == n - (int)op.ends.size());
      ++tests;
      assert(zp.minimum == andbest && andcost(a, zp.ends) == andbest &&
             (int)zp.ends.size() == groups);
      ++tests;
      assert(same_cost_end_pair_removal(a) == popends(a));
      ++tests;
      int best = 0;
      for (int m = 0; m < 1 << n; ++m) {
        V v;
        for (int i = 0; i < n; ++i) {
          if (m >> i & 1) {
            v.push_back(a[i]);
          }
        }
        if (mountain(v)) {
          best = std::max(best, (int)v.size());
        }
      }
      auto mt = maximum_strict_mountain_retention(a);
      assert(bool(mt) == (best != 0));
      if (mt) {
        V vals;
        int prev = -1;
        for (int i : *mt) {
          assert(i > prev && i < n);
          prev = i;
          vals.push_back(a[i]);
        }
        assert(mountain(vals) && (int)mt->size() == best);
      }
      ++tests;
      auto hp = adjacent_pair_decrement_equality(a);
      int minops = hunger(a);
      assert(bool(hp) == (minops != -1));
      if (hp) {
        assert(hp->steps == minops);
        V b = a;
        for (int i = 0; i < n - 1; ++i) {
          assert(hp->edges[i] >= 0);
          b[i] -= hp->edges[i];
          b[i + 1] -= hp->edges[i];
        }
        assert(hp->level >= 0 &&
               std::all_of(b.begin(), b.end(), [&](int x) { return x == hp->level; }));
      }
      ++tests;
      OrderedBrushGapIndex gap(a);
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          V target = a;
          std::fill(target.begin() + l, target.begin() + r, -1);
          assert(gap.strokes(l, r) == colors.at(target));
          ++tests;
        }
      }
      for (int &x : a) {
        --x;
      }
      for (int k = 1; k <= n; ++k) {
        auto bp = block_maximum_broadcast(a, k);
        int brute = INT_MIN;
        for (int m = 0; m < 1 << (n - 1); ++m) {
          brute = std::max(brute, broadcast(a, ends(n, m), k));
        }
        assert(bp.sum == brute && broadcast(a, bp.ends, k) == brute);
        ++tests;
      }
    }
    for (int b = 0; b <= 3; ++b) {
      for (int k = 1; k <= n + 1; ++k) {
        int count = stamp(n, b, k);
        for (int mod : {1, 9, 1000000007}) {
          assert(fixed_width_stamp_word_count(n, b, k, mod) == count % mod);
          ++tests;
        }
      }
    }
    for (int rep = 0; rep < 90; ++rep) {
      std::vector<std::array<int, 3>> a(n);
      for (auto &row : a) {
        for (auto &x : row) {
          x = (int)(gen() % 13) - 6;
        }
      }
      int k = gen() % (n + 2), best = INT_MIN;
      for (auto &mode : w) {
        int sum = 0, changes = 0;
        for (int i = 0; i < n; ++i) {
          sum += a[i][mode[i]];
          changes += (i && mode[i] != mode[i - 1]);
        }
        if (changes <= k) {
          best = std::max(sum, best);
        }
      }
      assert(three_mode_switch_budget(a, k) == best);
      ++tests;
    }
  }
  for (int n = 0; n <= 3; ++n) {
    auto d = dials(n);
    for (auto [delta, best] : d) {
      V a(n), t(n);
      for (int i = 0; i < n; ++i) {
        a[i] = gen() % 10;
        t[i] = (a[i] + delta[i]) % 10;
      }
      auto plan = coupled_suffix_dial_alignment(a, t);
      assert(plan.cost == best);
      L c = 0;
      for (int i = 0; i < n; ++i) {
        int q = plan.turns[i];
        c += std::abs(q);
        for (int j = i; j < (q >= 0 ? n : i + 1); ++j) {
          a[j] = (a[j] + q + 10) % 10;
        }
      }
      assert(a == t && c == best);
      ++tests;
    }
  }
  assert(fixed_width_stamp_word_count(0, 0, 2, 7) == 1 && same_cost_end_pair_removal({}) == 0);
  assert(coupled_suffix_dial_alignment({3, 2, 6}, {4, 4, 6}).cost == 4);
  assert(adjacent_pair_decrement_equality({8, 10, 5})->steps == 7);
  std::cout << tests << " range edit 05 oracle comparisons passed\n";
}

#include "daily/algorithm/CyclicUnitConsumption.hpp"
#include "daily/algorithm/SubarrayPalindromeRepairTotal.hpp"
#include "daily/algorithm/TypedDemandPeakInventory.hpp"
#include "daily/algorithm/BoundedStepSubsequence.hpp"
#include "daily/algorithm/ExactColorfulDeletions.hpp"
#include "daily/algorithm/MonochromeComponentRepaint.hpp"
#include "daily/algorithm/SourceAddNondecreasingPlan.hpp"
#include "daily/algorithm/PrefixDivisibilitySteps.hpp"
#include "daily/algorithm/TwoSpacingColoringCount.hpp"
#include "daily/algorithm/WindowMinimumRemovalSpread.hpp"
#include "daily/algorithm/EqualEndpointRepaintCount.hpp"
#include "daily/algorithm/OneSolidWeightedWindow.hpp"
#include "daily/algorithm/FloorMultiplePreimage.hpp"
#include "daily/algorithm/DistinctEqualPairWindow.hpp"
#include "daily/algorithm/ForwardTrampolinePasses.hpp"
#include "daily/algorithm/BoundedMonotoneFillCount.hpp"
#include "daily/algorithm/GroupedQuotaRepayment.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using II = std::pair<int, int>;
using L = std::int64_t;
using U = std::uint64_t;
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
static int colors(const V &src) {
  std::set<V> reach{src};
  std::vector<V> q{src};
  while (!q.empty()) {
    V a = q.back();
    q.pop_back();
    for (int i = 0; i < (int)a.size(); ++i) {
      for (int j = i + 2; j < (int)a.size(); ++j) {
        if (a[i] == a[j]) {
          V b = a;
          std::fill(b.begin() + i, b.begin() + j + 1, b[i]);
          if (reach.insert(b).second) {
            q.push_back(b);
          }
        }
      }
    }
  }
  return (int)reach.size();
}
static int divbuttons(V a, const V &d) {
  int n = (int)a.size();
  for (int i = 0; i < n; ++i) {
    a[i] = (a[i] % d[i] + d[i]) % d[i];
  }
  std::vector<V> layer{a};
  std::set<V> seen{a};
  for (int dist = 0; !layer.empty(); ++dist) {
    std::vector<V> next;
    for (auto b : layer) {
      if (b == V(n)) {
        return dist;
      }
      auto v = b;
      for (int i = 0; i < n; ++i) {
        v[i] = (v[i] + 1) % d[i];
        if (seen.insert(v).second) {
          next.push_back(v);
        }
      }
    }
    layer = next;
  }
  std::abort();
}
static int demand(const std::vector<std::pair<bool, int>> &events, int mask) {
  std::map<int, int> stock;
  int held = 0, peak = 0;
  for (int i = 0; i < (int)events.size(); ++i) {
    auto [s, c] = events[i];
    if (s) {
      if (mask >> i & 1) {
        ++stock[c];
        peak = std::max(peak, ++held);
      }
    } else {
      if (mask >> i & 1 || !stock[c]) {
        return INT_MAX;
      }
      --stock[c];
      --held;
    }
  }
  return peak;
}
static int remspread(V a, int k, int q, int l = INT_MAX, int h = INT_MIN) {
  if (!q) {
    return h - l;
  }
  int best = INT_MAX;
  std::set<int> valid;
  for (int i = 0; i + k <= (int)a.size(); ++i) {
    auto m = *std::min_element(a.begin() + i, a.begin() + i + k);
    for (int j = i; j < i + k; ++j) {
      if (a[j] == m) {
        valid.insert(j);
      }
    }
  }
  for (int i : valid) {
    auto b = a;
    int v = a[i];
    b.erase(b.begin() + i);
    best = std::min(best, remspread(b, k, q - 1, std::min(l, v), std::max(h, v)));
  }
  return best;
}
static int jumpdist(V src) {
  std::set<V> seen{src};
  std::vector<V> layer{src};
  for (int depth = 0; !layer.empty(); ++depth) {
    std::vector<V> q;
    for (auto a : layer) {
      if (std::all_of(a.begin(), a.end(), [](int v) { return v == 1; })) {
        return depth;
      }
      for (int t = 0; t < (int)a.size(); ++t) {
        V b = a;
        for (int i = t; i < (int)b.size();) {
          int x = b[i];
          b[i] = std::max(1, x - 1);
          i += x;
        }
        if (seen.insert(b).second) {
          q.push_back(b);
        }
      }
    }
    layer.swap(q);
  }
  std::abort();
}
int main() {
  std::mt19937 g(270008);
  int tests = 0;
  for (int n = 0; n <= 6; ++n) {
    auto w = words(n, 3);
    for (auto a : w) {
      auto count = equal_endpoint_repaint_count(a, 1000000007);
      assert(count == colors(a));
      ++tests;
      int edits = 0;
      for (int l = 0; l < n; ++l) {
        for (int r = l + 1; r <= n; ++r) {
          for (int i = l, j = r - 1; i < j; ++i, --j) {
            edits += a[i] != a[j];
          }
        }
      }
      assert(subarray_palindrome_repair_total(a) == edits);
      ++tests;
      int len = 0, left = 0;
      for (int l = 0; l < n; ++l) {
        for (int r = l + 2; r <= n; r += 2) {
          bool ok = true;
          std::set<int> vals;
          for (int i = l; i < r; i += 2) {
            ok &= a[i] == a[i + 1] && vals.insert(a[i]).second;
          }
          if (ok && r - l > len) {
            len = r - l;
            left = l;
          }
        }
      }
      auto p = distinct_equal_pair_window(a);
      assert(p == II(left, left + len));
      ++tests;
      auto out = a;
      for (int k = 0; k <= 12; ++k) {
        V literal = a;
        int pos = 0, got = 0;
        while (got < k &&
               std::any_of(literal.begin(), literal.end(), [](int v) { return v > 0; })) {
          if (literal[pos]) {
            --literal[pos];
            ++got;
          }
          pos = (pos + 1) % n;
        }
        assert(cyclic_unit_consumption(a, k) == literal);
        ++tests;
      }
      if (n <= 5) {
        V j = a;
        for (auto &v : j) {
          ++v;
        }
        auto q = forward_trampoline_passes(j);
        assert(q.passes == jumpdist(j));
        int used = 0;
        for (int i = 0; i < n; ++i) {
          for (int h = 0; h < q.start[i]; ++h) {
            ++used;
            for (int z = i; z < n;) {
              int s = j[z];
              j[z] = std::max(1, s - 1);
              z += s;
            }
          }
        }
        assert(std::all_of(j.begin(), j.end(), [](int v) { return v == 1; }) && used == q.passes);
        ++tests;
      }
    }
    for (int rep = 0; rep < 120; ++rep) {
      V a = w[g() % w.size()], b = w[g() % w.size()];
      for (int &v : a) {
        v -= 1;
      }
      int req = g() % (n + 2);
      std::vector<std::pair<bool, int>> ev;
      std::vector<II> items, bands;
      for (int i = 0; i < n; ++i) {
        ev.emplace_back(bool(g() % 2), b[i]);
        items.emplace_back(b[i], a[i]);
        int l = (int)(g() % 3), r = (int)(g() % 3);
        bands.emplace_back(std::min(l, r), std::max(l, r));
      }
      int minpeak = INT_MAX, weighted = INT_MIN, best = 0, fr = (int)(g() % 6) - 3,
          to = fr + g() % 5;
      for (int m = 0; m < 1 << n; ++m) {
        minpeak = std::min(minpeak, demand(ev, m));
        int gain = 0, prev = -1, chosen = 0;
        bool separated = true, gap = true;
        for (int i = 0; i < n; ++i) {
          if (m >> i & 1) {
            ++chosen;
            gain += a[i];
            if (prev >= 0) {
              separated &= (b[prev] != b[i]);
              gap &= (fr <= a[i] - a[prev] && a[i] - a[prev] <= to);
            }
            prev = i;
          }
        }
        if (separated && chosen == n - req) {
          weighted = std::max(weighted, gain);
        }
        if (gap) {
          best = std::max(best, chosen);
        }
      }
      auto peak = typed_demand_peak_inventory(ev);
      assert(bool(peak) == (minpeak != INT_MAX));
      if (peak) {
        int m = 0;
        for (int i : peak->supplies) {
          m |= 1 << i;
        }
        assert(peak->peak == minpeak && demand(ev, m) == minpeak);
      }
      ++tests;
      auto c = exact_colorful_deletions(items, req);
      assert(bool(c) == (weighted != INT_MIN) && (!c || *c == weighted));
      ++tests;
      auto s = bounded_step_subsequence(a, fr, to);
      assert((int)s.size() == best);
      for (int t = 1; t < (int)s.size(); ++t) {
        assert(s[t - 1] < s[t] && a[s[t]] - a[s[t - 1]] >= fr && a[s[t]] - a[s[t - 1]] <= to);
      }
      ++tests;
      auto sorted = source_add_nondecreasing_plan(a);
      std::vector<L> vals(a.begin(), a.end());
      for (auto [x, y] : sorted.steps) {
        assert(x != y && x >= 0 && x < n && y >= 0 && y < n);
        vals[y] += vals[x];
      }
      assert(vals == sorted.values && std::is_sorted(vals.begin(), vals.end()) &&
             (int)sorted.steps.size() <= 2 * n);
      ++tests;
      V d = b;
      for (int &v : d) {
        ++v;
      }
      auto div = prefix_divisibility_steps(a, d);
      for (int i = 0; i < n; ++i) {
        int val = a[i];
        for (int j = i; j < n; ++j) {
          val += div.uses[j];
        }
        assert(val % d[i] == 0);
      }
      assert(std::accumulate(div.uses.begin(), div.uses.end(), 0LL) == div.total &&
             div.total == divbuttons(a, d));
      ++tests;
      MonochromeComponentRepaint cp(b);
      V board = b;
      for (int t = 0; t < 16 && n; ++t) {
        int i = g() % n, x = (int)(g() % 7) - 3, v = board[i], l = i, r = i + 1;
        while (l > 0 && board[l - 1] == v) {
          --l;
        }
        while (r < n && board[r] == v) {
          ++r;
        }
        std::fill(board.begin() + l, board.begin() + r, x);
        cp.paint(i, x);
        for (int j = 0; j < n; ++j) {
          assert(cp.color_at(j) == board[j]);
        }
        for (int j = -3; j < 4; ++j) {
          assert(cp.count(j) == std::count(board.begin(), board.end(), j));
        }
        ++tests;
      }
      std::vector<U> pos;
      U coord = 0;
      for (int i = 0; i < n; ++i) {
        coord += g() % 4;
        pos.push_back(coord);
      }
      U gap1 = g() % 6, gap2 = g() % 6;
      int ways = 0;
      for (int m = 0; m < 1 << n; ++m) {
        bool ok = true;
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < i; ++j) {
            if (!((m >> i ^ m >> j) & 1)) {
              ok &= (pos[i] - pos[j] >= ((m >> i & 1) ? gap1 : gap2));
            }
          }
        }
        ways += ok;
      }
      for (int mod : {1, 5, 2147483647}) {
        assert(two_spacing_coloring_count(pos, gap1, gap2, mod) == ways % mod);
        ++tests;
      }
      int count = 0;
      for (auto &v : w) {
        bool ok = std::is_sorted(v.begin(), v.end());
        for (int i = 0; i < n; ++i) {
          ok &= v[i] >= bands[i].first && v[i] <= bands[i].second;
        }
        count += ok;
      }
      assert(bounded_monotone_fill_count(bands, 71) == count % 71);
      ++tests;
      if (n) {
        int k = 1 + g() % n, q = 1 + g() % (n - k + 1);
        assert(window_minimum_removal_spread(a, k, q) == remspread(a, k, q));
        ++tests;
        auto solid = one_solid_weighted_window(a, k);
        int value = INT_MIN;
        for (int m = 0; m < 1 << n; ++m) {
          int total = 0;
          for (int i = 0; i < n; ++i) {
            if (m >> i & 1) {
              total += a[i];
            }
          }
          for (int l = 0; l + k <= n; ++l) {
            auto bits = (m >> l) & ((1 << k) - 1);
            if (bits == 0 || bits == (1 << k) - 1) {
              value = std::max(value, total);
            }
          }
        }
        int v = 0;
        for (int i = 0; i < n; ++i) {
          if ((solid.left <= i && i < solid.left + k) ? solid.black : a[i] > 0) {
            v += a[i];
          }
        }
        assert(solid.score == value && v == value);
        ++tests;
      }
      std::vector<U> units;
      for (int x : b) {
        units.push_back(x + 1);
      }
      U lo = g() % 10, hi = lo + g() % 10, cap = g() % 31;
      std::optional<std::pair<U, U>> wanted;
      for (U x = 0; x <= cap; ++x) {
        U y = x;
        for (auto u : units) {
          y -= y % u;
        }
        if (lo <= y && y <= hi) {
          if (!wanted) {
            wanted = std::pair(x, x);
          } else {
            wanted->second = x;
          }
        }
      }
      assert(floor_multiple_preimage(units, lo, hi, cap) == wanted);
      ++tests;
    }
  }
  for (int D = 0; D <= 55; ++D) {
    for (int T = 0; T < 7; ++T) {
      for (int min = 1; min <= 5; ++min) {
        for (int cap : {0, 1, 7, 18}) {
          std::optional<U> expected;
          for (int x = 1; x <= cap; ++x) {
            int left = D;
            for (int t = 0; t < T && left > 0; ++t) {
              left -= std::max(left / x, min);
            }
            if (left <= 0) {
              expected = x;
            }
          }
          assert(grouped_quota_repayment(D, T, min, cap) == expected);
          ++tests;
        }
      }
    }
  }
  auto high = floor_multiple_preimage({UINT64_MAX}, UINT64_MAX, UINT64_MAX, UINT64_MAX);
  assert(high && high->first == UINT64_MAX && high->second == UINT64_MAX);
  assert(two_spacing_coloring_count({0, UINT64_MAX}, UINT64_MAX, UINT64_MAX, 11) == 4);
  // Official sample 1 from eleven more AtCoder tasks; compare the specified
  // objective or interval, not a particular witness when several are accepted.
  assert(cyclic_unit_consumption({1, 3, 0}, 3) == V({0, 1, 0}));
  assert(subarray_palindrome_repair_total({5, 2, 1, 2, 2}) == 9);
  assert(typed_demand_peak_inventory({{true, 2},
                                      {true, 3},
                                      {true, 1},
                                      {true, 3},
                                      {true, 2},
                                      {false, 3},
                                      {true, 3},
                                      {true, 3},
                                      {false, 3},
                                      {true, 3},
                                      {false, 2},
                                      {false, 3},
                                      {false, 1}})
             ->peak == 3);
  assert(bounded_step_subsequence({3, 5, 1, 2}, -2, 2).size() == 3);
  assert(two_spacing_coloring_count({1, 3, 6, 9, 12}, 3, 7, 1000000007) == 5);
  assert(window_minimum_removal_spread({4, 3, 1, 5, 2}, 3, 2) == 1);
  assert(equal_endpoint_repaint_count({1, 2, 1, 2, 2}, 1000000007) == 3);
  assert(one_solid_weighted_window({-10, 10, -10, 10, -10}, 3).score == 10);
  auto rink = floor_multiple_preimage({3, 4, 3, 2}, 2, 2, UINT64_MAX);
  assert(rink && rink->first == 6 && rink->second == 8);
  auto span = distinct_equal_pair_window({2, 3, 1, 1, 2, 2, 1, 1});
  assert(span.second - span.first == 4);
  assert(bounded_monotone_fill_count({{1, 2}, {1, 3}}, 998244353) == 5);
  std::cout << tests << " range edit 08 oracle comparisons passed\n";
}

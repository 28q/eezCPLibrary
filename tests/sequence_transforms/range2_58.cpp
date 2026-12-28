#include "daily/algorithm/AndTargetBlockEndCost.hpp"
#include "daily/algorithm/AlternatingResidueSumSubsequence.hpp"
#include "daily/algorithm/NoRepeatCyclicScoreLaw.hpp"
#include "daily/algorithm/FixedInventoryRunCapWords.hpp"
#include "daily/algorithm/ClusteredCutEntryCosts.hpp"
#include "daily/algorithm/DynamicStrictExtremaCounts.hpp"
#include "daily/algorithm/MinimumWindowMexWidths.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 g(581783);
  for (int it = 0; it < 640; ++it) {
    int n = 1 + g() % 9, k = 1 + g() % n;
    V a(n), want(k);
    for (int &x : a) {
      x = g() % 8;
    }
    for (int &x : want) {
      x = g() % 8;
    }
    if (g() % 2) {
      want.clear();
      int v = a[0];
      for (int i = 1; i <= n; ++i) {
        if (i == n || g() % 3 == 0) {
          want.push_back(v);
          if (i < n) {
            v = a[i];
          }
        } else {
          v &= a[i];
        }
      }
    }
    I best = 100000;
    for (int m = 0; m < 1 << (n - 1); ++m) {
      if (std::popcount(unsigned(m)) + 1 == int(want.size())) {
        V labels;
        int v = a[0], cost = 0;
        for (int i = 0; i < n; ++i) {
          v &= a[i];
          if (i + 1 == n || (m >> i & 1)) {
            labels.push_back(v);
            cost += a[i];
            if (i + 1 < n) {
              v = a[i + 1];
            }
          }
        }
        if (labels == want) {
          best = std::min(best, I(cost));
        }
      }
    }
    auto cut = and_target_block_end_cost(a, want);
    assert(bool(cut) == (best < 100000));
    if (cut) {
      assert(cut->cost == best && cut->ends.size() == want.size());
      int l = 0, c = 0;
      for (std::size_t j = 0; j < want.size(); ++j) {
        int r = cut->ends[j], v = a[l];
        assert(r > l && r <= n);
        for (int p = l; p < r; ++p) {
          v &= a[p];
        }
        assert(v == want[j]);
        c += a[r - 1];
        l = r;
      }
      assert(l == n && c == best);
    }
    ++checks;
    int mod = 1 + g() % 6;
    for (int &x : a) {
      x = int(g() % 10) - 5;
    }
    int maxlen = 0;
    for (int m = 1; m < 1 << n; ++m) {
      V v;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          v.push_back(a[i]);
        }
      }
      bool ok = true;
      for (int i = 2; i < int(v.size()); ++i) {
        ok &= (v[i] - v[i - 2]) % mod == 0;
      }
      if (ok) {
        maxlen = std::max(maxlen, int(v.size()));
      }
    }
    auto alt = alternating_residue_sum_subsequence(a, mod);
    assert(int(alt.indices.size()) == maxlen);
    for (int i = 1; i < maxlen; ++i) {
      assert(alt.indices[i - 1] < alt.indices[i]);
      int x = a[alt.indices[i]] + a[alt.indices[i - 1]];
      assert((x - alt.residue) % mod == 0);
    }
    ++checks;
    int k1 = 1 + g() % n, dist = g() % n;
    I cheap = 100000;
    for (int m = 1; m < (1 << n); m += 2) {
      if (std::popcount(unsigned(m)) == k1) {
        V s;
        int sum = 0;
        for (int i = 0; i < n; ++i) {
          if (m >> i & 1) {
            s.push_back(i);
            sum += a[i];
          }
        }
        if (k1 == 1 || s.back() - s[1] <= dist) {
          cheap = std::min(cheap, I(sum));
        }
      }
    }
    auto c = clustered_cut_entry_costs(a, k1, dist);
    assert(bool(c) == (cheap < 100000));
    if (c) {
      I score = 0;
      for (int i : c->starts) {
        score += a[i];
      }
      assert(score == cheap && score == c->cost && c->starts.front() == 0 &&
             int(c->starts.size()) == k1 && (k1 == 1 || c->starts.back() - c->starts[1] <= dist));
    }
    ++checks;
    auto z = minimum_window_mex_widths(a);
    auto mex = [&](int l, int w) {
      std::set<int> f(a.begin() + l, a.begin() + l + w);
      int x = 0;
      while (f.contains(x)) {
        ++x;
      }
      return x;
    };
    for (int w = 1; w <= n; ++w) {
      int v = n;
      for (int l = 0; l + w <= n; ++l) {
        v = std::min(v, mex(l, w));
      }
      assert(z[w - 1].mex == v && mex(z[w - 1].left, w) == v);
      ++checks;
    }
    DynamicStrictExtremaCounts idx(a);
    for (int turn = 0; turn < 15; ++turn) {
      int pos = g() % n;
      a[pos] = int(g() % 7) - 3;
      idx.set(pos, a[pos]);
      int l = g() % (n + 1), r = l + g() % (n - l + 1), p = 0, v = 0;
      for (int i = l + 1; i + 1 < r; ++i) {
        p += a[i] > a[i - 1] && a[i] > a[i + 1];
        v += a[i] < a[i - 1] && a[i] < a[i + 1];
      }
      assert((idx.query(l, r) == std::pair{p, v}));
      ++checks;
    }
  }
  for (int n = 0; n < 10; ++n) {
    for (int z = 0; z <= n; ++z) {
      for (int c = 0; c <= 4; ++c) {
        for (int d = 0; d <= 4; ++d) {
          int ways = 0;
          for (int m = 0; m < 1 << n; ++m) {
            if (std::popcount(unsigned(m)) == n - z) {
              int run = 0, last = -1;
              bool ok = true;
              for (int i = 0; i < n; ++i) {
                int v = m >> i & 1;
                run = v == last ? run + 1 : 1;
                last = v;
                if (run > (v ? d : c)) {
                  ok = false;
                }
              }
              ways += ok;
            }
          }
          assert(fixed_inventory_run_cap_words(z, n - z, c, d, 29) == ways % 29);
          ++checks;
        }
      }
    }
  }
  for (int it = 0; it < 230; ++it) {
    int n = int(g() % 9);
    V opp(n), ways(2 * n + 1);
    for (int &x : opp) {
      x = g() % 3;
    }
    auto rec = [&](auto &&self, int i, int last, int score) -> void {
      if (i == n) {
        ++ways[n + score];
        return;
      }
      for (int x = 0; x < 3; ++x) {
        if (x != last) {
          int d = (x + 3 - opp[i]) % 3;
          self(self, i + 1, x, score + (d == 1) - (d == 2));
        }
      }
    };
    rec(rec, 0, -1, 0);
    for (int &x : ways) {
      x %= 17;
    }
    auto z = no_repeat_cyclic_score_law(opp, 17);
    assert(z.offset == n && z.count == ways);
    ++checks;
  }
  assert(and_target_block_end_cost({1, 4, 3, 3, 2}, {0, 3, 3, 2})->cost == 12 &&
         and_target_block_end_cost({2, 3, 5, 7, 7, 7, 5}, {0, 7, 5})->cost == 17 &&
         !and_target_block_end_cost({1, 2, 3, 4}, {2}));
  samples += 3;
  assert(alternating_residue_sum_subsequence({1, 2, 3, 4, 5}, 2).indices.size() == 5 &&
         alternating_residue_sum_subsequence({1, 4, 2, 3, 1, 4}, 3).indices.size() == 4);
  samples += 2;
  auto wins = [](V a) {
    auto p = no_repeat_cyclic_score_law(a);
    int s = 0;
    for (int i = p.offset + 1; i < int(p.count.size()); ++i) {
      s += p.count[i];
    }
    return s;
  };
  assert(wins({0, 0, 0}) == 3 && wins({0, 1, 2, 0, 1}) == 18);
  samples += 2;
  assert(fixed_inventory_run_cap_words(1, 1, 2, 2) == 2 &&
         fixed_inventory_run_cap_words(1, 2, 1, 1) == 1 &&
         fixed_inventory_run_cap_words(3, 3, 2, 2) == 14);
  samples += 3;
  assert(clustered_cut_entry_costs({1, 3, 2, 6, 4, 2}, 3, 3)->cost == 5 &&
         clustered_cut_entry_costs({10, 1, 2, 2, 2, 1}, 4, 3)->cost == 15 &&
         clustered_cut_entry_costs({10, 8, 18, 9}, 3, 1)->cost == 36);
  samples += 3;
  {
    DynamicStrictExtremaCounts z({3, 1, 4, 2, 5});
    z.set(3, 4);
    assert(z.query(0, 5).first == 0);
  }
  {
    DynamicStrictExtremaCounts z({4, 1, 4, 2, 1, 5});
    z.set(2, 4);
    assert(z.query(0, 3).first == 0 && z.query(0, 5).first == 1);
  }
  samples += 2;
  assert(minimum_window_mex_widths({0, 0, 1})[1].mex == 1);
  ++samples;
  assert(minimum_window_mex_widths({1, 1, 1})[1].mex == 0);
  ++samples;
  assert(minimum_window_mex_widths({0, 1, 0})[1].mex == 2);
  ++samples;
  assert(minimum_window_mex_widths({0, 0, 1, 2, 0, 1, 0})[2].mex == 2);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

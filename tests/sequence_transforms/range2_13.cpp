#include "daily/algorithm/CyclicMancalaSowing.hpp"
#include "daily/algorithm/ComingOfAgeStoneGifts.hpp"
#include "daily/algorithm/TernaryMajorityLeafEdits.hpp"
#include "daily/algorithm/DualResourceEnemyPrefix.hpp"
#include "daily/algorithm/CyclicHolidayProductivity.hpp"
#include "daily/algorithm/OneUnitDailyInventoryTrades.hpp"
#include "daily/algorithm/PairEndpointWindowSpectrum.hpp"
#include "daily/algorithm/ForbiddenBlockSumSplits.hpp"
#include <set>
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using E = std::pair<int, int>;
static int majority(V v) {
  while (v.size() > 1) {
    V w;
    for (int i = 0; i < (int)v.size(); i += 3) {
      w.push_back(v[i] + v[i + 1] + v[i + 2] >= 2);
    }
    v = w;
  }
  return v[0];
}
static L holiday(const V &a, unsigned mask) {
  int n = (int)a.size();
  L sum = 0;
  for (int i = 0; i < n; ++i) {
    int d = n;
    for (int j = 0; j < n; ++j) {
      if ((mask >> j) & 1) {
        d = std::min({d, std::abs(i - j), n - std::abs(i - j)});
      }
    }
    if (d) {
      sum += a[d - 1];
    }
  }
  return sum;
}
static int splits(const V &a, const V &f, int mod) {
  int n = (int)a.size();
  if (!n) {
    return 1 % mod;
  }
  int count = 0;
  for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
    bool ok = true;
    L s = 0;
    for (int j = 0; j < n; ++j) {
      s += a[j];
      if (j == n - 1 || (mask >> j & 1)) {
        ok &= std::find(f.begin(), f.end(), s) == f.end();
        s = 0;
      }
    }
    count += ok;
  }
  return count % mod;
}
int main() {
  int cnt = 0;
  std::mt19937 g(130781);
  for (int rep = 0; rep < 620; ++rep) {
    int n = g() % 9;
    V a(n);
    for (int &x : a) {
      x = g() % 8;
    }
    V moves;
    std::vector<L> literal(a.begin(), a.end());
    for (int t = 0; n && t < 8; ++t) {
      int i = g() % n;
      moves.push_back(i);
      int s = (int)literal[i];
      literal[i] = 0;
      for (int j = 1; j <= s; ++j) {
        ++literal[(i + j) % n];
      }
      assert(cyclic_mancala_sowing(a, moves) == literal);
      ++cnt;
    }
    std::vector<L> gift(a.begin(), a.end());
    for (int j = 0; j < n; ++j) {
      for (int i = 0; i < j; ++i) {
        if (gift[i] > 0) {
          --gift[i];
          ++gift[j];
        }
      }
    }
    assert(coming_of_age_stone_gifts(a) == gift);
    ++cnt;
    int z = rep % 4 == 0 ? 9 : rep % 4 == 1 ? 1 : 3;
    V bits(z), prices(z);
    for (int j = 0; j < z; ++j) {
      bits[j] = g() % 2;
      prices[j] = g() % 7;
    }
    for (int b = 0; b <= 1; ++b) {
      L best = LLONG_MAX;
      for (int mask = 0; mask < (1 << z); ++mask) {
        V w = bits;
        L cost = 0;
        for (int j = 0; j < z; ++j) {
          if (mask >> j & 1) {
            w[j] ^= 1;
            cost += prices[j];
          }
        }
        if (majority(w) == b) {
          best = std::min(best, cost);
        }
      }
      auto plan = ternary_majority_leaf_edits(bits, prices, b);
      V w = bits;
      L ps = 0;
      for (int j : plan.indices) {
        assert(j >= 0 && j < z);
        w[j] ^= 1;
        ps += prices[j];
      }
      assert(majority(w) == b && ps == best && best == plan.cost);
      ++cnt;
    }
    std::vector<E> fights(n);
    for (auto &[h, m] : fights) {
      h = g() % 7;
      m = g() % 7;
    }
    int hp = g() % 15, mp = g() % 15, level = 0;
    std::set<E> states{{hp, mp}};
    for (auto [h, m] : fights) {
      std::set<E> next;
      for (auto [x, y] : states) {
        if (x >= h) {
          next.emplace(x - h, y);
        }
        if (y >= m) {
          next.emplace(x, y - m);
        }
      }
      if (next.empty()) {
        break;
      }
      states.swap(next);
      ++level;
    }
    auto win = dual_resource_enemy_prefix(fights, hp, mp);
    assert(win.defeated == level && states.count({win.health, win.magic}));
    ++cnt;
    if (n) {
      V payment(n);
      for (int &x : payment) {
        x = int(g() % 15) - 6;
      }
      L best = LLONG_MIN;
      for (unsigned mask = 1; mask < (1u << n); ++mask) {
        best = std::max(best, holiday(payment, mask));
      }
      auto p = cyclic_holiday_productivity(payment);
      unsigned mask = 0;
      for (int j : p.holidays) {
        assert(j >= 0 && j < n && !(mask >> j & 1));
        mask |= 1u << j;
      }
      assert(mask && holiday(payment, mask) == best && p.production == best);
      ++cnt;
    }
    L best = 0;
    auto dfs = [&](auto &&self, int j, int inventory, L cash) -> void {
      if (j == n) {
        if (!inventory) {
          best = std::max(best, cash);
        }
        return;
      }
      self(self, j + 1, inventory, cash);
      self(self, j + 1, inventory + 1, cash - a[j]);
      if (inventory) {
        self(self, j + 1, inventory - 1, cash + a[j]);
      }
    };
    dfs(dfs, 0, 0, 0);
    auto p = one_unit_daily_inventory_trades(a);
    L cash = 0;
    int held = 0;
    for (int j = 0; j < n; ++j) {
      int x = p.action[j];
      assert(-1 <= x && x <= 1);
      held -= x;
      assert(held >= 0);
      cash += L(x) * a[j];
    }
    assert(cash == best && best == p.profit && !held);
    ++cnt;
    int m = g() % 9;
    std::vector<E> pairs;
    if (m) {
      for (int j = 0; j < n; ++j) {
        pairs.emplace_back(g() % m, g() % m);
      }
    }
    V counts(m + 1);
    for (int l = 0; l < m; ++l) {
      for (int r = l + 1; r <= m; ++r) {
        bool ok = true;
        for (auto [x, y] : pairs) {
          ok &= (l <= x && x < r) || (l <= y && y < r);
        }
        counts[r - l] += ok;
      }
    }
    assert(pair_endpoint_window_spectrum(m, pairs) == counts);
    ++cnt;
    V f(g() % 6);
    for (int &x : f) {
      x = int(g() % 7) - 3;
    }
    for (int &x : a) {
      x = int(g() % 9) - 4;
    }
    int mod = std::array<int, 4>{1, 6, 998244353, INT_MAX}[rep % 4];
    assert(forbidden_block_sum_splits(a, f, mod) == splits(a, f, mod));
    ++cnt;
  }
  /* ABC340E sample 1 */ assert(
      (cyclic_mancala_sowing({1, 2, 3, 4, 5}, {2, 4, 0}) == std::vector<L>{0, 4, 2, 7, 2}));
  ++cnt;
  /* ABC340E sample 2 */ assert((
      cyclic_mancala_sowing({1000000000, 1000000000, 1000000000}, {0, 1, 0, 1, 0, 1, 0, 1, 0, 1}) ==
      std::vector<L>{104320141, 45436840, 2850243019}));
  ++cnt;
  /* ABC340E sample 3 */ assert((cyclic_mancala_sowing({1}, {0, 0, 0, 0}) == std::vector<L>{1}));
  ++cnt;
  /* ABC388D sample 1 */ assert(
      (coming_of_age_stone_gifts({5, 0, 9, 3}) == std::vector<L>{2, 0, 10, 5}));
  ++cnt;
  /* ABC388D sample 2 */ assert(
      (coming_of_age_stone_gifts({4, 6, 7, 2, 5}) == std::vector<L>{0, 4, 7, 4, 9}));
  ++cnt;
  /* ABC388D sample 3 */ assert((coming_of_age_stone_gifts({2, 9, 1, 2, 0, 4, 6, 7, 1, 5}) ==
                                 std::vector<L>{0, 2, 0, 0, 0, 4, 7, 10, 4, 10}));
  ++cnt;
  /* ABC391E sample 1 */ assert(
      (ternary_majority_leaf_edits({0, 1, 0, 0, 1, 1, 1, 0, 1}, V(9, 1),
                                   1 - majority({0, 1, 0, 0, 1, 1, 1, 0, 1}))
           .cost == 1));
  ++cnt;
  /* ABC391E sample 2 */ assert(
      (ternary_majority_leaf_edits({0, 0, 0}, V(3, 1), 1 - majority({0, 0, 0})).cost == 2));
  ++cnt;
  /* ABC410E sample 1 */ assert(
      (dual_resource_enemy_prefix({{5, 8}, {5, 6}, {7, 9}, {99, 99}}, 10, 14).defeated == 3));
  ++cnt;
  /* ABC410E sample 2 */ assert(
      (dual_resource_enemy_prefix({{3, 3}, {3, 3}, {3, 3}}, 3000, 3000).defeated == 3));
  ++cnt;
  /* ABC410E sample 3 */ assert(
      (dual_resource_enemy_prefix(
           {{2, 2}, {2, 3}, {2, 2}, {1, 2}, {2, 3}, {1, 2}, {3, 3}, {3, 2}, {3, 1}, {3, 2}}, 8, 8)
           .defeated == 9));
  ++cnt;
  /* ABC285E sample 1 */ assert(
      (cyclic_holiday_productivity({10, 10, 1, 1, 1, 1, 1}).production == 50));
  ++cnt;
  /* ABC285E sample 2 */ assert(
      (cyclic_holiday_productivity({200000000, 500000000, 1000000000, 800000000, 100000000,
                                    80000000, 600000, 900000000, 1, 20})
           .production == 5100000000));
  ++cnt;
  /* ABC285E sample 3 */ assert(
      (cyclic_holiday_productivity({38,    7719,  21238, 2437,  8855,  11797, 8365,
                                    32285, 10450, 30612, 5853,  28100, 1142,  281,
                                    20537, 15921, 8945,  26285, 2997,  14680})
           .production == 236980));
  ++cnt;
  /* ABC250G sample 1 */ assert(
      (one_unit_daily_inventory_trades({2, 5, 4, 3, 7, 1, 8, 6}).profit == 16));
  ++cnt;
  /* ABC250G sample 2 */ assert(
      (one_unit_daily_inventory_trades({10000, 1000, 100, 10, 1}).profit == 0));
  ++cnt;
  /* ABC250G sample 3 */ assert(
      (one_unit_daily_inventory_trades({300, 1, 4000, 1, 50000, 900000000, 20, 600000, 50000, 300,
                                        50000, 80000000, 900000000, 7000000, 900000000})
           .profit == 2787595378));
  ++cnt;
  /* ABC260E sample 1 */ assert(
      (pair_endpoint_window_spectrum(5, {{0, 2}, {0, 3}, {1, 4}}) == V{0, 0, 1, 3, 2, 1}));
  ++cnt;
  /* ABC260E sample 2 */ assert((pair_endpoint_window_spectrum(2, {{0, 1}}) == V{0, 2, 1}));
  ++cnt;
  /* ABC260E sample 3 */ assert(
      (pair_endpoint_window_spectrum(9, {{0, 4}, {0, 6}, {4, 5}, {4, 7}, {1, 5}}) ==
       V{0, 0, 0, 1, 2, 4, 4, 3, 2, 1}));
  ++cnt;
  /* ABC370E sample 1 */ assert((forbidden_block_sum_splits({1, 2, 3}, {3}, 998244353) == 2));
  ++cnt;
  /* ABC370E sample 2 */ assert((forbidden_block_sum_splits({0, 0, 0, 0, 0}, {0}, 998244353) == 0));
  ++cnt;
  /* ABC370E sample 3 */ assert(
      (forbidden_block_sum_splits({-5, -1, -7, 6, -6, -2, -5, 10, 2, -10}, {5}, 998244353) == 428));
  ++cnt;
  std::cout << cnt << " range edit 13 oracle comparisons passed\n";
}

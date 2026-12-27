#include <set>
#include "daily/algorithm/DiceSubsetTargetProbability.hpp"
#include "daily/algorithm/MaximumStrictIntervalCrossings.hpp"
#include "daily/algorithm/CooldownBatchShippingWait.hpp"
#include "daily/algorithm/ForbiddenIntervalContainmentCounts.hpp"
#include "daily/algorithm/RecoveryGateMealSelection.hpp"
#include "daily/algorithm/BalancedThreeTeamTransfers.hpp"
#include "daily/algorithm/MarkedTripleMexDistribution.hpp"
#include "daily/algorithm/MarkedRandomSwapLaw.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <string>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using P = std::pair<int, int>;
constexpr I M = 998244353;
static I pw(I a, I e) {
  I z = 1;
  for (; e; e /= 2, a = a * a % M) {
    if (e % 2) {
      z = z * a % M;
    }
  }
  return z;
}
int main() {
  std::mt19937 rng(367241);
  int checks = 0, samples = 0;
  for (int t = 0; t < 420; ++t) {
    int n = rng() % 6, goal = rng() % 10;
    V a(n), v(n);
    for (int &i : a) {
      i = 1 + rng() % 4;
    }
    int wins = 0, total = 0;
    auto rec = [&](auto &&self, int i) -> void {
      if (i == n) {
        ++total;
        bool yes = false;
        for (int mask = 0; mask < (1 << n); ++mask) {
          int z = 0;
          for (int j = 0; j < n; ++j) {
            if (mask >> j & 1) {
              z += v[j];
            }
          }
          if (z == goal) {
            yes = true;
            break;
          }
        }
        wins += yes;
        return;
      }
      for (int x = 1; x <= a[i]; ++x) {
        v[i] = x;
        self(self, i + 1);
      }
    };
    rec(rec, 0);
    assert(dice_subset_target_probability(a, goal) == wins * pw(total, M - 2) % M);
    ++checks;
  }
  for (int t = 0; t < 1000; ++t) {
    int B = 1 + rng() % 14, n = rng() % 18;
    std::vector<P> a;
    for (int i = 0; i < n; ++i) {
      int l = rng() % B, r = l + 1 + rng() % (B - l);
      a.emplace_back(l, r);
    }
    int top = -1, bl = -1, br = -1;
    for (int l = 0; l < B; ++l) {
      for (int r = l + 1; r <= B; ++r) {
        int cnt = 0;
        for (auto [L, R] : a) {
          if ((l < L && L < r && r < R) || (L < l && l < R && R < r)) {
            ++cnt;
          }
        }
        if (cnt > top) {
          top = cnt;
          bl = l;
          br = r;
        }
      }
    }
    auto z = maximum_strict_interval_crossings(B, a);
    assert(z.count == top && z.l == bl && z.r == br);
    ++checks;
  }
  for (int t = 0; t < 220; ++t) {
    int n = rng() % 7, cap = 1 + rng() % 5, gap = rng() % 6;
    V a(n), order(n);
    for (int &i : a) {
      i = int(rng() % 8) - 4;
    }
    std::sort(a.begin(), a.end());
    std::iota(order.begin(), order.end(), 0);
    I best = INT64_MAX;
    do {
      for (int mask = 0; mask < (1 << std::max(0, n - 1)); ++mask) {
        I prev = -1000, cost = 0;
        int first = 0;
        bool ok = true;
        for (int i = 0; i < n; ++i) {
          if (i == n - 1 || (mask >> i & 1)) {
            if (i - first + 1 > cap) {
              ok = false;
              break;
            }
            I day = prev + gap;
            for (int j = first; j <= i; ++j) {
              day = std::max(day, I(a[order[j]]));
            }
            for (int j = first; j <= i; ++j) {
              cost += day - a[order[j]];
            }
            first = i + 1;
            prev = day;
          }
        }
        if (ok) {
          best = std::min(best, cost);
        }
      }
    } while (std::next_permutation(order.begin(), order.end()));
    assert(cooldown_batch_shipping_wait(std::vector<I>(a.begin(), a.end()), cap, gap) == best);
    ++checks;
  }
  for (int t = 0; t < 720; ++t) {
    int n = rng() % 11, m = n ? rng() % 13 : 0;
    std::vector<P> a;
    for (int j = 0; j < m; ++j) {
      int l = rng() % n, r = l + 1 + rng() % (n - l);
      a.emplace_back(l, r);
    }
    auto count = [&](int skip) {
      I z = 0;
      for (int l = 0; l < n; ++l) {
        for (int r = l + 1; r <= n; ++r) {
          bool ok = true;
          for (int j = 0; j < m; ++j) {
            if (j != skip && l <= a[j].first && a[j].second <= r) {
              ok = false;
            }
          }
          z += ok;
        }
      }
      return z;
    };
    auto q = forbidden_interval_containment_counts(n, a);
    I baseline = count(-1), opt = baseline;
    assert(q.base == baseline);
    for (int j = 0; j < m; ++j) {
      I x = count(j);
      assert(q.gain[j] == x - baseline);
      opt = std::max(opt, x);
    }
    assert(q.best == opt);
    ++checks;
  }
  for (int t = 0; t < 660; ++t) {
    int n = rng() % 12;
    std::vector<P> a(n);
    for (auto &[x, y] : a) {
      x = rng() % 2;
      y = int(rng() % 16) - 8;
    }
    auto score = [&](int s) {
      int state = 0;
      I z = 0;
      for (int j = 0; j < n; ++j) {
        if (s >> j & 1) {
          auto [type, v] = a[j];
          if (type == 1 && state == 1) {
            return I(-100000);
          }
          state = type;
          z += v;
        }
      }
      return z;
    };
    I best = 0;
    for (int s = 0; s < (1 << n); ++s) {
      best = std::max(best, score(s));
    }
    auto q = recovery_gate_meal_selection(a);
    int mask = 0, last = -1;
    for (int j : q.indices) {
      assert(j > last && j < n);
      mask |= 1 << j;
      last = j;
    }
    assert(q.score == best && score(mask) == best);
    ++checks;
  }
  for (int t = 0; t < 660; ++t) {
    int n = rng() % 9;
    std::vector<P> a(n);
    for (auto &[s, v] : a) {
      s = rng() % 3;
      v = rng() % 6;
    }
    int b = n + 1;
    std::array<int, 3> sum{};
    auto rec = [&](auto &&self, int i, int cost) -> void {
      if (i == n) {
        if (sum[0] == sum[1] && sum[1] == sum[2]) {
          b = std::min(b, cost);
        }
        return;
      }
      for (int j = 0; j < 3; ++j) {
        sum[j] += a[i].second;
        self(self, i + 1, cost + (j != a[i].first));
        sum[j] -= a[i].second;
      }
    };
    rec(rec, 0, 0);
    assert(balanced_three_team_transfers(a).value_or(n + 1) == b);
    ++checks;
  }
  for (int t = 0; t < 700; ++t) {
    int n = rng() % 18;
    V a(n);
    std::string s;
    for (int &i : a) {
      i = rng() % 3;
      s += std::string("MEX")[rng() % 3];
    }
    std::array<I, 4> cnt{};
    I tot = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        for (int k = j + 1; k < n; ++k) {
          if (s[i] == 'M' && s[j] == 'E' && s[k] == 'X') {
            std::set<int> h{a[i], a[j], a[k]};
            int m = 0;
            while (h.count(m)) {
              ++m;
            }
            ++cnt[m];
            tot += m;
          }
        }
      }
    }
    auto z = marked_triple_mex_distribution(a, s);
    assert(z.by_mex == cnt && z.weighted == tot);
    ++checks;
  }
  for (int n = 1; n <= 7; ++n) {
    for (int start = 0; start < n; ++start) {
      std::vector<I> cnt(n);
      cnt[start] = 1;
      I total = 1;
      for (int k = 0; k < 8; ++k) {
        auto q = marked_random_swap_law(n, start, k);
        I inv = pw(total, M - 2), mean = 0;
        for (int j = 0; j < n; ++j) {
          I v = cnt[j] * inv % M;
          assert(v == (j == start ? q.same : q.other));
          mean = (mean + v * j) % M;
        }
        assert(mean == q.mean);
        ++checks;
        std::vector<I> next(n);
        for (int i = 0; i < n; ++i) {
          for (int j = 0; j < n; ++j) {
            for (int z = 0; z < n; ++z) {
              int dest = z == i ? j : z == j ? i : z;
              next[dest] = (next[dest] + cnt[z]) % M;
            }
          }
        }
        total = total * n * n % M;
        cnt.swap(next);
      }
    }
  }
  assert(dice_subset_target_probability({1, 7, 2, 9}, 10) == 942786334LL);
  ++samples;
  assert(dice_subset_target_probability({1, 10, 100, 1000, 10000, 100000, 1000000}, 10) ==
         996117877LL);
  ++samples;
  {
    auto q = maximum_strict_interval_crossings(1000000000,
                                               {{1, 7}, {3, 9}, {7, 18}, {10, 14}, {15, 20}});
    assert(q.l == 4 && q.r == 11);
    ++samples;
  }
  {
    auto q = maximum_strict_interval_crossings(1000000000, {{856977192, 996441446},
                                                            {298251737, 935869360},
                                                            {396653206, 658841528},
                                                            {710569907, 929136831},
                                                            {325371222, 425309117},
                                                            {379628374, 697340458},
                                                            {835681913, 939343451},
                                                            {140179224, 887672320},
                                                            {375607390, 611397526},
                                                            {93530028, 581033295},
                                                            {249611310, 775998537}});
    assert(q.l == 396653207 && q.r == 887672321);
    ++samples;
  }
  assert(cooldown_batch_shipping_wait({1, 5, 6, 10, 12}, 2, 3) == 2LL);
  ++samples;
  assert(cooldown_batch_shipping_wait({1000000000000}, 1, 1000000000) == 0LL);
  ++samples;
  assert(cooldown_batch_shipping_wait({1, 3, 3, 6, 6, 6, 10, 10, 10, 10, 15, 15, 15, 15, 15}, 4,
                                      5) == 35LL);
  ++samples;
  assert(forbidden_interval_containment_counts(4, {{0, 2}, {2, 4}}).base == 5LL);
  ++samples;
  assert(forbidden_interval_containment_counts(5, {{0, 1}, {1, 2}, {2, 3}, {3, 4}, {4, 5}, {0, 5}})
             .base == 0LL);
  ++samples;
  assert(forbidden_interval_containment_counts(
             20, {{7, 12}, {13, 20}, {10, 13}, {4, 19}, {3, 11}, {0, 6}})
             .base == 102LL);
  ++samples;
  assert(recovery_gate_meal_selection({{1, 100}, {1, 300}, {0, -200}, {1, 500}, {1, 300}}).score ==
         600LL);
  ++samples;
  assert(recovery_gate_meal_selection({{0, -1}, {1, -2}, {0, -3}, {1, -4}}).score == 0LL);
  ++samples;
  assert(recovery_gate_meal_selection({{1, 900000000},
                                       {0, 600000000},
                                       {1, -300000000},
                                       {0, -700000000},
                                       {1, 200000000},
                                       {1, 300000000},
                                       {0, -600000000},
                                       {1, -900000000},
                                       {1, 600000000},
                                       {1, -100000000},
                                       {1, -400000000},
                                       {0, 900000000},
                                       {0, 200000000},
                                       {1, -500000000},
                                       {1, 900000000}})
             .score == 4100000000LL);
  ++samples;
  assert(marked_triple_mex_distribution({1, 1, 0, 2}, "MEEX").weighted == 3LL);
  ++samples;
  assert(marked_triple_mex_distribution({0, 0, 0}, "XXX").weighted == 0LL);
  ++samples;
  assert(marked_triple_mex_distribution({1, 1, 2, 0, 0, 2, 0, 2, 0, 0, 0, 0, 0, 2, 2},
                                        "EXMMXXXEMEXEXMM")
             .weighted == 13LL);
  ++samples;
  assert(((marked_random_swap_law(2, 0, 1).mean + 1LL) % 998244353) == 499122178LL);
  ++samples;
  assert(((marked_random_swap_law(3, 0, 2).mean + 1LL) % 998244353) == 554580198LL);
  ++samples;
  assert(((marked_random_swap_law(4, 0, 4).mean + 1LL) % 998244353) == 592707587LL);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

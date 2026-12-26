#include "daily/algorithm/LengthMultipleRangeAlignment.hpp"
#include "daily/algorithm/IncreasingDequeHarvest.hpp"
#include "daily/algorithm/AlternatingTowerSessions.hpp"
#include "daily/algorithm/DeferredTrapSkippedCosts.hpp"
#include "daily/algorithm/LinearPromotionSavings.hpp"
#include "daily/algorithm/CyclicIncreasingDayVacation.hpp"
#include "daily/algorithm/ExpiringBatchAppointments.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static int harvest(const V &a, int l, int r, L last) {
  if (l == r) {
    return 0;
  }
  int best = 0;
  if (a[l] > last) {
    best = 1 + harvest(a, l + 1, r, a[l]);
  }
  if (a[r - 1] > last) {
    best = std::max(best, 1 + harvest(a, l, r - 1, a[r - 1]));
  }
  return best;
}
static L tower(const V &a, int i, bool pay) {
  if (i == (int)a.size()) {
    return 0;
  }
  L best = tower(a, i + 1, !pay) + (pay ? a[i] : 0);
  if (i + 1 < (int)a.size()) {
    best = std::min(best, tower(a, i + 2, !pay) + (pay ? L(a[i]) + a[i + 1] : 0));
  }
  return best;
}
static int batches(const V &a, int cap, int life, int wait) {
  int n = (int)a.size();
  V dp(1 << n, n + 1);
  dp[0] = 0;
  for (int mask = 1; mask < (1 << n); ++mask) {
    for (int sub = mask; sub; sub = (sub - 1) & mask) {
      if (std::popcount((unsigned)sub) > cap) {
        continue;
      }
      int earliest = INT_MAX, latest = INT_MIN;
      for (int i = 0; i < n; ++i) {
        if (sub >> i & 1) {
          earliest = std::min(earliest, a[i] + wait);
          latest = std::max(latest, a[i] - life);
        }
      }
      if (latest <= earliest) {
        dp[mask] = std::min(dp[mask], dp[mask ^ sub] + 1);
      }
    }
  }
  return dp.back();
}
int main() {
  std::mt19937 gen(153063);
  int cnt = 0;
  for (int rep = 0; rep < 470; ++rep) {
    int n = gen() % 9;
    V a(n), b(n);
    for (int &x : a) {
      x = int(gen() % 13) - 6;
    }
    for (int &x : b) {
      x = int(gen() % 13) - 6;
    }
    auto plan = length_multiple_range_alignment(a, b);
    std::vector<L> w(a.begin(), a.end());
    assert(plan.size() <= 3);
    for (const auto &o : plan) {
      assert(o.left >= 0 && o.left < o.right && o.right <= n &&
             (int)o.delta.size() == o.right - o.left);
      for (int j = o.left; j < o.right; ++j) {
        L x = o.delta[j - o.left];
        assert(x % (o.right - o.left) == 0);
        w[j] += x;
      }
    }
    assert(std::equal(w.begin(), w.end(), b.begin()));
    ++cnt;
    auto s = increasing_deque_harvest(a);
    assert((int)s.size() == harvest(a, 0, n, LLONG_MIN));
    int l = 0, r = n;
    L prev = LLONG_MIN;
    for (char side : s) {
      assert(l < r && (side == 'L' || side == 'R'));
      int x = side == 'L' ? a[l++] : a[--r];
      assert(x > prev);
      prev = x;
    }
    ++cnt;
    int nk = gen() % (n + 2);
    L best = LLONG_MAX;
    int bs = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
      int skipped = 0;
      L cost = 0;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          ++skipped;
        } else {
          cost += a[i] + skipped;
        }
      }
      if (skipped <= nk && (cost < best || (cost == best && skipped < bs))) {
        best = cost;
        bs = skipped;
      }
    }
    auto trap = deferred_trap_skipped_costs(a, nk);
    assert(trap.cost == best && (int)trap.skipped.size() == bs &&
           std::is_sorted(trap.skipped.begin(), trap.skipped.end()));
    int skips = 0;
    L replay = 0;
    for (int i = 0; i < n; ++i) {
      if (skips < bs && trap.skipped[skips] == i) {
        ++skips;
      } else {
        replay += a[i] + skips;
      }
    }
    assert(replay == best && skips == bs);
    ++cnt;
    for (int &x : a) {
      x = gen() % 7;
    }
    auto p = alternating_tower_sessions(a);
    assert(p.cost == tower(a, 0, true));
    int i = 0;
    p.cost *= -1;
    for (int j = 0; j < (int)p.takes.size(); ++j) {
      int k = p.takes[j];
      assert(k >= 1 && k <= 2 && i + k <= n);
      if (!(j % 2)) {
        p.cost += std::accumulate(a.begin() + i, a.begin() + i + k, L(0));
      }
      i += k;
    }
    assert(i == n && p.cost == 0);
    ++cnt;
    std::sort(b.begin(), b.end());
    int cap = gen() % 4 + 1, life = gen() % 5, wait = gen() % 5;
    auto apps = expiring_batch_appointments(b, cap, life, wait);
    assert((int)apps.size() == batches(b, cap, life, wait));
    int idx = 0;
    for (auto [f, to, open] : apps) {
      assert(f == idx && to > f && to - f <= cap);
      for (int j = f; j < to; ++j) {
        auto at = std::max<L>(open, b[j]);
        assert(at <= open + life && at <= L(b[j]) + wait);
      }
      idx = to;
    }
    assert(idx == n);
    ++cnt;
    if (n) {
      V rate(n), fee(n - 1);
      int v0 = 1 + gen() % 3;
      for (int &x : rate) {
        v0 += gen() % 3;
        x = v0;
      }
      for (int &x : fee) {
        x = gen() % 14;
      }
      int goal = gen() % 23;
      auto saving = linear_promotion_savings(rate, fee, goal);
      std::set<std::pair<int, int>> states{{0, 0}};
      int day = 0;
      while (
          std::none_of(states.begin(), states.end(), [&](auto st) { return st.second >= goal; })) {
        std::set<std::pair<int, int>> next;
        for (auto [j, cash] : states) {
          next.emplace(j, cash + rate[j]);
          if (j + 1 < n && cash >= fee[j]) {
            next.emplace(j + 1, cash - fee[j]);
          }
        }
        states = next;
        ++day;
      }
      assert(saving.days == day && (int)saving.work.size() == saving.final_grade + 1);
      L cash = 0, days = saving.final_grade;
      for (int j = 0; j <= saving.final_grade; ++j) {
        days += saving.work[j];
        cash += rate[j] * saving.work[j];
        if (j < saving.final_grade) {
          assert(cash >= fee[j]);
          cash -= fee[j];
        }
      }
      assert(days == day && cash >= goal);
      ++cnt;
      V month(n), expanded;
      for (int &x : month) {
        x = 1 + gen() % 6;
        for (int j = 1; j <= x; ++j) {
          expanded.push_back(j);
        }
      }
      int total = (int)expanded.size();
      for (int period = 0; period <= total; ++period) {
        L want = 0;
        for (int start = 0; start < total; ++start) {
          L val = 0;
          for (int t = 0; t < period; ++t) {
            val += expanded[(start + t) % total];
          }
          want = std::max(want, val);
        }
        auto va = cyclic_increasing_day_vacation(month, period);
        assert(va.reward == want);
        if (period) {
          int end = std::accumulate(month.begin(), month.begin() + va.month, 0) + va.day - 1;
          L actual = 0;
          for (int j = 0; j < period; ++j) {
            actual += expanded[(end - j + total) % total];
          }
          assert(actual == want);
        }
        ++cnt;
      }
    }
  }
  auto p = length_multiple_range_alignment({INT_MIN, INT_MAX}, {INT_MAX, INT_MIN});
  std::vector<L> v = {INT_MIN, INT_MAX};
  for (auto &t : p) {
    for (int i = t.left; i < t.right; ++i) {
      v[i] += t.delta[i - t.left];
    }
  }
  assert((v == std::vector<L>{INT_MAX, INT_MIN}));
  assert(cyclic_increasing_day_vacation({INT_MAX}, 1).reward == INT_MAX);
  cnt += 2;
  std::cout << cnt << " range edit 15 oracle comparisons passed\n";
}

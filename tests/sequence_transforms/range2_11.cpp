#include "daily/algorithm/PrefixRecordTrainGroups.hpp"
#include "daily/algorithm/SingleEditTurningPoints.hpp"
#include "daily/algorithm/StrideMonotoneReplacements.hpp"
#include "daily/algorithm/WaterTankFirstArrivals.hpp"
#include "daily/algorithm/ContiguousRobotBudget.hpp"
#include "daily/algorithm/PeriodicPrefixHarvest.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static int turning(const V &a) {
  int cnt = 0;
  for (int i = 1; i + 1 < (int)a.size(); ++i) {
    cnt += (a[i - 1] < a[i] && a[i + 1] < a[i]) || (a[i - 1] > a[i] && a[i + 1] > a[i]);
  }
  return cnt;
}
static int repair(const V &a, int k) {
  int n = (int)a.size(), best = 0;
  for (int m = 0; m < (1 << n); ++m) {
    int kept = 0;
    bool ok = true;
    for (int i = 0; i < n; ++i) {
      if (m >> i & 1) {
        ++kept;
        for (int j = i + k; j < n; j += k) {
          if (m >> j & 1) {
            ok &= a[i] <= a[j];
          }
        }
      }
    }
    if (ok) {
      best = std::max(best, kept);
    }
  }
  return n - best;
}
static std::vector<L> water(const V &a) {
  int n = (int)a.size();
  V v(n + 1);
  std::vector<L> t(n);
  for (int d = 1; n && !t.back(); ++d) {
    ++v[0];
    for (int j = 1; j <= n; ++j) {
      if (v[j - 1] > v[j] && v[j - 1] > a[j - 1]) {
        --v[j - 1];
        ++v[j];
        if (!t[j - 1]) {
          t[j - 1] = d;
        }
      }
    }
    assert(d < 1000);
  }
  return t;
}
static L farm(V a, const V &w, int d, int day = 0) {
  if (day == d) {
    return 0;
  }
  int s = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    s += a[i] == i + 1;
  }
  auto got = s + farm(V(a.size(), 0), w, d, day + 1);
  for (int i = 0; i < w[day % w.size()]; ++i) {
    ++a[i];
  }
  return std::max(got, farm(a, w, d, day + 1));
}
int main() {
  int count = 0;
  std::mt19937 g(119911);
  for (int rep = 0; rep < 640; ++rep) {
    int n = g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 9) - 4;
    }
    auto x = a;
    int naive = turning(x);
    for (int i = 0; i < n; ++i) {
      auto old = x[i];
      for (int y = -5; y <= 5; ++y) {
        x[i] = y;
        naive = std::min(naive, turning(x));
      }
      x[i] = old;
    }
    auto t = single_edit_turning_points(a);
    assert(t.count == naive);
    if (t.index != -1) {
      x[t.index] = t.value;
    }
    assert(turning(x) == naive);
    ++count;
    for (int k = 1; k <= n + 1; ++k) {
      auto s = stride_monotone_replacements(a, k);
      assert(s.changed == repair(a, k));
      int delta = 0;
      for (int j = 0; j < n; ++j) {
        delta += a[j] != s.values[j];
        if (j + k < n) {
          assert(s.values[j] <= s.values[j + k]);
        }
      }
      assert(delta == s.changed);
      ++count;
    }
    PrefixRecordTrainGroups p(a);
    V v = a;
    for (int j = 0; j < 19; ++j) {
      if (n) {
        int i = g() % n;
        v[i] -= g() % 5;
        p.decrease_to(i, v[i]);
      }
      V leaders;
      int low = 0;
      for (int i = 0; i < n; ++i) {
        if (!i || v[i] < low) {
          low = v[i];
          leaders.push_back(i);
        }
        assert(p.speed(i) == low);
      }
      assert(p.group_count() == (int)leaders.size() && p.leaders() == leaders);
      ++count;
    }
    V heights(n), cost(n), run(n);
    for (int i = 0; i < n; ++i) {
      heights[i] = g() % 6;
      cost[i] = g() % 9;
      run[i] = g() % 8;
    }
    assert(water_tank_first_arrivals(heights) == water(heights));
    ++count;
    L b = g() % 140;
    std::pair<int, int> best{0, 0};
    for (int i = 0; i < n; ++i) {
      int charge = 0;
      L sum = 0;
      for (int j = i; j < n; ++j) {
        charge = std::max(charge, cost[j]);
        sum += run[j];
        if (charge + (j - i + 1) * sum <= b && j - i + 1 > best.second - best.first) {
          best = {i, j + 1};
        }
      }
    }
    assert(contiguous_robot_budget(cost, run, b) == best);
    ++count;
    if (n) {
      int m = g() % 6 + 1, d = g() % 10;
      V w(m);
      for (int &z : w) {
        z = g() % n + 1;
      }
      auto v2 = periodic_prefix_harvest(a, w, d);
      assert(v2.score == farm(a, w, d));
      if (d) {
        assert(v2.first_day >= 1 && v2.first_day <= d);
        int got = 0;
        auto tmp = a;
        for (int day = 0; day < d; ++day) {
          if (day + 1 == v2.first_day ||
              (day + 1 > v2.first_day && (day + 1 - v2.first_day) % 2 == 0)) {
            for (int j = 0; j < n; ++j) {
              got += tmp[j] == j + 1;
            }
            tmp.assign(n, 0);
          } else {
            for (int j = 0; j < w[day % m]; ++j) {
              ++tmp[j];
            }
          }
        }
        assert(got == v2.score);
      }
      ++count;
    }
  }
  assert((water_tank_first_arrivals({3, 1, 4, 1, 5}) == std::vector<L>{4, 5, 13, 14, 26}));
  assert((water_tank_first_arrivals(V(6, 1000000000)) ==
          std::vector<L>{1000000001, 2000000001, 3000000001LL, 4000000001LL, 5000000001LL,
                         6000000001LL}));
  assert((water_tank_first_arrivals(
              {748, 169, 586, 329, 972, 529, 432, 519, 408, 587, 138, 249, 656, 114, 632}) ==
          std::vector<L>{749, 918, 1921, 2250, 4861, 5390, 5822, 6428, 6836, 7796, 7934, 8294,
                         10109, 10223, 11373}));
  count += 3;
  assert(periodic_prefix_harvest({1, 2, 3}, {1, 3, 2, 3}, 4).score == 4);
  assert(periodic_prefix_harvest({6, 1, 2, 4, 1, 5}, {6, 6}, 3).score == 3);
  assert(periodic_prefix_harvest({0, 5, 0, 5, 0}, {5}, 1).score == 0);
  assert(periodic_prefix_harvest({1}, {1}, 1).score == 1);
  assert(periodic_prefix_harvest({1, 2, 3}, {1, 3, 2, 3}, 6).score == 5);
  count += 5;
  V big(100000, INT_MAX);
  auto v = contiguous_robot_budget(big, big, LLONG_MAX);
  assert(v.second - v.first == 65536);
  assert(periodic_prefix_harvest({1}, {1}, LLONG_MAX).score == LLONG_MAX / 2 + 1);
  count += 2;
  std::cout << count << " range edit 11 oracle comparisons passed\n";
}

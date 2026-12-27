#include "daily/algorithm/MinimumOwnerPartitionReward.hpp"
#include "daily/algorithm/IncomeConstrainedOffers.hpp"
#include "daily/algorithm/AlmostIncreasingRangeIndex.hpp"
#include "daily/algorithm/SingleAppointmentRestRelocation.hpp"
#include "daily/algorithm/RepairOutageOrderIndex.hpp"
#include "daily/algorithm/EndpointGapOverwriteMaximum.hpp"
#include "daily/algorithm/AdversarialIntervalExpansionStart.hpp"
#include "daily/algorithm/BudgetHorizontalTowerSlices.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <queue>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
static int owner(const V &a, const V &w, int l, int r) {
  assert(l < r);
  int p = l;
  for (int i = l + 1; i < r; ++i) {
    if (a[i] <= a[p]) {
      p = i;
    }
  }
  return w[p];
}
static int rest(V a) {
  std::sort(a.begin(), a.end());
  int previous = 0, m = 100000;
  for (int x : a) {
    m = std::min(m, x - previous - 1);
    previous = x;
  }
  return m;
}
static int longest(const V &a, int l, int r) {
  int best = 0;
  for (int s = 0; s < (1 << (r - l)); ++s) {
    V b;
    for (int i = l; i < r; ++i) {
      if (s >> (i - l) & 1) {
        b.push_back(a[i]);
      }
    }
    bool ok = true;
    for (int j = 2; j < (int)b.size(); ++j) {
      if (b[j - 2] >= b[j - 1] && b[j - 1] >= b[j]) {
        ok = false;
      }
    }
    if (ok) {
      best = std::max(best, (int)b.size());
    }
  }
  return best;
}
static int maxoverwrite(const V &a) {
  std::set<V> seen{a};
  std::queue<V> q;
  q.push(a);
  int best = 0;
  while (!q.empty()) {
    V v = q.front();
    q.pop();
    best = std::max(best, std::accumulate(v.begin(), v.end(), 0));
    for (int l = 0; l < (int)v.size(); ++l) {
      for (int r = l + 1; r < (int)v.size(); ++r) {
        V w = v;
        std::fill(w.begin() + l, w.begin() + r + 1, std::abs(v[l] - v[r]));
        if (seen.insert(w).second) {
          q.push(w);
        }
      }
    }
  }
  return best;
}
static int adverse(const V &a, int p) {
  int worst = 0;
  auto dfs = [&](auto &&self, int l, int r, int need) -> void {
    if (!l && r == (int)a.size()) {
      worst = std::max(worst, need);
      return;
    }
    if (l) {
      self(self, l - 1, r, std::max(need, a[l - 1] + r - l));
    }
    if (r < (int)a.size()) {
      self(self, l, r + 1, std::max(need, a[r] + r - l));
    }
  };
  dfs(dfs, p, p + 1, a[p]);
  return worst;
}
int main() {
  std::mt19937 rng(37189);
  int checks = 0;
  for (int t = 0; t < 650; ++t) {
    int n = rng() % 10;
    V a(n), w(n);
    for (int &i : a) {
      i = rng() % 4;
    }
    for (int &i : w) {
      i = (int)(rng() % 12) - 7;
    }
    int best = n ? -9999 : 0;
    for (int m = 0; m < (1 << std::max(0, n - 1)); ++m) {
      int l = 0, score = 0;
      for (int j = 1; j <= n; ++j) {
        if (j == n || (m >> (j - 1) & 1)) {
          score += owner(a, w, l, j);
          l = j;
        }
      }
      best = std::max(best, score);
    }
    auto q = minimum_owner_partition_reward(a, w);
    int from = 0, score = 0;
    for (int e : q.ends) {
      assert(from < e && e <= n);
      score += owner(a, w, from, e);
      from = e;
    }
    assert(from == n && score == best && q.score == best);
    ++checks;
  }
  for (int t = 0; t < 900; ++t) {
    int n = rng() % 10, in = rng() % 5;
    std::vector<std::pair<int, int>> a;
    for (int i = 0; i < n; ++i) {
      a.emplace_back(rng() % 11, t % 2 ? rng() % 7 : 2);
    }
    int reward = 0, cost = 0;
    for (int m = 0; m < (1 << n); ++m) {
      int s = 0, h = 0;
      bool ok = true;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          s += a[i].first;
          h += a[i].second;
          if (s > i * in) {
            ok = false;
          }
        }
      }
      if (ok && (h > reward || (h == reward && s < cost))) {
        reward = h;
        cost = s;
      }
    }
    auto q = income_constrained_offers(a, in);
    assert(q.reward == reward && q.spent == cost);
    ++checks;
  }
  assert(income_constrained_offers({{0, INT32_MAX}, {1, INT32_MAX}}, 1).reward == 2LL * INT32_MAX);
  for (int t = 0; t < 260; ++t) {
    int n = 1 + rng() % 9;
    V a(n);
    for (int &i : a) {
      i = rng() % 4;
    }
    AlmostIncreasingRangeIndex f(a);
    for (int step = 0; step < 6; ++step) {
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          assert(f.length(l, r) == longest(a, l, r));
          ++checks;
        }
      }
      int i = rng() % n;
      a[i] = rng() % 4;
      f.set(i, a[i]);
    }
  }
  for (int D = 1; D <= 10; ++D) {
    for (int mask = 1; mask < (1 << D); ++mask) {
      V v;
      for (int j = 0; j < D; ++j) {
        if (mask >> j & 1) {
          v.push_back(j + 1);
        }
      }
      int optimum = rest(v);
      for (int i = 0; i < (int)v.size(); ++i) {
        for (int day = 1; day <= D; ++day) {
          if (std::find(v.begin(), v.end(), day) != v.end()) {
            continue;
          }
          V b = v;
          b[i] = day;
          optimum = std::max(optimum, rest(b));
        }
      }
      auto q = single_appointment_rest_relocation(v, D);
      if (q.index >= 0) {
        assert(q.index < (int)v.size() && q.new_day >= 1 && q.new_day <= D &&
               std::find(v.begin(), v.end(), q.new_day) == v.end());
        v[q.index] = q.new_day;
      }
      assert(q.rest == optimum && q.rest == rest(v));
      ++checks;
    }
  }
  for (int t = 0; t < 240; ++t) {
    int n = 1 + rng() % 8, lo = rng() % 8, hi = rng() % 9;
    V a(n);
    RepairOutageOrderIndex q(n, lo, hi);
    for (int step = 0; step < 20; ++step) {
      int i = rng() % n, add = rng() % 13;
      if (step % 3) {
        a[i] += add;
        q.add(i, add);
      } else {
        q.set(i, add);
        a[i] = add;
      }
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          int x = 0;
          for (int j = 0; j < n; ++j) {
            if (j < l) {
              x += std::min(a[j], lo);
            }
            if (j >= r) {
              x += std::min(a[j], hi);
            }
          }
          assert(q.fulfilled(l, r) == x);
          ++checks;
        }
      }
    }
  }
  RepairOutageOrderIndex q(1, INT32_MAX, INT32_MAX);
  q.add(0, INT64_MAX);
  q.add(0, INT64_MAX);
  assert(q.fulfilled(1, 1) == INT32_MAX);
  for (int n = 0; n <= 5; ++n) {
    int count = 1;
    for (int i = 0; i < n; ++i) {
      count *= n < 5 ? 5 : 3;
    }
    for (int s = 0; s < count; ++s) {
      V a(n);
      int z = s;
      for (int &i : a) {
        i = z % (n < 5 ? 5 : 3);
        z /= n < 5 ? 5 : 3;
      }
      int ans = maxoverwrite(a);
      auto q = endpoint_gap_overwrite_maximum(a);
      for (auto [l, r] : q.operations) {
        assert(0 <= l && l + 1 < r && r <= n);
        std::fill(a.begin() + l, a.begin() + r, std::abs(a[l] - a[r - 1]));
      }
      assert(ans == q.score && ans == std::accumulate(a.begin(), a.end(), 0));
      ++checks;
    }
  }
  for (int t = 0; t < 610; ++t) {
    int n = 1 + rng() % 11;
    V a(n), cost(n);
    for (int &i : a) {
      i = rng() % 15;
    }
    for (int i = 0; i < n; ++i) {
      cost[i] = adverse(a, i);
    }
    auto p = adversarial_interval_expansion_start(a);
    assert(p.start >= 0 && p.start < n && cost[p.start] == p.initial &&
           p.initial == *std::min_element(cost.begin(), cost.end()));
    ++checks;
  }
  for (int t = 0; t < 690; ++t) {
    int n = 1 + rng() % 8, c = rng() % 16;
    V a(n);
    for (int &i : a) {
      i = (int)(rng() % 13) - 4;
    }
    auto [l, h] = std::minmax_element(a.begin(), a.end());
    int d = *h - *l;
    V f(d + 1, 1000);
    f[d] = 0;
    for (int k = d; k > 0; --k) {
      for (int j = 0; j < k; ++j) {
        int lost = 0;
        for (int x : a) {
          lost += std::min(x, *l + k) - std::min(x, *l + j);
        }
        if (lost <= c) {
          f[j] = std::min(f[j], 1 + f[k]);
        }
      }
    }
    auto p = budget_horizontal_tower_slices(a, c);
    assert((f[0] < 1000) == p.has_value());
    if (p) {
      assert(*p == f[0]);
    }
    ++checks;
  }
  assert(budget_horizontal_tower_slices({INT32_MIN, INT32_MAX}, 1) == 4294967295LL);
  assert(budget_horizontal_tower_slices({INT32_MIN, INT32_MAX, INT32_MAX}, INT64_MAX) == 1);
  std::cout << checks << " independent checks\n";
}

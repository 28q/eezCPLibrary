#include "daily/algorithm/MinimumGapCarryRaises.hpp"
#include "daily/algorithm/SharedIntervalActivation.hpp"
#include "daily/algorithm/RainDryLakeAssignment.hpp"
#include "daily/algorithm/FarthestSeatRoom.hpp"
#include "daily/algorithm/NeighborRatingRewards.hpp"
#include "daily/algorithm/FirstExactBloomGap.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static int quotas(int n, const std::vector<ActivationQuota> &a) {
  int best = n + 1;
  for (unsigned mask = 0; mask < (1u << n); ++mask) {
    bool ok = true;
    for (auto [l, r, k] : a) {
      int s = 0;
      for (int j = l; j < r; ++j) {
        s += (mask >> j) & 1;
      }
      ok &= s >= k;
    }
    if (ok) {
      best = std::min(best, std::popcount(mask));
    }
  }
  return best;
}
static bool dry(const V &a, int day = 0, unsigned mask = 0) {
  if (day == (int)a.size()) {
    return true;
  }
  if (a[day]) {
    unsigned b = 1u << a[day];
    return !(mask & b) && dry(a, day + 1, mask | b);
  }
  for (int i = 1; i <= 4; ++i) {
    if (dry(a, day + 1, mask & ~(1u << i))) {
      return true;
    }
  }
  return false;
}
static int reward(const V &a) {
  int n = (int)a.size(), best = n * (n + 1) / 2;
  V v;
  auto f = [&](auto &&self, int sum) -> void {
    if (sum > best) {
      return;
    }
    if ((int)v.size() == n) {
      best = sum;
      return;
    }
    int j = (int)v.size();
    for (int x = 1; x <= n; ++x) {
      if (!j || ((a[j] <= a[j - 1] || x > v.back()) && (a[j] >= a[j - 1] || x < v.back()))) {
        v.push_back(x);
        self(self, sum + x);
        v.pop_back();
      }
    }
  };
  f(f, 0);
  return best;
}
int main() {
  std::mt19937 g(8211223);
  int count = 0;
  for (int rep = 0; rep < 500; ++rep) {
    int n = g() % 10;
    V a(n), k(n ? n - 1 : 0);
    if (n) {
      a[0] = int(g() % 9) - 4;
    }
    for (int i = 1; i < n; ++i) {
      k[i - 1] = int(g() % 7) - 3;
      a[i] = a[i - 1] + k[i - 1] + int(g() % 7);
    }
    MinimumGapCarryRaises d(a, k);
    std::vector<L> v(a.begin(), a.end());
    for (int step = 0; step < 15; ++step) {
      if (n) {
        int i = g() % n, x = g() % 12;
        v[i] += x;
        for (int j = i + 1; j < n; ++j) {
          v[j] = std::max(v[j], v[j - 1] + k[j - 1]);
        }
        d.increment(i, x);
        for (int j = 0; j < n; ++j) {
          assert(d.at(j) == v[j]);
        }
      }
      int l = g() % (n + 1), r = g() % (n + 1);
      if (l > r) {
        std::swap(l, r);
      }
      assert(d.sum(l, r) == std::accumulate(v.begin() + l, v.begin() + r, L(0)));
      ++count;
    }
    std::vector<ActivationQuota> tasks;
    for (int step = 0; step < 6; ++step) {
      int l = g() % (n + 1), r = g() % (n + 1);
      if (l > r) {
        std::swap(l, r);
      }
      int w = g() % (r - l + 2);
      tasks.push_back({l, r, w});
      auto plan = shared_interval_activation(n, tasks);
      int best = quotas(n, tasks);
      assert(bool(plan) == (best <= n));
      if (plan) {
        assert((int)plan->size() == best && std::is_sorted(plan->begin(), plan->end()) &&
               std::adjacent_find(plan->begin(), plan->end()) == plan->end());
        for (auto [x, y, z] : tasks) {
          int s = 0;
          for (int j : *plan) {
            assert(j >= 0 && j < n);
            s += j >= x && j < y;
          }
          assert(s >= z);
        }
      }
      ++count;
    }
    V rain(n);
    for (int &x : rain) {
      x = g() % 5;
    }
    auto rd = rain_dry_lake_assignment(rain);
    assert(bool(rd) == dry(rain));
    if (rd) {
      std::set<int> full;
      for (int j = 0; j < n; ++j) {
        if (rain[j]) {
          assert((*rd)[j] == -1 && !full.count(rain[j]));
          full.insert(rain[j]);
        } else {
          full.erase((*rd)[j]);
        }
      }
    }
    ++count;
    FarthestSeatRoom room(n);
    std::set<int> occ;
    for (int step = 0; step < 25; ++step) {
      if (!occ.empty() && g() % 3 == 0) {
        auto it = occ.begin();
        std::advance(it, g() % occ.size());
        room.leave(*it);
        occ.erase(it);
      } else {
        int longest = -1, s = -1;
        for (int i = 0; i < n; ++i) {
          if (!occ.count(i)) {
            int near = n;
            for (int j : occ) {
              near = std::min(near, std::abs(j - i));
            }
            if (near > longest) {
              longest = near;
              s = i;
            }
          }
        }
        auto place = room.seat();
        assert(place.value_or(-1) == s);
        if (s >= 0) {
          occ.insert(s);
        }
      }
      assert(room.occupied() == V(occ.begin(), occ.end()));
      ++count;
    }
    int rn = g() % 7;
    V rate(rn);
    for (auto &x : rate) {
      x = g() % 4;
    }
    auto rewards = neighbor_rating_rewards(rate);
    assert(rewards.total == reward(rate) &&
           rewards.total == std::accumulate(rewards.amount.begin(), rewards.amount.end(), L(0)));
    for (int i = 0; i < rn; ++i) {
      assert(rewards.amount[i] >= 1);
      if (i && rate[i] != rate[i - 1]) {
        assert((rate[i] > rate[i - 1]) == (rewards.amount[i] > rewards.amount[i - 1]) &&
               rewards.amount[i] != rewards.amount[i - 1]);
      }
    }
    ++count;
    V ord(n);
    std::iota(ord.begin(), ord.end(), 0);
    std::shuffle(ord.begin(), ord.end(), g);
    for (int gap = 0; gap <= n; ++gap) {
      std::vector<bool> opened(n);
      int day = 0;
      std::vector<std::pair<int, int>> pairs;
      for (int j = 0; j < n && !day; ++j) {
        opened[ord[j]] = true;
        for (int l = 0; l + gap + 1 < n; ++l) {
          int r = l + gap + 1;
          if (opened[l] && opened[r] &&
              std::none_of(opened.begin() + l + 1, opened.begin() + r, [](bool v) { return v; })) {
            day = j + 1;
            pairs.emplace_back(l, r);
          }
        }
      }
      auto p = first_exact_bloom_gap(ord, gap);
      assert(bool(p) == (day > 0));
      if (p) {
        assert(p->day == day &&
               std::find(pairs.begin(), pairs.end(), std::pair(p->left, p->right)) != pairs.end());
      }
      ++count;
    }
  }
  assert(shared_interval_activation(7, {{1, 4, 2}, {2, 6, 3}, {5, 7, 2}})->size() == 4);
  assert(!rain_dry_lake_assignment({1, 2, 0, 1, 2}));
  assert(neighbor_rating_rewards({1, 2, 2}).total == 4);
  assert(!first_exact_bloom_gap({0, 1, 2}, 1));
  count += 4;
  MinimumGapCarryRaises d({0}, {});
  bool e = false;
  try {
    d.increment(0, LLONG_MAX);
  } catch (const std::overflow_error &) {
    e = true;
  }
  assert(e && d.at(0) == 0);
  ++count;
  std::cout << count << " range edit 12 oracle comparisons passed\n";
}

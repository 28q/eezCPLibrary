#include "daily/algorithm/LexicographicPrefixPurchase.hpp"
#include "daily/algorithm/StrictlySortedMultiples.hpp"
#include "daily/algorithm/SingleMealIntervalSchedule.hpp"
#include "daily/algorithm/BalancedBlockingCost.hpp"
#include "daily/algorithm/XorMembershipFlipIndex.hpp"
#include "daily/algorithm/FrontThreePairErasure.hpp"
#include "daily/algorithm/OrderedBookShelfHeight.hpp"
#include "daily/algorithm/LeafMaximumMergeProduct.hpp"
#include "daily/algorithm/FirstOpenStackBank.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint32_t;
using II = std::pair<int, int>;
static V purchase(const V &c, int k) {
  V v(c.size()), best = v;
  auto dfs = [&](auto &&self, int j, int left) -> void {
    if (j == (int)c.size()) {
      best = std::max(best, v);
      return;
    }
    for (int t = 0; t <= left / c[j]; ++t) {
      for (int i = 0; i <= j; ++i) {
        v[i] += t;
      }
      self(self, j + 1, left - t * c[j]);
      for (int i = 0; i <= j; ++i) {
        v[i] -= t;
      }
    }
  };
  dfs(dfs, 0, k);
  return best;
}
static int sorted_m(const V &a, int lim) {
  int best = lim;
  auto f = [&](auto &&self, int i, int prev, int spent) -> void {
    if (i == (int)a.size()) {
      best = std::min(best, spent);
      return;
    }
    for (int q = -(best - spent); q <= best - spent; ++q) {
      if (q * a[i] > prev) {
        self(self, i + 1, q * a[i], spent + std::abs(q));
      }
    }
  };
  f(f, 0, INT_MIN, 0);
  return best;
}
static int feed(int n, const std::vector<MealVisit> &v, int mask) {
  (void)n;
  int score = 0;
  for (auto [l, r, w] : v) {
    int taken = 0;
    for (int i = l; i < r; ++i) {
      taken += mask >> i & 1;
    }
    if (taken > 1) {
      return -1;
    }
    if (taken) {
      score += w;
    }
  }
  return score;
}
static int block(const V &a, const V &p, int m) {
  int cost = 0, s = 0, mx = 0;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (m >> i & 1) {
      cost += p[i];
      s = 0;
    } else {
      mx = std::max(mx, s += a[i]);
    }
  }
  return std::max(cost, mx);
}
static int frontthree(V a) {
  if (a.empty()) {
    return 0;
  }
  if (a.size() <= 2) {
    return *std::max_element(a.begin(), a.end());
  }
  int b = INT_MAX;
  for (int keep = 0; keep < 3; ++keep) {
    V x{a[keep]};
    x.insert(x.end(), a.begin() + 3, a.end());
    b = std::min(b, frontthree(x) + std::max(a[(keep + 1) % 3], a[(keep + 2) % 3]));
  }
  return b;
}
static std::optional<int> shelf(const std::vector<II> &a, const V &ends, int width) {
  int l = 0, cost = 0;
  for (int r : ends) {
    int w = 0, h = 0;
    assert(r > l && r <= (int)a.size());
    for (int i = l; i < r; ++i) {
      w += a[i].first;
      h = std::max(h, a[i].second);
    }
    if (w > width) {
      return std::nullopt;
    }
    cost += h;
    l = r;
  }
  assert(l == (int)a.size());
  return cost;
}
static int minproduct(const V &a, int l, int r) {
  if (r - l <= 1) {
    return 0;
  }
  int best = INT_MAX;
  for (int k = l + 1; k < r; ++k) {
    int x = *std::max_element(a.begin() + l, a.begin() + k),
        y = *std::max_element(a.begin() + k, a.begin() + r);
    best = std::min(best, x * y + minproduct(a, l, k) + minproduct(a, k, r));
  }
  return best;
}
int main() {
  int tests = 0;
  std::mt19937 g(270009);
  for (int n = 0; n <= 7; ++n) {
    for (int z = 0; z < 160; ++z) {
      V a(n), w(n), c(n), cheap(n);
      std::vector<U> val(n);
      std::vector<bool> grp(n);
      std::vector<II> books;
      std::vector<MealVisit> visits;
      for (int i = 0; i < n; ++i) {
        w[i] = (int)(g() % 6);
        c[i] = g() % 8;
        cheap[i] = 1 + g() % 6;
        a[i] = (int)(g() % 7) - 3;
        val[i] = g();
        grp[i] = g() & 1;
        books.emplace_back(1 + g() % 5, g() % 6);
        int l = g() % n, r = l + 1 + g() % (n - l);
        visits.push_back({l, r, (int)(g() % 10)});
      }
      int budget = g() % 11;
      auto px = lexicographic_prefix_purchase(cheap, budget);
      auto brute = purchase(cheap, budget);
      assert(V(px.begin(), px.end()) == brute);
      ++tests;
      auto sm = strictly_sorted_multiples(cheap);
      L cost = 0, prev = LLONG_MIN;
      for (int i = 0; i < n; ++i) {
        L x = sm.multiplier[i] * cheap[i];
        assert(prev < x);
        prev = x;
        cost += std::llabs(sm.multiplier[i]);
      }
      assert(cost == sm.steps);
      if (n <= 5) {
        assert(sorted_m(cheap, 30) == cost);
      }
      ++tests;
      int best = -1, fee = INT_MAX;
      for (int m = 0; m < 1 << n; ++m) {
        best = std::max(best, feed(n, visits, m));
        fee = std::min(fee, block(w, c, m));
      }
      auto meal = single_meal_interval_schedule(n, visits);
      int mask = 0;
      for (int i : meal.days) {
        mask |= 1 << i;
      }
      assert(meal.reward == best && feed(n, visits, mask) == best);
      ++tests;
      auto bg = balanced_blocking_cost(w, c);
      mask = 0;
      for (int i : bg.removed) {
        mask |= 1 << i;
      }
      assert(bg.limit == fee && block(w, c, mask) == fee);
      ++tests;
      XorMembershipFlipIndex groups(val, grp);
      for (int t = 0; t < 13; ++t) {
        int l = g() % (n + 1), r = g() % (n + 1);
        if (l > r) {
          std::swap(l, r);
        }
        groups.flip(l, r);
        for (int j = l; j < r; ++j) {
          grp[j] = !grp[j];
        }
        U sums[2]{};
        for (int i = 0; i < n; ++i) {
          sums[grp[i]] ^= val[i];
        }
        assert(groups.value(0) == sums[0] && groups.value(1) == sums[1]);
        ++tests;
      }
      assert(front_three_pair_erasure(a) == frontthree(a));
      ++tests;
      int width = 1 + g() % 8, cheapest = INT_MAX;
      for (int m = 0; m < 1 << n; ++m) {
        V ends;
        for (int i = 0; i < n; ++i) {
          if (i + 1 == n || (m >> i & 1)) {
            ends.push_back(i + 1);
          }
        }
        auto v = shelf(books, ends, width);
        if (v) {
          cheapest = std::min(cheapest, *v);
        }
      }
      auto bs = ordered_book_shelf_height(books, width);
      assert(bool(bs) == (cheapest != INT_MAX));
      if (bs) {
        assert(bs->height == cheapest && shelf(books, bs->ends, width) == cheapest);
      }
      ++tests;
      assert(leaf_maximum_merge_product(cheap) == minproduct(cheap, 0, n));
      ++tests;
    }
  }
  for (int t = 0; t < 100; ++t) {
    int cap = 1 + g() % 5;
    FirstOpenStackBank dp(cap);
    std::vector<V> stacks;
    for (int j = 0; j < 100; ++j) {
      int kind = g() % 4;
      if (kind < 2) {
        int x = (int)(g() % 17) - 8, slot = 0;
        while (slot < (int)stacks.size() && (int)stacks[slot].size() == cap) {
          ++slot;
        }
        if (slot == (int)stacks.size()) {
          stacks.emplace_back();
        }
        stacks[slot].push_back(x);
        dp.push(x);
      } else {
        int pos = (kind == 3 ? (int)(g() % (stacks.size() + 3)) - 1 : (int)stacks.size() - 1);
        if (kind == 2) {
          while (pos >= 0 && stacks[pos].empty()) {
            --pos;
          }
        }
        auto got = kind == 2 ? dp.pop() : dp.pop_at(pos);
        if (pos < 0 || pos >= (int)stacks.size() || stacks[pos].empty()) {
          assert(!got);
        } else {
          assert(got && *got == stacks[pos].back());
          stacks[pos].pop_back();
        }
      }
      ++tests;
    }
  }
  assert(lexicographic_prefix_purchase({1}, UINT64_MAX) ==
         std::vector<std::uint64_t>({UINT64_MAX}));
  assert(leaf_maximum_merge_product({INT_MAX, INT_MAX}) == L(INT_MAX) * INT_MAX);
  bool overflow = false;
  try {
    (void)leaf_maximum_merge_product(V(4, INT_MAX));
  } catch (const std::overflow_error &) {
    overflow = true;
  }
  assert(overflow);
  std::cout << tests << " range edit 09 comparisons passed\n";
}

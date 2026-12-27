#include "daily/algorithm/IntervalMedianLattice.hpp"
#include "daily/algorithm/PrefixTwoDrawMaximum.hpp"
#include "daily/algorithm/RemainingRankPurchaseCost.hpp"
#include "daily/algorithm/SumLayeredTripleRank.hpp"
#include "daily/algorithm/DoubleAndUnitDistance.hpp"
#include "daily/algorithm/ReflectingDieFirstArrival.hpp"
#include "daily/algorithm/LeftFoldBooleanAssignments.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <queue>
#include <set>
#include <tuple>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using P = std::pair<int, int>;
using A = std::array<int, 3>;
using B = BooleanFoldOp;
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
  std::mt19937 g(381239);
  int checks = 0, samples = 0;
  for (int t = 0; t < 1000; ++t) {
    int n = 1 + g() % 7;
    V v(n);
    std::vector<P> a(n);
    for (auto &[u, w] : a) {
      u = int(g() % 7) - 3;
      w = u + g() % 4;
    }
    std::set<int> S;
    auto go = [&](auto &&self, int i) -> void {
      if (i == n) {
        V p = v;
        std::sort(p.begin(), p.end());
        S.insert(p[(n - 1) / 2] + p[n / 2]);
        return;
      }
      for (int x = a[i].first; x <= a[i].second; ++x) {
        v[i] = x;
        self(self, i + 1);
      }
    };
    go(go, 0);
    auto q = interval_median_lattice(a);
    assert(q.first2 == *S.begin() && q.last2 == *S.rbegin() && q.count == I(S.size()));
    for (I j = q.first2; j <= q.last2; j += q.step2) {
      assert(S.count(int(j)));
    }
    ++checks;
  }
  for (int t = 0; t < 700; ++t) {
    int n = g() % 20;
    V a(n);
    for (int &v : a) {
      v = int(g() % 23) - 11;
    }
    auto q = prefix_two_draw_maximum(a);
    for (int k = 1; k <= n; ++k) {
      I total = 0;
      for (int x = 0; x < k; ++x) {
        for (int y = 0; y < k; ++y) {
          total += std::max(a[x], a[y]);
        }
      }
      I z = (total % M + M) % M * pw(I(k) * k, M - 2) % M;
      assert(q[k - 1] == z);
      ++checks;
    }
  }
  for (int t = 0; t < 630; ++t) {
    int n = g() % 8;
    V a(n), c(n), md;
    int goal = 0;
    for (int i = 0; i < n; ++i) {
      a[i] = g() % 11;
      c[i] = g() % 12;
      if (g() % 2) {
        goal |= 1 << i;
        md.push_back(i);
      }
    }
    I best = std::numeric_limits<I>::max();
    auto go = [&](auto &&self, int mask, I cost) -> void {
      if ((mask & goal) == goal) {
        best = std::min(best, cost);
        return;
      }
      int r = 0;
      for (int i = 0; i < n; ++i) {
        if (!(mask >> i & 1)) {
          self(self, mask | (1 << i), cost + a[i] + c[r]);
          ++r;
        }
      }
    };
    go(go, 0, 0);
    assert(best == remaining_rank_purchase_cost(a, c, md));
    ++checks;
  }
  for (int a = 1; a <= 8; ++a) {
    for (int b = 1; b <= 7; ++b) {
      for (int c = 1; c <= 9; ++c) {
        SumLayeredTripleRank idx(a, b, c);
        std::vector<A> v;
        for (int x = 1; x <= a; ++x) {
          for (int y = 1; y <= b; ++y) {
            for (int z = 1; z <= c; ++z) {
              v.push_back({x, y, z});
            }
          }
        }
        std::sort(v.begin(), v.end(), [](A x, A y) {
          int u = x[0] + x[1] + x[2], w = y[0] + y[1] + y[2];
          return u == w ? x < y : u < w;
        });
        for (int k = 1; k <= int(v.size()); ++k) {
          assert(idx.unrank(k) == v[k - 1] && idx.rank(v[k - 1]) == k);
          ++checks;
        }
      }
    }
  }
  {
    SumLayeredTripleRank big(1000000, 1000000, 1000000);
    assert((big.unrank(1000000000000000000LL) == A{1000000, 1000000, 1000000}));
  }
  for (int x = 0; x <= 60; ++x) {
    V dist(251, -1);
    std::queue<int> q;
    q.push(x);
    dist[x] = 0;
    while (!q.empty()) {
      int y = q.front();
      q.pop();
      for (int z : {y - 1, y + 1, 2 * y}) {
        if (z >= 0 && z <= 250 && dist[z] < 0) {
          dist[z] = dist[y] + 1;
          q.push(z);
        }
      }
    }
    for (int y = 0; y <= 110; ++y) {
      assert(double_and_unit_distance(x, y) == dist[y]);
      ++checks;
    }
  }
  for (int n = 1; n <= 9; ++n) {
    for (int m = 1; m <= n; ++m) {
      int k = 7;
      std::vector<I> v(n);
      v[0] = 1;
      auto q = reflecting_die_first_arrival(n, m, k);
      I den = 1;
      for (int t = 1; t <= k; ++t) {
        std::vector<I> w(n + 1);
        for (int i = 0; i < n; ++i) {
          for (int s = 1; s <= m; ++s) {
            int j = i + s;
            if (j > n) {
              j = 2 * n - j;
            }
            w[j] += v[i];
          }
        }
        den = den * m % M;
        assert(q[t] == w.back() % M * pw(den, M - 2) % M);
        w.pop_back();
        v.swap(w);
        ++checks;
      }
    }
  }
  for (int n = 0; n <= 9; ++n) {
    for (int s = 0; s < (1 << n); ++s) {
      std::vector<B> ops;
      for (int i = 0; i < n; ++i) {
        ops.push_back(s >> i & 1 ? B::And : B::Or);
      }
      std::array<std::uint64_t, 2> cnt{};
      for (int i = 0; i < (2 << n); ++i) {
        bool w = i & 1;
        for (int j = 0; j < n; ++j) {
          bool b = (i >> (j + 1)) & 1;
          w = ops[j] == B::And ? (w && b) : (w || b);
        }
        ++cnt[w];
      }
      assert(cnt == left_fold_boolean_assignments(ops));
      ++checks;
    }
  }
  assert(interval_median_lattice({{1, 2}, {2, 3}}).count == 3);
  ++samples;
  assert(interval_median_lattice({{100, 100}, {10, 10000}, {1, 1000000000}}).count == 9991);
  ++samples;
  assert((prefix_two_draw_maximum({5, 7, 5}) == V{5, 499122183, 443664163}));
  ++samples;
  assert((prefix_two_draw_maximum({22, 75, 26, 45, 72, 81, 47}) ==
          V{22, 249561150, 110916092, 873463862, 279508479, 360477194, 529680742}));
  ++samples;
  assert(remaining_rank_purchase_cost({3, 1, 4, 1, 5}, {9, 2, 6, 5, 3}, {2, 4}) == 17LL);
  ++samples;
  assert(remaining_rank_purchase_cost(
             {29, 27, 79, 27, 30, 4, 93, 89, 44, 88, 70, 75, 96, 3, 78, 39, 97, 12, 53, 62},
             {32, 38, 84, 49, 93, 53, 26, 13, 25, 2, 76, 32, 42, 34, 18, 77, 14, 67, 88, 12},
             {0, 2, 3, 4, 7, 13, 15, 19}) == 533LL);
  ++samples;
  assert((SumLayeredTripleRank(2, 2, 2).unrank(5LL) == A{1, 2, 2}));
  ++samples;
  assert((SumLayeredTripleRank(1000000, 1000000, 1000000).unrank(1000000000000000000LL) ==
          A{1000000, 1000000, 1000000}));
  ++samples;
  assert((SumLayeredTripleRank(9, 9, 9).unrank(47LL) == A{3, 1, 4}));
  ++samples;
  assert(double_and_unit_distance(3LL, 9LL) == 3LL);
  ++samples;
  assert(double_and_unit_distance(7LL, 11LL) == 3LL);
  ++samples;
  assert(double_and_unit_distance(1000000000000000000LL, 1000000000000000000LL) == 0LL);
  ++samples;
  {
    auto q = reflecting_die_first_arrival(2, 2, 1);
    I z = 0;
    for (int v : q) {
      z = (z + v) % M;
    }
    assert(z == 499122177);
  }
  ++samples;
  {
    auto q = reflecting_die_first_arrival(10, 5, 6);
    I z = 0;
    for (int v : q) {
      z = (z + v) % M;
    }
    assert(z == 184124175);
  }
  ++samples;
  {
    auto q = reflecting_die_first_arrival(100, 1, 99);
    I z = 0;
    for (int v : q) {
      z = (z + v) % M;
    }
    assert(z == 0);
  }
  ++samples;
  assert(left_fold_boolean_assignments({B::And, B::Or})[1] == 5ULL);
  ++samples;
  assert(left_fold_boolean_assignments({B::Or, B::Or, B::Or, B::Or, B::Or})[1] == 63ULL);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

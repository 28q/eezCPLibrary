#include "daily/algorithm/AllIntervalsSingletonRepairs.hpp"
#include "daily/algorithm/ChargedNeighborPainting.hpp"
#include "daily/algorithm/PeriodicRankErasureSurvivor.hpp"
#include "daily/algorithm/FlattenedSubarraySumRows.hpp"
#include "daily/algorithm/UnitStepSubarraySumBands.hpp"
#include "daily/algorithm/DecliningTrackRewardIndex.hpp"
#include "daily/algorithm/PrefixMaximumAgreementTotal.hpp"
#include <array>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint64_t;
static bool good(const V &a) {
  for (int l = 0; l < (int)a.size(); ++l) {
    std::map<int, int> ct;
    for (int r = l; r < (int)a.size(); ++r) {
      ++ct[a[r]];
      if (std::none_of(ct.begin(), ct.end(), [](const auto &e) { return e.second == 1; })) {
        return false;
      }
    }
  }
  return true;
}
static int paint_brute(V a) {
  int n = a.size(), best = n;
  auto rec = [&](auto &&self, int mask, int cost) -> void {
    if (cost >= best) {
      return;
    }
    if (mask == (1 << n) - 1) {
      best = cost;
      return;
    }
    for (int x = 0; x < n; ++x) {
      if (!(mask >> x & 1)) {
        for (int y : {x - 1, x + 1}) {
          if (0 <= y && y < n && (mask >> y & 1) && a[y]) {
            --a[y];
            self(self, mask | (1 << x), cost);
            ++a[y];
          }
        }
        self(self, mask | (1 << x), cost + 1);
      }
    }
  };
  rec(rec, 0, 0);
  return best;
}
static std::set<L> sums(const V &a) {
  std::set<L> out{0};
  for (int i = 0; i < (int)a.size(); ++i) {
    L s = 0;
    for (int j = i; j < (int)a.size(); ++j) {
      s += a[j];
      out.insert(s);
    }
  }
  return out;
}
static std::set<L> expand(const V &a) {
  std::set<L> out;
  auto bands = unit_step_subarray_sum_bands(a);
  assert(bands.size() <= 2);
  for (auto [l, r] : bands) {
    assert(l <= r);
    for (L x = l; x <= r; ++x) {
      assert(out.insert(x).second);
    }
  }
  return out;
}
static int match(const V &a, const V &b, int l, int r) {
  int best = -1;
  auto rec = [&](auto &&self, int i, int mx, int count) -> void {
    if (i == r) {
      best = std::max(best, count);
      return;
    }
    int m = *std::max_element(a.begin() + l, a.begin() + i + 1);
    for (int x = -2; x <= 2; ++x) {
      if (std::max(mx, x) == m) {
        self(self, i + 1, m, count + (x == b.at(i)));
      }
    }
  };
  rec(rec, l, INT_MIN, 0);
  return best;
}
int main() {
  std::mt19937 rng(121910);
  long long checks = 0;
  for (int t = 0; t < 820; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = rng() % 4;
    }
    auto v = all_intervals_singleton_repairs(a);
    V f = a;
    for (int x : v) {
      f.at(x) = 10 + x;
    }
    assert(good(f));
    int best = n;
    for (int m = 0; m < (1 << n); ++m) {
      V b = a;
      int used = 0;
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          b[i] = 10 + i;
          ++used;
        }
      }
      if (used < best && good(b)) {
        best = used;
      }
    }
    assert((int)v.size() == best);
    ++checks;
  }
  for (int t = 0; t < 530; ++t) {
    int n = rng() % 7;
    V a(n);
    for (auto &x : a) {
      x = rng() % 4;
    }
    auto q = charged_neighbor_painting(a);
    assert((int)q.seeds.size() == paint_brute(a));
    V covered(n);
    for (int x : q.seeds) {
      assert(!covered.at(x)++);
    }
    for (auto [s, d] : q.spread) {
      assert((s + 1 == d || d + 1 == s) && covered.at(s) && !covered.at(d) && a.at(s) > 0);
      --a[s];
      covered[d] = 1;
    }
    assert(std::all_of(covered.begin(), covered.end(), [](int x) { return x == 1; }));
    ++checks;
  }
  for (int n = 0; n < 42; ++n) {
    for (int d = 1; d <= n + 2; ++d) {
      V a(n);
      std::iota(a.begin(), a.end(), 0);
      for (int rounds = 0; rounds <= 8; ++rounds) {
        for (int k = 0; k <= n; ++k) {
          auto got = periodic_rank_erasure_survivor(n, d, rounds, k);
          if (k < (int)a.size()) {
            assert(got == static_cast<U>(a[k]));
          } else {
            assert(!got);
          }
          ++checks;
        }
        V b;
        for (int i = 0; i < (int)a.size(); ++i) {
          if ((i + 1) % d) {
            b.push_back(a[i]);
          }
        }
        a = b;
      }
    }
  }
  for (int t = 0; t < 500; ++t) {
    int n = rng() % 9;
    V a(n);
    for (int &x : a) {
      x = (int)(rng() % 17) - 8;
    }
    FlattenedSubarraySumRows z(a);
    std::vector<L> p{0};
    for (int l = 0; l < n; ++l) {
      L sum = 0;
      for (int r = l; r < n; ++r) {
        sum += a[r];
        p.push_back(p.back() + sum);
      }
    }
    assert(z.size() == (L)p.size() - 1);
    for (int l = 0; l < (int)p.size(); ++l) {
      for (int r = l; r < (int)p.size(); ++r) {
        assert(z.sum(l, r) == p[r] - p[l]);
        ++checks;
      }
    }
    for (int &x : a) {
      x = rng() % 2 ? 1 : -1;
    }
    if (n) {
      a[rng() % n] = (int)(rng() % 21) - 10;
    }
    assert(expand(a) == sums(a));
    ++checks;
    for (int &x : a) {
      x = 1 + rng() % 7;
    }
    DecliningTrackRewardIndex idx(a);
    for (int l = 0; l < n; ++l) {
      for (int u = -3; u <= 20; ++u) {
        int where = -1;
        L score = LLONG_MIN, s = 0, d = 0, g = 0;
        for (int r = l; r < n; ++r) {
          for (int j = 0; j < a[r]; ++j) {
            g += u - s++;
          }
          if (g > score) {
            score = g;
            where = r;
            d = s;
          }
        }
        const auto q = idx.finish(l, u);
        assert(q.first == where && q.second == d);
        ++checks;
      }
    }
    if (n <= 5) {
      V b(n);
      for (int i = 0; i < n; ++i) {
        a[i] = (int)(rng() % 5) - 2;
        b[i] = (int)(rng() % 5) - 2;
      }
      int total = 0;
      for (int l = 0; l < n; ++l) {
        for (int r = l + 1; r <= n; ++r) {
          total += match(a, b, l, r);
        }
      }
      auto got = prefix_maximum_agreement_total(a, b);
      assert(got.total == total &&
             std::accumulate(got.contribution.begin(), got.contribution.end(), L(0)) == total);
      ++checks;
    }
  }
  assert(periodic_rank_erasure_survivor(UINT64_MAX, UINT64_MAX, UINT64_MAX, UINT64_MAX - 2) ==
         UINT64_MAX - 2);
  assert(!periodic_rank_erasure_survivor(UINT64_MAX, 2, UINT64_MAX, 1));
  bool over = false;
  try {
    FlattenedSubarraySumRows bad(V(10000, INT_MAX));
  } catch (const std::overflow_error &) {
    over = true;
  }
  assert(over);
  // Official CF1969E, CF1849D, CF2169D2 and CF2137F fixtures; adapters use zero-based positions.
  for (const auto &[v, k] : std::vector<std::pair<V, int>>{
           {{2, 1, 2}, 0}, {{4, 4, 4, 4}, 2}, {{3, 1, 2, 1, 2}, 1}, {{1, 3, 2, 1, 2}, 0}}) {
    assert((int)all_intervals_singleton_repairs(v).size() == k);
    ++checks;
  }
  for (const auto &[v, k] : std::vector<std::pair<V, int>>{
           {{0, 2, 0}, 1}, {{0, 0, 1, 1}, 2}, {{0, 1, 0, 0, 1, 0, 2}, 4}}) {
    assert((int)charged_neighbor_painting(v).seeds.size() == k);
    ++checks;
  }
  for (auto [r, d, k, v] :
       std::vector<std::array<U, 4>>{{2, 3, 5, 10},
                                     {2, 5, 1, 1},
                                     {20, 2, 1000000000000, 0},
                                     {175, 10, 28, 2339030304},
                                     {1000000000, 998244353, 1999999999, 4672518823},
                                     {1, 1, 1, 0}}) {
    auto z = periodic_rank_erasure_survivor(1000000000000, d, r, k - 1);
    assert(z ? *z + 1 == v : v == 0);
    ++checks;
  }
  std::vector<V> as{{5, 3, 1}, {1, 2, 3, 4, 5},    {7, 1, 12, 10, 5, 8},
                    {1},       {5, 1, 2, 6, 3, 4}, {2, 2}};
  std::vector<V> bs{{4, 2, 1}, {1, 2, 3, 4, 5},    {9, 2, 4, 3, 6, 5},
                    {2},       {3, 1, 6, 5, 2, 4}, {1, 1}};
  V ans{5, 35, 26, 0, 24, 1};
  for (int j = 0; j < 6; ++j) {
    assert(prefix_maximum_agreement_total(as[j], bs[j]).total == ans[j]);
    ++checks;
  }
  std::cout << checks << " independent checks passed\n";
}

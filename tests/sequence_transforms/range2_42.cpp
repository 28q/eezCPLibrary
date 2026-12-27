#include "daily/algorithm/ThirdPrefixPointIndex.hpp"
#include "daily/algorithm/AddMultiplyFoldCounts.hpp"
#include "daily/algorithm/MovingIntervalWeightSweep.hpp"
#include "daily/algorithm/TouchingSiteReaches.hpp"
#include "daily/algorithm/UnequalInjectionPairs.hpp"
#include "daily/algorithm/WeightedDrawDistinctTypes.hpp"
#include "daily/algorithm/DistanceBandedPointPairScore.hpp"
#include <cassert>
#include <random>
#include <iostream>
#include <numeric>
#include <tuple>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using A = std::array<int, 3>;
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
  std::mt19937 g(421455);
  int checks = 0, samples = 0;
  for (int t = 0; t < 620; ++t) {
    int n = 1 + g() % 17;
    V a(n);
    for (int &v : a) {
      v = int(g() % 100) - 50;
    }
    ThirdPrefixPointIndex f(a);
    for (int j = 0; j < 21; ++j) {
      int i = g() % n;
      a[i] = int(g() % (2 * M)) - int(M);
      f.set(i, a[i]);
      std::array<int, 3> x{};
      assert(f.prefix(0) == x);
      for (int r = 0; r < n; ++r) {
        x[0] = int((I(x[0]) + a[r] + M) % M);
        x[1] = (x[1] + x[0]) % M;
        x[2] = (x[2] + x[1]) % M;
        assert(x == f.prefix(r + 1));
        ++checks;
      }
    }
  }
  for (int t = 0; t < 1000; ++t) {
    int n = 1 + g() % 11, m = 1 + g() % 14, mod = 1 + g() % 99;
    V a(n), v(m);
    for (int &x : a) {
      x = int(g() % 41) - 20;
    }
    for (int s = 0; s < (1 << (n - 1)); ++s) {
      I x = a[0];
      for (int j = 1; j < n; ++j) {
        x = (s >> (j - 1) & 1) ? (x * a[j]) % m : (x + a[j]) % m;
      }
      int r = int((x % m + m) % m);
      v[r] = (v[r] + 1) % mod;
    }
    assert(add_multiply_fold_counts(a, m, mod) == v);
    ++checks;
  }
  for (int t = 0; t < 700; ++t) {
    int n = 1 + g() % 8, w = g() % 9;
    std::vector<A> a(n);
    for (auto &[z, x, v] : a) {
      z = g() % 10;
      x = int(g() % 17) - 8;
      v = int(g() % 9) - 4;
    }
    std::vector<P> times{{0, 1}};
    for (auto [z, x, v] : a) {
      for (auto [u, y, b] : a) {
        (void)z;
        (void)u;
        if (b == v) {
          continue;
        }
        for (int delta : {-w, 0, w}) {
          int numer = delta + x - y, den = b - v;
          if (den < 0) {
            den = -den;
            numer = -numer;
          }
          if (numer >= 0) {
            times.emplace_back(numer, den);
          }
        }
      }
    }
    int best = 0;
    auto score = [&](I p, I d, int i) {
      I left = a[i][1] * d + a[i][2] * p;
      int z = 0;
      for (auto [wgt, x, v] : a) {
        if (left <= x * d + v * p && x * d + v * p <= left + w * d) {
          z += wgt;
        }
      }
      return z;
    };
    for (auto [p, d] : times) {
      for (int i = 0; i < n; ++i) {
        best = std::max(best, score(p, d, i));
      }
    }
    auto q = moving_interval_weight_sweep(a, w);
    assert(q.weight == best && q.den > 0 && q.num >= 0 && score(q.num, q.den, q.anchor) == best);
    ++checks;
  }
  for (int t = 0; t < 770; ++t) {
    int n = g() % 28, x = -10;
    std::vector<A> a(n);
    for (auto &v : a) {
      x += g() % 4;
      v = {x, int(g() % 7), int(g() % 7)};
    }
    V cnt(n);
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        cnt[i] += a[i][0] - a[j][0] == a[j][2] + a[i][1];
      }
    }
    auto q = touching_site_reaches(a);
    assert(q.ending == cnt && q.total == std::accumulate(cnt.begin(), cnt.end(), 0));
    ++checks;
  }
  for (int m = 0; m <= 6; ++m) {
    for (int n = 0; n <= m; ++n) {
      std::vector<V> set;
      V v;
      auto gen = [&](auto &&self, int mask) -> void {
        if (int(v.size()) == n) {
          set.push_back(v);
          return;
        }
        for (int j = 0; j < m; ++j) {
          if (!(mask >> j & 1)) {
            v.push_back(j);
            self(self, mask | 1 << j);
            v.pop_back();
          }
        }
      };
      gen(gen, 0);
      int pairs = 0;
      for (auto &a : set) {
        for (auto &b : set) {
          bool ok = true;
          for (int j = 0; j < n; ++j) {
            if (a[j] == b[j]) {
              ok = false;
            }
          }
          pairs += ok;
        }
      }
      assert(unequal_injection_pairs(n, m) == pairs);
      ++checks;
    }
  }
  for (int t = 0; t < 420; ++t) {
    int n = 1 + g() % 4, k = g() % 7, cap = g() % (1 + std::min(n, k));
    V a(n);
    for (int &x : a) {
      x = g() % 5;
    }
    a[0]++;
    int sum = std::accumulate(a.begin(), a.end(), 0);
    V cnt(cap + 1);
    auto go = [&](auto &&self, int d, int mask, I w) -> void {
      if (d == k) {
        int p = std::popcount(unsigned(mask));
        if (p <= cap) {
          cnt[p] = int((cnt[p] + w) % M);
        }
        return;
      }
      for (int i = 0; i < n; ++i) {
        self(self, d + 1, mask | 1 << i, w * a[i] % M);
      }
    };
    go(go, 0, 0, 1);
    I inv = pw(pw(sum, k), M - 2);
    for (int &z : cnt) {
      z = int(z * inv % M);
    }
    assert(weighted_draw_distinct_types(a, k, cap) == cnt);
    ++checks;
  }
  for (int t = 0; t < 1300; ++t) {
    int n = g() % 28, x = -8, L = g() % 12, R = L + g() % 10;
    std::vector<P> a(n);
    for (auto &q : a) {
      x += g() % 5;
      q = {x, int(g() % 25) - 12};
    }
    std::optional<std::tuple<I, int, int>> best;
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        I d = I(a[j].first) - a[i].first;
        if (L <= d && d <= R) {
          auto z = std::tuple{-(I(a[i].second) + a[j].second + d), i, j};
          if (!best || z < *best) {
            best = z;
          }
        }
      }
    }
    auto q = distance_banded_point_pair_score(a, L, R);
    assert(bool(q) == bool(best));
    if (q) {
      assert((std::tuple{-q->score, q->i, q->j} == *best));
    }
    ++checks;
  }
  {
    ThirdPrefixPointIndex f({1, 2, 3});
    assert(f.prefix(3)[2] == 15);
    f.set(1, 0);
    assert(f.prefix(3)[2] == 9);
  }
  ++samples;
  {
    ThirdPrefixPointIndex f({998244353, 998244353});
    assert(f.prefix(1)[2] == 0);
  }
  ++samples;
  assert((add_multiply_fold_counts({2, 7, 6}, 10) == V{1, 0, 0, 0, 2, 1, 0, 0, 0, 0}));
  ++samples;
  assert((add_multiply_fold_counts({0, 1, 2, 3, 4}, 10) == V{6, 0, 1, 1, 4, 0, 1, 1, 0, 2}));
  ++samples;
  assert(moving_interval_weight_sweep({{100, 0, 100}, {1, 10, 30}, {10, 20, 10}}, 10).weight ==
         111);
  ++samples;
  assert(moving_interval_weight_sweep({{100, 100, 100}, {1, 10, 30}, {10, 20, 10}}, 10).weight ==
         100);
  ++samples;
  assert(moving_interval_weight_sweep({{1000, 100, 10}, {100, 99, 1}, {10, 0, 100}, {1, 1, 1}}, 10)
             .weight == 1110);
  ++samples;
  {
    V a{2, 3, 3, 1, 3, 1};
    std::vector<A> z;
    for (int i = 0; i < int(a.size()); ++i) {
      z.push_back({i, a[i], a[i]});
    }
    assert(touching_site_reaches(z).total == 3);
  }
  ++samples;
  {
    V a{5, 2, 4, 2, 8, 8};
    std::vector<A> z;
    for (int i = 0; i < int(a.size()); ++i) {
      z.push_back({i, a[i], a[i]});
    }
    assert(touching_site_reaches(z).total == 0);
  }
  ++samples;
  {
    V a{3, 1, 4, 1, 5, 9, 2, 6, 5, 3, 5, 8, 9, 7, 9, 3,
        2, 3, 8, 4, 6, 2, 6, 4, 3, 3, 8, 3, 2, 7, 9, 5};
    std::vector<A> z;
    for (int i = 0; i < int(a.size()); ++i) {
      z.push_back({i, a[i], a[i]});
    }
    assert(touching_site_reaches(z).total == 22);
  }
  ++samples;
  assert(unequal_injection_pairs(2, 2) == 2);
  ++samples;
  assert(unequal_injection_pairs(2, 3) == 18);
  ++samples;
  assert(unequal_injection_pairs(141421, 356237) == 881613484);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

#include "daily/algorithm/BatchedQuarterReductionRounds.hpp"
#include "daily/algorithm/TwoGlobalHoleReplacements.hpp"
#include "daily/algorithm/NearbyPickupOrFabrication.hpp"
#include "daily/algorithm/ValueWindowPresenceCounts.hpp"
#include "daily/algorithm/WidestWeakRiseWitness.hpp"
#include "daily/algorithm/RatioBoundedPairXor.hpp"
#include "daily/algorithm/FatigueLimitedParallelWork.hpp"
#include <cassert>
#include <functional>
#include <iostream>
#include <map>
#include <numeric>
#include <queue>
#include <random>
#include <set>
#include <tuple>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
int main() {
  int checks = 0, official = 0;
  std::mt19937 g(60787);
  for (int low = 1; low <= 24; ++low) {
    for (int n = 2; n <= 5; ++n) {
      V a;
      for (int j = 0; j < n; ++j) {
        a.push_back(low + j);
      }
      std::map<V, int> memo;
      std::function<int(V)> rec = [&](V z) {
        if (z.back() == 0) {
          return 0;
        }
        if (auto it = memo.find(z); it != memo.end()) {
          return it->second;
        }
        int ans = 1000;
        for (int i = 0; i < n; ++i) {
          for (int j = i + 1; j < n; ++j) {
            if (!z[i] && !z[j]) {
              continue;
            }
            auto q = z;
            q[i] /= 4;
            q[j] /= 4;
            std::sort(q.begin(), q.end());
            ans = std::min(ans, 1 + rec(q));
          }
        }
        return memo[z] = ans;
      };
      assert(batched_quarter_reduction_rounds({{unsigned(low), unsigned(low + n - 1)}})[0] ==
             unsigned(rec(a)));
      ++checks;
    }
  }
  for (int it = 0; it < 750; ++it) {
    int n = g() % 8;
    V a(n);
    for (auto &x : a) {
      x = g() % 2 ? -1 : int(1 + g() % 7);
    }
    int ans = 100;
    auto eval = [](const V &z) {
      int m = 0;
      for (int i = 1; i < int(z.size()); ++i) {
        m = std::max(m, std::abs(z[i] - z[i - 1]));
      }
      return m;
    };
    for (int x = 1; x <= 7; ++x) {
      for (int y = x; y <= 7; ++y) {
        V b = a;
        std::function<void(int)> rec = [&](int i) {
          if (i == n) {
            ans = std::min(ans, eval(b));
            return;
          }
          if (a[i] != -1) {
            rec(i + 1);
            return;
          }
          b[i] = x;
          rec(i + 1);
          b[i] = y;
          rec(i + 1);
        };
        rec(0);
      }
    }
    auto f = two_global_hole_replacements(a);
    assert(f.difference == ans && eval(f.values) == ans);
    for (int i = 0; i < n; ++i) {
      assert(a[i] == -1 ? (f.values[i] == f.low || f.values[i] == f.high) : a[i] == f.values[i]);
    }
    ++checks;
  }
  for (int it = 0; it < 310; ++it) {
    int n = 1 + g() % 6, k = g() % 5, c = g() % 4;
    V a(n);
    int mask = 0;
    for (int i = 0; i < n; ++i) {
      a[i] = g() % 2;
      mask += a[i] << i;
    }
    int ans = 100;
    for (int pivot = 0; pivot < n; ++pivot) {
      using S = std::tuple<int, int, int>;
      std::queue<S> q;
      std::map<S, int> dist;
      S init{mask & ~(1 << pivot), a[pivot], 0};
      dist[init] = 0;
      q.push(init);
      while (!q.empty()) {
        auto s = q.front();
        q.pop();
        auto [m, got, used] = s;
        int dd = dist[s];
        if (got >= k) {
          ans = std::min(ans, dd);
          break;
        }
        auto put = [&](int bits, int get, int u) {
          S t{bits, get, u};
          if (dist.emplace(t, dd + 1).second) {
            q.push(t);
          }
        };
        for (int j = 0; j < n; ++j) {
          if (j != pivot && used < c && !(m >> j & 1)) {
            put(m | (1 << j), got, used + 1);
          }
          for (int dif : {-1, 1}) {
            int t = j + dif;
            if (t >= 0 && t < n && (m >> j & 1) && !(m >> t & 1)) {
              int next = m ^ (1 << j);
              if (t == pivot) {
                put(next, got + 1, used);
              } else {
                put(next | (1 << t), got, used);
              }
            }
          }
        }
      }
    }
    auto r = nearby_pickup_or_fabrication(a, k, c);
    assert((r ? r->moves : 100) == ans);
    ++checks;
  }
  for (int it = 0; it < 1300; ++it) {
    int n = 1 + g() % 20, k = 1 + g() % n;
    V a(n);
    std::vector<std::uint32_t> b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = int(g() % 11) - 5;
      b[i] = g() % 35;
    }
    std::map<int, int> want;
    for (int l = 0; l + k <= n; ++l) {
      std::set<int> distinct(a.begin() + l, a.begin() + l + k);
      for (int v : distinct) {
        ++want[v];
      }
    }
    assert(value_window_presence_counts(a, k) == want);
    int width = 0;
    std::uint32_t bx = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < n; ++j) {
        if (i < j && a[i] <= a[j]) {
          width = std::max(width, j - i);
        }
        if (std::max(b[i], b[j]) <= 2ull * std::min(b[i], b[j])) {
          bx = std::max(bx, b[i] ^ b[j]);
        }
      }
    }
    auto w = widest_weak_rise_witness(a);
    assert((w ? w->second - w->first : 0) == width);
    if (w) {
      assert(a[w->first] <= a[w->second]);
    }
    auto pr = ratio_bounded_pair_xor(b);
    assert(pr && pr->value == bx && (b[pr->first] ^ b[pr->second]) == bx &&
           std::max(b[pr->first], b[pr->second]) <= 2ull * std::min(b[pr->first], b[pr->second]));
    checks += 3;
  }
  for (int it = 0; it < 600; ++it) {
    int people = 1 + g() % 7, h = g() % 18;
    V rates(people);
    for (auto &x : rates) {
      x = 1 + g() % 7;
    }
    std::vector<I> end;
    for (int t : rates) {
      for (int v = 1; v <= h; ++v) {
        end.push_back(I(t) * v * (v + 1) / 2);
      }
    }
    std::sort(end.begin(), end.end());
    auto p = fatigue_limited_parallel_work(rates, h);
    assert(p.time == (h ? end[h - 1] : 0) &&
           std::accumulate(p.units.begin(), p.units.end(), 0) == h);
    for (int j = 0; j < people; ++j) {
      assert(I(rates[j]) * p.units[j] * (p.units[j] + 1) / 2 <= p.time);
    }
    ++checks;
  }
  auto samp = [&](bool ok) {
    assert(ok);
    ++official;
  };
  auto a = batched_quarter_reduction_rounds({{1, 2}, {2, 4}});
  samp(a[0] + a[1] == 3);
  samp(batched_quarter_reduction_rounds({{2, 6}})[0] == 4);
  samp(two_global_hole_replacements({1, 2, -1, 10, 8}).difference == 4);
  samp(two_global_hole_replacements({-1, -1, -1}).difference == 0);
  samp(two_global_hole_replacements({-1, 10, -1, 8}).difference == 1);
  samp(nearby_pickup_or_fabrication({1, 1, 0, 0, 0, 1, 1, 0, 0, 1}, 3, 1)->moves == 3);
  samp(nearby_pickup_or_fabrication({0, 0, 0, 0}, 2, 3)->moves == 4);
  auto maxonce = [](const V &a, int k) {
    int ans = -1;
    for (auto [v, num] : value_window_presence_counts(a, k)) {
      if (num == 1) {
        ans = v;
      }
    }
    return ans;
  };
  samp(maxonce({3, 9, 2, 1, 7}, 3) == 7);
  samp(maxonce({3, 9, 7, 2, 1, 7}, 4) == 3);
  samp(maxonce({0, 0}, 1) == -1);
  auto width = [](const V &v) {
    auto p = widest_weak_rise_witness(v);
    return p ? p->second - p->first : 0;
  };
  samp(width({6, 0, 8, 2, 1, 5}) == 4);
  samp(width({9, 8, 1, 0, 1, 9, 4, 0, 4, 1}) == 7);
  samp(ratio_bounded_pair_xor({1, 2, 3, 4, 5})->value == 7);
  samp(ratio_bounded_pair_xor({10, 100})->value == 0);
  samp(ratio_bounded_pair_xor({500, 520, 2500, 3000})->value == 1020);
  samp(fatigue_limited_parallel_work({2, 1, 1}, 4).time == 3);
  samp(fatigue_limited_parallel_work({3, 2, 2, 4}, 10).time == 12);
  samp(fatigue_limited_parallel_work({1}, 5).time == 15);
  std::cout << checks << " independent comparisons; " << official << " official examples\n";
}

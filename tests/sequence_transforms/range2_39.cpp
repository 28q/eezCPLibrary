#include "daily/algorithm/DivisibleWindowIncrementPlan.hpp"
#include "daily/algorithm/ThresholdGiftMoodBatch.hpp"
#include "daily/algorithm/PeriodicExactSumWindow.hpp"
#include "daily/algorithm/PlaylistTimeOccupancy.hpp"
#include "daily/algorithm/IncreasingDrawRewards.hpp"
#include "daily/algorithm/DiscountedSubsequenceRating.hpp"
#include "daily/algorithm/SparseBlockedStrideWalk.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <numeric>
#include <set>
#include <cmath>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
using A = std::array<int, 3>;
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
  std::mt19937 g(391458);
  int checks = 0, samples = 0;
  for (int t = 0; t < 720; ++t) {
    int n = 1 + g() % 6, L = 1 + g() % n, m = 1 + g() % 4;
    V a(n), v(n);
    for (int &x : a) {
      x = int(g() % 12) - 4;
    }
    I best = 100000;
    auto go = [&](auto &&self, int i, I cost) -> void {
      if (i == n) {
        for (int l = 0; l + L <= n; ++l) {
          if (std::accumulate(v.begin() + l, v.begin() + l + L, 0) % m) {
            return;
          }
        }
        best = std::min(best, cost);
        return;
      }
      for (int z = 0; z < m; ++z) {
        v[i] = a[i] + z;
        self(self, i + 1, cost + z);
      }
    };
    go(go, 0, 0);
    auto q = divisible_window_increment_plan(a, L, m);
    I cost = 0;
    for (int i = 0; i < n; ++i) {
      int z = q.residues[i % L];
      assert(z >= 0 && z < m);
      int c = ((z - a[i]) % m + m) % m;
      cost += c;
      v[i] = a[i] + c;
    }
    for (int i = 0; i + L <= n; ++i) {
      assert(std::accumulate(v.begin() + i, v.begin() + i + L, 0) % m == 0);
    }
    assert(cost == best && q.moves == best);
    ++checks;
  }
  for (int t = 0; t < 800; ++t) {
    int n = g() % 24;
    std::vector<A> a(n);
    for (auto &[p, u, d] : a) {
      p = g() % 10;
      u = g() % 10;
      d = g() % 18;
    }
    std::vector<I> v{0, 1, 1000000000000LL};
    for (int j = 0; j < 20; ++j) {
      v.push_back(g() % 80);
    }
    auto b = v;
    for (I &x : b) {
      for (auto [p, u, d] : a) {
        x = x <= p ? x + u : std::max<I>(0, x - d);
      }
    }
    assert(threshold_gift_mood_batch(a, v) == b);
    checks += int(b.size());
  }
  for (int t = 0; t < 900; ++t) {
    int n = 1 + g() % 8;
    V a(n);
    for (int &x : a) {
      x = 1 + g() % 7;
    }
    for (int target = -1; target < 60; ++target) {
      int best = 100000, idx = -1;
      for (int i = 0; i < n; ++i) {
        int sum = 0;
        for (int len = 1; sum < target; ++len) {
          sum += a[(i + len - 1) % n];
          if (sum == target && len < best) {
            best = len;
            idx = i;
          }
        }
      }
      auto q = periodic_exact_sum_window(a, target);
      assert(bool(q) == (idx >= 0));
      if (q) {
        assert(q->length == best && q->start == idx);
      }
      ++checks;
    }
  }
  for (int t = 0; t < 530; ++t) {
    int n = 1 + g() % 4, x = g() % 7;
    V a(n);
    for (int &v : a) {
      v = 1 + g() % 4;
    }
    I inv = pw(n, M - 2);
    V hit(n);
    auto go = [&](auto &&self, int start, I p) -> void {
      for (int i = 0; i < n; ++i) {
        I prob = p * inv % M;
        if (start + a[i] > x) {
          hit[i] = int((hit[i] + prob) % M);
        } else {
          self(self, start + a[i], prob);
        }
      }
    };
    go(go, 0, 1);
    assert(playlist_time_occupancy(a, x) == hit);
    ++checks;
  }
  for (int t = 0; t < 400; ++t) {
    int n = 1 + g() % 9;
    V a(n);
    for (int &v : a) {
      v = int(g() % 31) - 15;
    }
    auto q = increasing_draw_rewards(a);
    I inv = pw(n, M - 2);
    for (int start = 0; start <= n; ++start) {
      I ans = 0;
      auto go = [&](auto &&self, int last, I prob, I gain) -> void {
        for (int j = 1; j <= n; ++j) {
          if (j <= last) {
            ans = (ans + prob * inv % M * ((gain % M + M) % M)) % M;
          } else {
            self(self, j, prob * inv % M, gain + a[j - 1]);
          }
        }
      };
      go(go, start, 1, 0);
      assert(q[start] == ans);
      ++checks;
    }
  }
  for (int t = 0; t < 570; ++t) {
    int n = 1 + g() % 12;
    long double d = (g() % 5) / 4.L, p = g() % 20;
    V a(n);
    for (int &v : a) {
      v = int(g() % 41) - 20;
    }
    long double best = -1e30L;
    for (int mask = 1; mask < (1 << n); ++mask) {
      int k = 0;
      long double weight = 1, den = 0, sum = 0;
      for (int j = n - 1; j >= 0; --j) {
        if (mask >> j & 1) {
          sum += a[j] * weight;
          den += weight;
          weight *= d;
          ++k;
        }
      }
      best = std::max(best, sum / den - p / std::sqrt((long double)k));
    }
    auto q = discounted_subsequence_rating(a, d, p);
    assert(std::fabs(q.rating - best) < 1e-11L);
    ++checks;
  }
  for (int t = 0; t < 3500; ++t) {
    int n = 1 + g() % 65, Aa = 1 + g() % 7, B = Aa + g() % 6;
    std::vector<std::pair<I, I>> block;
    std::vector<bool> bad(n), dp(n);
    for (int i = g() % 9; i > 0; --i) {
      int l = g() % (n + 1), r = l + g() % (n - l + 1);
      block.emplace_back(l, r);
      for (int j = l; j < r; ++j) {
        bad[j] = true;
      }
    }
    dp[0] = !bad[0];
    for (int i = 1; i < n; ++i) {
      if (!bad[i]) {
        for (int k = Aa; k <= B && k <= i; ++k) {
          dp[i] = dp[i] || dp[i - k];
        }
      }
    }
    assert(dp.back() == sparse_blocked_stride_walk(n, Aa, B, block));
    ++checks;
  }

  assert((threshold_gift_mood_batch({{3, 1, 4}, {1, 5, 9}, {2, 6, 5}, {3, 5, 8}},
                                    {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10}) ==
          std::vector<I>{6, 0, 0, 0, 5, 6, 0, 0, 0, 0, 0}));
  ++samples;
  assert((threshold_gift_mood_batch({{500, 500, 500}, {500, 500, 500}, {500, 500, 500}},
                                    {1000000000}) == std::vector<I>{999998500}));
  ++samples;
  assert((threshold_gift_mood_batch(
              {{124, 370, 105}, {280, 200, 420}, {425, 204, 302}, {435, 141, 334}, {212, 287, 231},
               {262, 410, 481}, {227, 388, 466}, {222, 314, 366}, {307, 205, 401}, {226, 460, 452},
               {336, 291, 119}, {302, 104, 432}, {478, 348, 292}, {246, 337, 403}, {102, 404, 371},
               {368, 399, 417}, {291, 416, 351}, {236, 263, 231}, {170, 415, 482}, {101, 339, 184}},
              {1162, 1394, 1695, 2501, 3008, 3298, 4053, 4093, 4330, 5199,
               5302, 5869, 5875, 6332, 6567, 7483, 7562, 7725, 9723, 9845}) ==
          std::vector<I>{339, 339, 339, 339, 339, 339, 339, 339, 339,  339,
                         339, 339, 339, 389, 339, 643, 722, 885, 2883, 3005}));
  ++samples;
  assert(bool(periodic_exact_sum_window({3, 8, 4}, 42LL)) == true);
  ++samples;
  assert(bool(periodic_exact_sum_window({3, 8, 4}, 1LL)) == false);
  ++samples;
  assert(bool(periodic_exact_sum_window({748, 169, 586, 329, 972, 529, 432, 519, 408, 587,
                                         138, 249, 656, 114, 632, 299, 984, 755, 404, 772},
                                        83298426LL)) == true);
  ++samples;
  assert(bool(periodic_exact_sum_window({748, 169, 586, 329, 972, 529, 432, 519, 408, 587,
                                         138, 249, 656, 114, 632, 299, 984, 755, 404, 772},
                                        85415869LL)) == false);
  ++samples;
  assert(playlist_time_occupancy({3, 5, 6}, 6)[0] == 369720131);
  ++samples;
  assert(playlist_time_occupancy({1, 2, 1, 2, 1}, 0)[0] == 598946612);
  ++samples;
  assert(playlist_time_occupancy({1, 2, 3, 4, 5}, 10000)[0] == 586965467);
  ++samples;
  assert(std::abs(discounted_subsequence_rating({1000, 600, 1200}).rating -
                  (256.735020470879931L)) < 1e-6L);
  ++samples;
  assert(std::abs(discounted_subsequence_rating({600, 1000, 1200}).rating -
                  (261.423219407873376L)) < 1e-6L);
  ++samples;
  assert(std::abs(discounted_subsequence_rating({100}).rating - (-1100.000000000000000L)) < 1e-6L);
  ++samples;
  assert(sparse_blocked_stride_walk(24, 3, 5, {{6, 8}, {16, 20}}) == true);
  ++samples;
  assert(sparse_blocked_stride_walk(30, 5, 8, {{3, 24}}) == false);
  ++samples;
  assert(sparse_blocked_stride_walk(100, 10, 11, {{15, 18}, {38, 42}, {49, 55}, {92, 99}}) == true);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

#include "daily/algorithm/EditableHistogramStrokeCost.hpp"
#include "daily/algorithm/SubsequenceEndpointOrderCounts.hpp"
#include "daily/algorithm/BoundedAlphabetLisWords.hpp"
#include "daily/algorithm/LengthEqualsSumRemainder.hpp"
#include "daily/algorithm/HalfThresholdRemovalRounds.hpp"
#include "daily/algorithm/SubarrayRankOwnership.hpp"
#include "daily/algorithm/RepeatedWildcardUniformFlipTotal.hpp"
#include "daily/algorithm/NestedSubsetSumTotals.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <queue>
using namespace eez::daily;
using I = std::int64_t;
using V = std::vector<int>;
int main() {
  std::mt19937 g(401222);
  int checks = 0, samples = 0;
  for (int t = 0; t < 450; ++t) {
    int n = 1 + g() % 7, k = g() % (n + 1), H = 1 + g() % 4;
    V a(n), v(n);
    for (int &x : a) {
      x = g() % (H + 1);
    }
    int best = 1000;
    auto go = [&](auto &&self, int i, int use, int cost) -> void {
      if (use > k) {
        return;
      }
      if (i == n) {
        best = std::min(best, cost);
        return;
      }
      for (int x = 0; x <= H; ++x) {
        v[i] = x;
        self(self, i + 1, use + (x != a[i]), cost + std::max(0, x - (i ? v[i - 1] : 0)));
      }
    };
    go(go, 0, 0, 0);
    assert(editable_histogram_stroke_cost(a, k) == best);
    ++checks;
  }
  for (int t = 0; t < 800; ++t) {
    int n = g() % 13;
    V a(n);
    for (int &v : a) {
      v = int(g() % 7) - 3;
    }
    std::array<int, 3> count{};
    for (unsigned s = 1; s < (1u << n); ++s) {
      if (std::popcount(s) < 2) {
        continue;
      }
      int l = std::countr_zero(s), r = int(std::bit_width(s)) - 1;
      ++count[a[l] < a[r] ? 0 : a[l] == a[r] ? 1 : 2];
    }
    assert(subsequence_endpoint_order_counts(a) == count);
    ++checks;
  }
  for (int m = 0; m <= 5; ++m) {
    for (int n = 0; n <= 7; ++n) {
      V a(n), hist(m + 1);
      auto go = [&](auto &&self, int i) -> void {
        if (i == n) {
          V v(n, 1);
          int longest = 0;
          for (int p = 0; p < n; ++p) {
            for (int j = 0; j < p; ++j) {
              if (a[j] < a[p]) {
                v[p] = std::max(v[p], v[j] + 1);
              }
            }
            longest = std::max(longest, v[p]);
          }
          ++hist[longest];
          return;
        }
        for (int x = 0; x < m; ++x) {
          a[i] = x;
          self(self, i + 1);
        }
      };
      go(go, 0);
      for (int k = 0; k <= m; ++k) {
        assert(bounded_alphabet_lis_words(n, m, k) == V(hist.begin(), hist.begin() + k + 1));
        ++checks;
      }
    }
  }
  for (int t = 0; t < 1200; ++t) {
    int n = g() % 30, k = 1 + g() % 10;
    V a(n), cnt(n);
    for (int &v : a) {
      v = int(g() % 17) - 8;
    }
    for (int l = 0; l < n; ++l) {
      I z = 0;
      for (int r = l; r < n; ++r) {
        z += a[r];
        cnt[r] += int((z % k + k) % k == r - l + 1);
      }
    }
    auto q = length_equals_sum_remainder(a, k);
    assert(q.ending == cnt && q.total == std::accumulate(cnt.begin(), cnt.end(), 0LL));
    ++checks;
  }
  for (int t = 0; t < 650; ++t) {
    int n = g() % 12, k = g() % (n + 1);
    V a(n);
    for (int &x : a) {
      x = 1 + g() % 41;
    }
    std::pair<int, int> best{10000, 10000};
    for (unsigned s = 0; s < (1u << n); ++s) {
      int del = std::popcount(s);
      if (del > k) {
        continue;
      }
      V v;
      for (int i = 0; i < n; ++i) {
        if (!(s >> i & 1)) {
          v.push_back(a[i]);
        }
      }
      int steps = 0;
      while (!v.empty()) {
        int top = *std::max_element(v.begin(), v.end());
        std::erase_if(v, [&](int x) { return 2 * x > top; });
        ++steps;
      }
      best = std::min(best, std::pair{steps, del});
    }
    auto q = half_threshold_removal_rounds(a, k);
    assert((std::pair{q.rounds, q.individual} == best));
    ++checks;
  }
  for (int t = 0; t < 600; ++t) {
    int n = g() % 14;
    V a(n);
    for (int &v : a) {
      v = int(g() % 7) - 3;
    }
    std::vector<std::vector<I>> cnt(n + 2, std::vector<I>(n));
    for (int l = 0; l < n; ++l) {
      for (int r = l; r < n; ++r) {
        V v;
        for (int i = l; i <= r; ++i) {
          v.push_back(i);
        }
        std::stable_sort(v.begin(), v.end(), [&](int i, int j) { return a[i] > a[j]; });
        for (int j = 0; j < int(v.size()); ++j) {
          ++cnt[j + 1][v[j]];
        }
      }
    }
    for (int k = 1; k <= n + 1; ++k) {
      assert(subarray_rank_ownership(a, k) == cnt[k]);
      ++checks;
    }
  }
  for (int n = 1; n <= 9; ++n) {
    V dist(1 << n, -1);
    std::queue<int> q;
    q.push(0);
    q.push((1 << n) - 1);
    dist[0] = dist.back() = 0;
    while (!q.empty()) {
      int x = q.front();
      q.pop();
      for (int l = 0; l < n; ++l) {
        int mask = 0;
        for (int r = l; r < n; ++r) {
          mask |= 1 << r;
          int y = x ^ mask;
          if (dist[y] < 0) {
            dist[y] = dist[x] + 1;
            q.push(y);
          }
        }
      }
    }
    for (int d = 1; d <= n; ++d) {
      if (n % d == 0) {
        int count = 1;
        for (int i = 0; i < d; ++i) {
          count *= 3;
        }
        for (int p = 0; p < count; ++p) {
          int z = p;
          std::string s;
          for (int i = 0; i < d; ++i) {
            s.push_back("01?"[z % 3]);
            z /= 3;
          }
          int sum = 0;
          for (int v = 0; v < (1 << n); ++v) {
            bool yes = true;
            for (int i = 0; i < n; ++i) {
              char c = s[i % d];
              if (c != '?' && c - '0' != (v >> i & 1)) {
                yes = false;
                break;
              }
            }
            if (yes) {
              sum += dist[v];
            }
          }
          assert(repeated_wildcard_uniform_flip_total(s, n / d) == sum);
          ++checks;
        }
      }
    }
  }
  for (int t = 0; t < 400; ++t) {
    int n = g() % 9, s = g() % 18, m = 1 + g() % 100;
    V a(n), cnt(s + 1);
    for (int &v : a) {
      v = g() % 6;
    }
    for (int ext = 1; ext < (1 << n); ++ext) {
      for (int in = ext; in; in = (in - 1) & ext) {
        int z = 0;
        for (int j = 0; j < n; ++j) {
          if (in >> j & 1) {
            z += a[j];
          }
        }
        if (z <= s) {
          cnt[z] = (cnt[z] + 1) % m;
        }
      }
    }
    assert(nested_subset_sum_totals(a, s, m) == cnt);
    ++checks;
  }

  assert(editable_histogram_stroke_cost({2, 3, 4, 1}, 1) == 3LL);
  ++samples;
  assert(editable_histogram_stroke_cost({8, 6, 9, 1, 2, 1}, 2) == 7LL);
  ++samples;
  assert(editable_histogram_stroke_cost(
             {1, 1000000000, 1, 1000000000, 1, 1000000000, 1, 1000000000, 1, 1000000000}, 0) ==
         4999999996LL);
  ++samples;
  {
    auto q = subsequence_endpoint_order_counts({1, 2, 1});
    assert((q[0] + q[1]) % 998244353 == 3);
  }
  ++samples;
  {
    auto q = subsequence_endpoint_order_counts({1, 2, 2});
    assert((q[0] + q[1]) % 998244353 == 4);
  }
  ++samples;
  {
    auto q = subsequence_endpoint_order_counts({3, 2, 1});
    assert((q[0] + q[1]) % 998244353 == 0);
  }
  ++samples;
  {
    auto q =
        subsequence_endpoint_order_counts({198495780, 28463047, 859606611, 212983738, 946249513,
                                           789612890, 782044670, 700201033, 367981604, 302538501});
    assert((q[0] + q[1]) % 998244353 == 830);
  }
  ++samples;
  assert(bounded_alphabet_lis_words(4, 5, 3)[3] == 135);
  ++samples;
  assert(bounded_alphabet_lis_words(3, 4, 3)[3] == 4);
  ++samples;
  assert(bounded_alphabet_lis_words(111, 3, 3)[3] == 144980434);
  ++samples;
  {
    auto q = half_threshold_removal_rounds({2, 3, 4, 9}, 1);
    assert(q.rounds == 2 && q.individual == 1);
  }
  ++samples;
  {
    auto q = half_threshold_removal_rounds({2, 3, 5}, 3);
    assert(q.rounds == 0 && q.individual == 3);
  }
  ++samples;
  {
    auto q = half_threshold_removal_rounds({137, 55, 56, 60, 27, 28, 133, 56, 55}, 8);
    assert(q.rounds == 1 && q.individual == 4);
  }
  ++samples;
  {
    V a{2, 3, 1};
    auto q = subarray_rank_ownership(a, 2);
    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 5);
  }
  ++samples;
  {
    V a{1, 2, 3, 4, 5};
    auto q = subarray_rank_ownership(a, 2);
    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 30);
  }
  ++samples;
  {
    V a{8, 2, 7, 3, 4, 5, 6, 1};
    auto q = subarray_rank_ownership(a, 2);
    assert(std::inner_product(a.begin(), a.end(), q.begin(), 0LL) == 136);
  }
  ++samples;
  assert(repeated_wildcard_uniform_flip_total("101", 2) == 2);
  ++samples;
  assert(repeated_wildcard_uniform_flip_total("?0?", 1) == 3);
  ++samples;
  assert(repeated_wildcard_uniform_flip_total("10111?10??1101??1?00?1?01??00010?0?1??",
                                              998244353) == 235562598);
  ++samples;
  assert(nested_subset_sum_totals({2, 2, 4}, 4)[4] == 6);
  ++samples;
  assert(nested_subset_sum_totals({9, 9, 9, 9, 9}, 8)[8] == 0);
  ++samples;
  assert(nested_subset_sum_totals({3, 1, 4, 1, 5, 9, 2, 6, 5, 3}, 10)[10] == 3296);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

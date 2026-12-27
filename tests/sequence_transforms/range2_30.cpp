#include "daily/algorithm/SubarrayMinimumSumProductTotal.hpp"
#include "daily/algorithm/SquareCostSequencePartition.hpp"
#include "daily/algorithm/JointPrefixMaximumAverage.hpp"
#include "daily/algorithm/WindowHistogramAdvertisement.hpp"
#include "daily/algorithm/UniformSingleOverwriteExpectation.hpp"
#include "daily/algorithm/NarrowRoadPushSequence.hpp"
#include "daily/algorithm/SeparatedNeighborValueWalks.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using P = std::pair<int, int>;
constexpr I mod = 998244353;
static I powmod(I a, I n) {
  I b = 1;
  for (; n; n /= 2, a = a * a % mod) {
    if (n % 2) {
      b = b * a % mod;
    }
  }
  return b;
}
int main() {
  std::mt19937 g(305713);
  int checks = 0;
  for (int t = 0; t < 1400; ++t) {
    int n = g() % 16, m = 1 + g() % 70;
    V a(n);
    for (int &x : a) {
      x = int(g() % 21) - 10;
    }
    I total = 0;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        I s = std::accumulate(a.begin() + l, a.begin() + r, I(0));
        total += s * *std::min_element(a.begin() + l, a.begin() + r);
      }
    }
    assert(subarray_minimum_sum_product_total(a, m) == (total % m + m) % m);
    ++checks;
  }
  for (int t = 0; t < 650; ++t) {
    int n = g() % 11, k = g() % 12;
    V a(n);
    for (int &x : a) {
      x = g() % 9;
    }
    auto z = square_cost_sequence_partition(a, k);
    assert(bool(z) == (!n ? !k : k >= 1 && k <= n));
    if (z) {
      I b = n ? INT64_MAX : 0;
      for (int s = 0; s < (1 << std::max(0, n - 1)); ++s) {
        int c = 0, val = 0;
        I sum = 0;
        for (int i = 0; i < n; ++i) {
          val += a[i];
          if (i == n - 1 || ((s >> i) & 1)) {
            sum += val * val;
            val = 0;
            ++c;
          }
        }
        if (c == k) {
          b = std::min(b, sum);
        }
      }
      int prev = 0;
      I sum = 0;
      for (int x : z->ends) {
        assert(x > prev && x <= n);
        I v = std::accumulate(a.begin() + prev, a.begin() + x, I(0));
        sum += v * v;
        prev = x;
      }
      assert(prev == n && (int)z->ends.size() == k && sum == b && z->cost == b);
    }
    ++checks;
  }
  for (int t = 0; t < 1200; ++t) {
    int n = g() % 12, m = g() % 10;
    V a(n), b(m);
    for (int &x : a) {
      x = int(g() % 17) - 8;
    }
    for (int &x : b) {
      x = int(g() % 17) - 8;
    }
    auto q = joint_prefix_maximum_average(a, b);
    assert(bool(q) == bool(n && m));
    if (q) {
      int ii = 0, jj = 0;
      I score = 0;
      for (int i = 1; i <= n; ++i) {
        for (int j = 1; j <= m; ++j) {
          I sum = std::accumulate(a.begin(), a.begin() + i, I(0)) +
                  std::accumulate(b.begin(), b.begin() + j, I(0));
          if (!ii || sum * (ii + jj) > score * (i + j)) {
            ii = i;
            jj = j;
            score = sum;
          }
        }
      }
      assert(q->first == ii && q->second == jj && q->sum == score);
    }
    ++checks;
  }
  for (int t = 0; t < 1250; ++t) {
    int n = g() % 14;
    V a(n);
    for (int &x : a) {
      x = g() % 20;
    }
    for (int w = 1; w <= n + 1; ++w) {
      std::vector<I> expect;
      for (int s = 0; s + w <= n; ++s) {
        I best = 0;
        for (int l = s; l < s + w; ++l) {
          int low = INT32_MAX;
          for (int r = l; r < s + w; ++r) {
            low = std::min(low, a[r]);
            best = std::max(best, I(low) * (r - l + 1));
          }
        }
        expect.push_back(best);
      }
      assert(window_histogram_advertisement(a, w) == expect);
      ++checks;
    }
  }
  for (int t = 0; t < 600; ++t) {
    int n = 1 + g() % 5, k = g() % 6;
    V a(n);
    for (int &x : a) {
      x = int(g() % 8) - 3;
    }
    std::vector<std::array<int, 3>> ops;
    for (int j = 0; j < k; ++j) {
      int l = g() % n, r = l + 1 + g() % (n - l);
      ops.push_back({l, r, int(g() % 12) - 7});
    }
    I count = 0;
    std::vector<I> sum(n);
    auto rec = [&](auto &&self, int i) -> void {
      if (i == k) {
        ++count;
        for (int x = 0; x < n; ++x) {
          sum[x] += a[x];
        }
        return;
      }
      auto [l, r, val] = ops[i];
      for (int j = l; j < r; ++j) {
        int before = a[j];
        a[j] = val;
        self(self, i + 1);
        a[j] = before;
      }
    };
    rec(rec, 0);
    auto z = uniform_single_overwrite_expectation(a, ops);
    for (int i = 0; i < n; ++i) {
      assert(z[i] == (sum[i] % mod + mod) % mod * powmod(count, mod - 2) % mod);
    }
    ++checks;
  }
  for (int t = 0; t < 810; ++t) {
    int n = 1 + g() % 12, k = g() % 30;
    V a(n);
    int x = -7;
    for (int &i : a) {
      x += 1 + g() % 4;
      i = x;
    }
    std::vector<I> w(a.begin(), a.end()), cost;
    std::vector<P> ops;
    for (int j = 0; j < k; ++j) {
      int i = g() % n, z = int(g() % 41) - 16;
      I steps = 0;
      ops.emplace_back(i, z);
      while (w[i] != z) {
        if (w[i] < z) {
          int r = i;
          while (r + 1 < n && w[r + 1] == w[r] + 1) {
            ++r;
          }
          for (int h = i; h <= r; ++h) {
            ++w[h];
            ++steps;
          }
        } else {
          int l = i;
          while (l > 0 && w[l - 1] + 1 == w[l]) {
            --l;
          }
          for (int h = l; h <= i; ++h) {
            --w[h];
            ++steps;
          }
        }
      }
      cost.push_back(steps);
    }
    auto z = narrow_road_push_sequence(a, ops);
    assert(z.work == cost && z.positions == w);
    ++checks;
  }
  for (int n = 1; n <= 6; ++n) {
    for (int m = 0; m <= 5; ++m) {
      for (int g = 0; g <= m + 2; ++g) {
        for (int mod0 : {1, 6, 97}) {
          V cnt(m);
          auto rec = [&](auto &&self, int i, int last) -> void {
            if (i == n) {
              cnt[last] = (cnt[last] + 1) % mod0;
              return;
            }
            for (int j = 0; j < m; ++j) {
              if (!i || std::abs(j - last) >= g) {
                self(self, i + 1, j);
              }
            }
          };
          rec(rec, 0, 0);
          assert(separated_neighbor_value_walks(n, m, g, mod0) == cnt);
          ++checks;
        }
      }
    }
  }
  assert((subarray_minimum_sum_product_total({1, 3, 1, 2}) == 44));
  assert((subarray_minimum_sum_product_total({5, 4, 6}) == 213));
  assert((window_histogram_advertisement({INT32_MAX, INT32_MAX}, 2) ==
          std::vector<I>{2LL * INT32_MAX}));
  std::cout << checks << " independent checks\n";
}

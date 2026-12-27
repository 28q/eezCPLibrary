#include "daily/algorithm/ScheduledResetMarkDeadline.hpp"
#include "daily/algorithm/PairwiseXorCollapseQueries.hpp"
#include "daily/algorithm/SubsequenceChangeBudgetProfile.hpp"
#include "daily/algorithm/SeparatedOrSelectionScore.hpp"
#include "daily/algorithm/SubarrayDistinctSquareProfile.hpp"
#include "daily/algorithm/WindowTopFrequencyWeight.hpp"
#include "daily/algorithm/TwoRowMonotoneWindow.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint32_t;
using P = std::pair<int, int>;
int main() {
  std::mt19937 g(430131);
  int checks = 0, samples = 0;
  for (int t = 0; t < 640; ++t) {
    int n = g() % 5, d = g() % 10;
    V a(n), c(d);
    for (int &x : a) {
      x = g() % 4;
    }
    for (int &x : c) {
      x = int(g() % (n + 1)) - 1;
    }
    std::set<V> v{a};
    auto done = [](const V &a) {
      return std::all_of(a.begin(), a.end(), [](int x) { return x < 0; });
    };
    std::optional<int> best;
    if (done(a)) {
      best = 0;
    }
    for (int i = 0; i < d && !best; ++i) {
      auto w = v;
      for (auto z : v) {
        for (int j = 0; j < n; ++j) {
          if (z[j] >= 0) {
            V h = z;
            --h[j];
            w.insert(h);
          }
        }
        if (c[i] >= 0 && z[c[i]] > 0) {
          z[c[i]] = 0;
          w.insert(z);
        }
      }
      for (const V &z : w) {
        if (done(z)) {
          best = i + 1;
        }
      }
      v.swap(w);
    }
    assert(scheduled_reset_mark_deadline(a, c) == best);
    ++checks;
  }
  for (int t = 0; t < 580; ++t) {
    int n = 1 + g() % 10;
    std::vector<U> a(n);
    for (U &x : a) {
      x = g() % 255;
    }
    std::vector<P> inp;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        inp.emplace_back(l, r);
      }
    }
    auto out = pairwise_xor_collapse_queries(a, inp);
    for (int j = 0; j < int(inp.size()); ++j) {
      auto [l, r] = inp[j];
      bool first = true;
      XorCollapseWindow best{};
      for (int p = l; p < r; ++p) {
        for (int q = p + 1; q <= r; ++q) {
          std::vector<U> v(a.begin() + p, a.begin() + q);
          while (v.size() > 1) {
            std::vector<U> w;
            for (int i = 1; i < int(v.size()); ++i) {
              w.push_back(v[i - 1] ^ v[i]);
            }
            v.swap(w);
          }
          if (first || v[0] > best.value) {
            first = false;
            best = {v[0], p, q};
          }
        }
      }
      assert(out[j].l == best.l && out[j].r == best.r && out[j].value == best.value);
      ++checks;
    }
  }
  for (int t = 0; t < 540; ++t) {
    int n = g() % 13, k = g() % (n + 1);
    V a(n), ref(k + 1);
    for (int &x : a) {
      x = g() % 5;
    }
    for (unsigned s = 0; s < (1u << n); ++s) {
      int last = -1, changes = 0, sz = 0;
      for (int i = 0; i < n; ++i) {
        if (s >> i & 1) {
          changes += last >= 0 && last != a[i];
          last = a[i];
          ++sz;
        }
      }
      for (int j = changes; j <= k; ++j) {
        ref[j] = std::max(ref[j], sz);
      }
    }
    assert(subsequence_change_budget_profile(a, k) == ref);
    ++checks;
  }
  for (int t = 0; t < 780; ++t) {
    int n = 2 + g() % 10, k = 1 + g() % (n / 2), b = g() % 6;
    V a(n);
    for (int &x : a) {
      x = g() % (1 << b);
    }
    int best = -1;
    std::set<std::tuple<int, int, int>> good;
    for (unsigned mask = 0; mask < (1u << n); ++mask) {
      if (std::popcount(mask) == 2 * k) {
        int l = 0, r = 0, seen = 0, last = -1;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            if (seen < k) {
              l |= a[i];
              last = i;
            } else {
              r |= a[i];
            }
            ++seen;
          }
        }
        int first = last + 1;
        while (!(mask >> first & 1)) {
          ++first;
        }
        for (int j = last + 1; j <= first; ++j) {
          good.emplace(l, r, j);
        }
        best = std::max(best, l ^ r);
      }
    }
    auto q = separated_or_selection_score(a, k, b);
    assert(q.value == best && good.count({q.left_or, q.right_or, q.split}));
    ++checks;
  }
  for (int t = 0; t < 1200; ++t) {
    int n = g() % 27, m = 1 + g() % 65;
    V a(n), ref(n);
    for (int &x : a) {
      x = int(g() % 13) - 6;
    }
    I sum = 0;
    for (int l = 0; l < n; ++l) {
      std::set<int> v;
      for (int r = l; r < n; ++r) {
        v.insert(a[r]);
        int z = int(v.size());
        ref[r] = (ref[r] + z * z) % m;
        sum = (sum + z * z) % m;
      }
    }
    auto q = subarray_distinct_square_profile(a, m);
    assert(q.ending == ref && q.total == sum);
    ++checks;
  }
  for (int t = 0; t < 1300; ++t) {
    int n = 1 + g() % 32, k = 1 + g() % n, x = g() % (k + 4);
    V a(n);
    for (int &v : a) {
      v = int(g() % 17) - 8;
    }
    std::vector<I> ref;
    for (int l = 0; l + k <= n; ++l) {
      std::map<int, int> f;
      for (int i = l; i < l + k; ++i) {
        ++f[a[i]];
      }
      std::vector<P> order;
      for (auto [v, ct] : f) {
        order.emplace_back(ct, v);
      }
      std::sort(order.rbegin(), order.rend());
      I z = 0;
      for (int j = 0; j < std::min(x, int(order.size())); ++j) {
        z += I(order[j].first) * order[j].second;
      }
      ref.push_back(z);
    }
    assert(ref == window_top_frequency_weight(a, k, x));
    ++checks;
  }
  for (int t = 0; t < 680; ++t) {
    int n = g() % 11;
    std::vector<std::array<int, 2>> a(n);
    for (auto &row : a) {
      for (int &x : row) {
        x = int(g() % 9) - 4;
      }
    }
    int len = 0, left = 0;
    for (int l = 0; l < n; ++l) {
      for (int r = l + 1; r <= n; ++r) {
        if (r - l > len) {
          bool ok = false;
          for (int s = 0; s < (1 << (r - l)) && !ok; ++s) {
            bool yes = true;
            for (int j = l + 1; j < r; ++j) {
              if (a[j - 1][(s >> (j - 1 - l)) & 1] > a[j][(s >> (j - l)) & 1]) {
                yes = false;
              }
            }
            ok = yes;
          }
          if (ok) {
            len = r - l;
            left = l;
          }
        }
      }
    }
    auto q = two_row_monotone_window(a);
    assert(q.l == left && q.r - q.l == len && int(q.row.size()) == len);
    for (int i = 0; i < len; ++i) {
      assert(q.row[i] == 0 || q.row[i] == 1);
      if (i) {
        assert(a[q.l + i - 1][q.row[i - 1]] <= a[q.l + i][q.row[i]]);
      }
    }
    ++checks;
  }
  assert(scheduled_reset_mark_deadline({3, 2, 3}, {0, 2, 1, 1, 1, 1, 2}) == 6);
  ++samples;
  assert(scheduled_reset_mark_deadline({0, 0, 1, 2}, {0, 1, 0, 1, 0, 1, 0, 1}) == 7);
  ++samples;
  assert(!scheduled_reset_mark_deadline({1, 2, 3}, {0, 1, 2}));
  ++samples;
  {
    auto q = pairwise_xor_collapse_queries({2, 8, 4, 32, 16, 1}, {{0, 3}, {1, 5}, {0, 6}});
    assert(q[0].value == 12 && q[1].value == 60 && q[2].value == 60);
    ++samples;
  }
  assert(subsequence_change_budget_profile({1, 2, 1, 1, 3}, 2).back() == 4);
  ++samples;
  assert(subsequence_change_budget_profile({1, 2, 3, 4, 5, 1}, 0).back() == 2);
  ++samples;
  assert(separated_or_selection_score({2, 6, 7}, 1, 3).value == 5);
  ++samples;
  assert(separated_or_selection_score({4, 2, 5, 6, 7}, 2, 3).value == 2);
  ++samples;
  assert(subarray_distinct_square_profile({1, 2, 1}).total == 15);
  ++samples;
  assert(subarray_distinct_square_profile({2, 2}).total == 3);
  ++samples;
  assert(
      (window_top_frequency_weight({1, 1, 2, 2, 3, 4, 2, 3}, 6, 2) == std::vector<I>{6, 10, 12}));
  ++samples;
  for (const auto &a : std::vector<std::vector<std::array<int, 2>>>{
           {{2, 1}, {3, 2}, {1, 1}}, {{1, 2}, {3, 2}, {2, 3}, {1, 4}}, {{1, 2}, {1, 2}}}) {
    auto q = two_row_monotone_window(a);
    assert(q.r - q.l == (a.size() == 4 ? 4 : 2));
    ++samples;
  }
  std::cout << checks << " independent checks and " << samples << " LeetCode fixtures\n";
}

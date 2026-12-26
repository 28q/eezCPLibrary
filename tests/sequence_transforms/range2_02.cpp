#include "daily/algorithm/CircularStaircaseAdditions.hpp"
#include "daily/algorithm/FixedWindowAddSubrangeIndex.hpp"
#include "daily/algorithm/AdjacentAndMergeMinimumOr.hpp"
#include "daily/algorithm/AdjacentEqualShiftOrdering.hpp"
#include "daily/algorithm/LastPrefixSumsMonotoneFill.hpp"
#include "daily/algorithm/PeriodicSubsequencePadding.hpp"
#include "daily/algorithm/DeletedComponentSums.hpp"
#include "daily/algorithm/TwoEndedCandidateRemovals.hpp"
#include "daily/algorithm/LeftwardTransferPeak.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using LV = std::vector<L>;
using U = std::uint32_t;
static std::vector<V> words(int n, int k, int off = 0) {
  std::vector<V> w(1);
  while (n--) {
    std::vector<V> f;
    for (auto x : w) {
      x.push_back(0);
      for (int j = 0; j < k; ++j) {
        x.back() = j + off;
        f.push_back(x);
      }
    }
    w.swap(f);
  }
  return w;
}
static U partition(const std::vector<U> &a, int k) {
  int n = int(a.size());
  U ans = ~U{0};
  for (int m = 0; m < (1 << (n - 1)); ++m) {
    int count = 1 + std::popcount(unsigned(m));
    if (n - count > k) {
      continue;
    }
    U acc = 0, g = ~U{0};
    for (int i = 0; i < n; ++i) {
      g &= a[i];
      if (i + 1 == n || (m >> i & 1)) {
        acc |= g;
        g = ~U{0};
      }
    }
    ans = std::min(ans, acc);
  }
  return ans;
}
static V stair(const V &freq) {
  int n = int(freq.size());
  V d(n);
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      d[(i + j) % n] += freq[i] * (j + 1);
    }
  }
  return d;
}
static bool flat(V d, int k, int l, int r) {
  for (int i = l; i + k <= r; ++i) {
    int v = d[i];
    for (int j = i; j < i + k; ++j) {
      d[j] -= v;
    }
  }
  return std::all_of(d.begin() + l, d.begin() + r, [](int x) { return x == 0; });
}
static L component(const V &a, const V &cut) {
  L v = 0, s = 0;
  for (std::size_t i = 0; i < a.size(); ++i) {
    if (cut[i]) {
      v = std::max(v, s);
      s = 0;
    } else {
      s += a[i];
    }
  }
  return std::max(v, s);
}
static V hire(const V &a, int k, int c) {
  V avail(a.size()), ord;
  std::iota(avail.begin(), avail.end(), 0);
  while (k--) {
    int best = -1;
    for (int j = 0; j < int(avail.size()); ++j) {
      if (j < c || j >= int(avail.size()) - c) {
        int i = avail[j];
        if (best < 0 || std::pair(a[i], i) < std::pair(a[avail[best]], avail[best])) {
          best = j;
        }
      }
    }
    ord.push_back(avail[best]);
    avail.erase(avail.begin() + best);
  }
  return ord;
}
static int transfer(const V &a) {
  std::set<V> seen{a};
  std::vector<V> work{a};
  int peak = INT_MAX;
  while (!work.empty()) {
    V u = work.back();
    work.pop_back();
    peak = std::min(peak, *std::max_element(u.begin(), u.end()));
    for (int i = 1; i < int(u.size()); ++i) {
      if (u[i]) {
        V v = u;
        --v[i];
        ++v[i - 1];
        if (seen.insert(v).second) {
          work.push_back(v);
        }
      }
    }
  }
  return peak;
}
static bool lower_nondecreasing_target(const V &a) {
  // Enumerate nondecreasing final arrays and eliminate edge shifts directly.
  int n = int(a.size());
  if (n % 2 == 1) {
    return true;
  }
  for (int m = 0; m <= n * 2;
       ++m) { // targets -m,0,...,0 suffice to enumerate attainable alternating sums
    V q(n);
    q[0] = -m;
    L carry = 0;
    for (int i = 0; i + 1 < n; ++i) {
      carry = q[i] - a[i] - carry;
    }
    if (L(a.back()) + carry == q.back()) {
      return true;
    }
  }
  return false;
}
int main() {
  long long count = 0;
  std::mt19937 rng(2271600);
  for (int n = 1; n <= 5; ++n) {
    auto w = words(n, 3);
    auto possible = std::set<V>();
    for (auto &f : w) {
      auto q = stair(f);
      possible.insert(q);
      auto x = circular_staircase_additions(V(n), q);
      assert(x && *x == LV(f.begin(), f.end()));
      ++count;
    }
    for (int it = 0; it < 300; ++it) {
      V q(n);
      for (auto &x : q) {
        x = rng() % 4;
      }
      auto out = circular_staircase_additions(V(n), q);
      // Inputs are small: either output verifies immediately or enumerate all counts (max per-start
      // <= 3/n).
      bool yes = false;
      for (auto &f : words(n, 4 / n + 1)) {
        if (stair(f) == q) {
          yes = true;
          break;
        }
      }
      assert(bool(out) == yes);
      ++count;
    }
    for (auto a : w) {
      std::vector<U> ua(a.begin(), a.end());
      for (int k = 0; k < n; ++k) {
        auto o = adjacent_and_merge_minimum_or(ua, k);
        assert(o.value == partition(ua, k) && n - int(o.ends.size()) <= k);
        U total = 0;
        int lo = 0;
        for (int hi : o.ends) {
          assert(hi > lo && hi <= n);
          U cur = ~U{0};
          while (lo < hi) {
            cur &= ua[lo++];
          }
          total |= cur;
        }
        assert(lo == n && total == o.value);
        ++count;
      }
      V signed_a = a;
      for (int &x : signed_a) {
        --x;
      }
      auto shifted = adjacent_equal_shift_ordering(signed_a);
      assert(bool(shifted) == lower_nondecreasing_target(signed_a));
      if (shifted) {
        LV result(signed_a.begin(), signed_a.end());
        for (int i = 0; i + 1 < n; ++i) {
          result[i] += (*shifted)[i];
          result[i + 1] += (*shifted)[i];
        }
        assert(std::is_sorted(result.begin(), result.end()));
      }
      ++count;
      for (int k = 1; k <= n + 1; ++k) {
        auto pad = periodic_subsequence_padding(a, k);
        bool ok = false;
        if (k >= n) {
          ok = true;
        } else {
          for (auto &pattern : words(k, 3)) {
            int i = 0;
            for (int t = 0; t < n * k && i < n; ++t) {
              if (pattern[t % k] == a[i]) {
                ++i;
              }
            }
            if (i == n) {
              ok = true;
              break;
            }
          }
        }
        assert(bool(pad) == ok);
        if (pad) {
          assert(pad->length <= L(n) * k);
          for (int i = 0; i < n; ++i) {
            auto pos = pad->retained[i];
            assert(pos >= 0 && pos < pad->length && (i == 0 || pad->retained[i - 1] < pos) &&
                   pad->period[pos % pad->period.size()] == a[i]);
          }
        }
        ++count;
      }
      if (n <= 4) {
        auto q = leftward_transfer_peak(a);
        assert(q.peak == transfer(a));
        LV replay(a.begin(), a.end());
        for (int i = n - 1; i > 0; --i) {
          assert(replay[i] >= q.crossings[i - 1]);
          replay[i] -= q.crossings[i - 1];
          replay[i - 1] += q.crossings[i - 1];
        }
        assert(*std::max_element(replay.begin(), replay.end()) == q.peak);
        ++count;
      }
    }
    for (int z = 0; z < 200; ++z) {
      V a(n), p(n), order(n);
      for (int &x : a) {
        x = int(rng() % 15) - 7;
      }
      for (int &x : p) {
        x = int(rng() % 9) - 4;
      }
      std::iota(order.begin(), order.end(), 0);
      std::shuffle(order.begin(), order.end(), rng);
      auto del = deleted_component_sums(a, order);
      V cut(n);
      for (int j = 0; j < n; ++j) {
        cut[order[j]] = 1;
        assert(del[j] == component(a, cut));
        ++count;
      }
      int steps = rng() % (n + 1), c = 1 + rng() % (n + 2);
      auto rem = two_ended_candidate_removals(a, steps, c);
      auto brute = hire(a, steps, c);
      L sum = 0;
      for (int i : brute) {
        sum += a[i];
      }
      assert(rem.order == brute && rem.total == sum);
      ++count;
      int k = 1 + rng() % (n + 2);
      FixedWindowAddSubrangeIndex ix(p, a, k);
      V diff(n);
      for (int i = 0; i < n; ++i) {
        diff[i] = a[i] - p[i];
      }
      for (int l = 0; l <= n; ++l) {
        for (int r = l; r <= n; ++r) {
          assert(ix.reachable(l, r) == flat(diff, k, l, r));
          ++count;
        }
      }
    }
    // Exhaust all observed prefixes with total values from [-2,2] and compare to sorted
    // completions.
    for (int k = 1; k <= n; ++k) {
      std::set<V> sums;
      V prefix(n);
      auto enumerate = [&](auto &&self, int i, int lo, int s) -> void {
        if (i == n) {
          sums.emplace(prefix.end() - k, prefix.end());
          return;
        }
        for (int x = lo; x <= 4; ++x) {
          prefix[i] = s + x;
          self(self, i + 1, x, s + x);
        }
      };
      enumerate(enumerate, 0, -4, 0);
      for (auto s : words(k, 5, -2)) {
        auto got = last_prefix_sums_monotone_fill(n, s);
        assert(bool(got) == sums.count(s));
        if (got) {
          assert(std::is_sorted(got->begin(), got->end()));
          LV ps = *got;
          std::partial_sum(ps.begin(), ps.end(), ps.begin());
          assert(std::equal(s.begin(), s.end(), ps.end() - k));
        }
        ++count;
      }
    }
  }

  std::cout << count << " range edit 02 oracle comparisons passed\n";
}

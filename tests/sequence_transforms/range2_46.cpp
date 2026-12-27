#include "daily/algorithm/EqualSumSplitWithThreeOmissions.hpp"
#include "daily/algorithm/ActivationRunLastTimes.hpp"
#include "daily/algorithm/EqualXorAdjacentPairSplits.hpp"
#include "daily/algorithm/FaceRunCappedRollCounts.hpp"
#include "daily/algorithm/ReversalVariationMaximum.hpp"
#include "daily/algorithm/BalancedTwoRowIntervalSelections.hpp"
#include "daily/algorithm/AdditiveTripleSubsequence.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint64_t;
int main() {
  std::mt19937 gen(460233);
  int checks = 0, samples = 0;
  for (int t = 0; t < 1350; ++t) {
    int n = gen() % 11;
    V a(n), b(n);
    for (int &i : a) {
      i = int(gen() % 9) - 4;
    }
    for (int &i : b) {
      i = int(gen() % 9) - 4;
    }
    auto sum = [&](int l, int r) { return std::accumulate(a.begin() + l, a.begin() + r, I(0)); };
    std::set<std::array<int, 3>> eq;
    for (int i = 1; i < n; i++) {
      for (int j = i + 2; j < n; j++) {
        for (int k = j + 2; k + 1 < n; k++) {
          if (sum(0, i) == sum(i + 1, j) && sum(0, i) == sum(j + 1, k) &&
              sum(0, i) == sum(k + 1, n)) {
            eq.insert({i, j, k});
          }
        }
      }
    }
    auto cuts = equal_sum_split_with_three_omissions(a);
    assert(bool(cuts) == !eq.empty() && (!cuts || eq.contains(*cuts)));
    ++checks;
    V order(n), last(n + 1, -1), act(n);
    std::iota(order.begin(), order.end(), 0);
    std::shuffle(order.begin(), order.end(), gen);
    for (int i = 0; i < n; i++) {
      act[order[i]] = 1;
      int len = 0;
      for (int j = 0; j <= n; j++) {
        if (j < n && act[j]) {
          ++len;
        } else if (len) {
          last[len] = i + 1;
          len = 0;
        }
      }
    }
    assert(last == activation_run_last_times(order));
    checks += n;
    std::vector<std::uint32_t> ux;
    for (int z : a) {
      ux.push_back(std::uint32_t(z));
    }
    std::vector<U> ec(n);
    for (int r = 0; r < n; r++) {
      for (int l = 0; l <= r; l++) {
        for (int m = l + 1; m <= r; m++) {
          std::uint32_t x = 0, y = 0;
          for (int i = l; i < m; i++) {
            x ^= ux[i];
          }
          for (int i = m; i <= r; i++) {
            y ^= ux[i];
          }
          if (x == y) {
            ++ec[r];
          }
        }
      }
    }
    assert(ec == equal_xor_adjacent_pair_splits(ux));
    checks += n;
    I best = 0;
    std::pair<int, int> sel{0, 0};
    auto cost = [](const V &x) {
      I v = 0;
      for (int i = 1; i < int(x.size()); i++) {
        v += std::abs(I(x[i]) - x[i - 1]);
      }
      return v;
    };
    best = cost(a);
    for (int l = 0; l < n; l++) {
      for (int r = l + 1; r <= n; r++) {
        auto x = a;
        std::reverse(x.begin() + l, x.begin() + r);
        I v = cost(x);
        if (v > best) {
          best = v;
          sel = {l, r};
        }
      }
    }
    auto rp = reversal_variation_maximum(a);
    assert(rp.variation == best && (std::pair{rp.l, rp.r} == sel));
    ++checks;
    V expected(n);
    for (int l = 0; l < n; l++) {
      for (int r = l; r < n; r++) {
        for (int m = 0; m < (1 << (r - l + 1)); m++) {
          int z = 0;
          for (int j = l; j <= r; j++) {
            z += (m >> (j - l) & 1) ? a[j] : -b[j];
          }
          if (!z) {
            ++expected[r];
          }
        }
      }
    }
    assert(expected == balanced_two_row_interval_selections(a, b));
    checks += n;
    int longest = 0;
    for (int m = 0; m < (1 << n); m++) {
      V seq;
      for (int i = 0; i < n; i++) {
        if (m >> i & 1) {
          seq.push_back(a[i]);
        }
      }
      bool ok = seq.size() >= 3;
      for (int i = 2; i < int(seq.size()); i++) {
        if (seq[i - 2] + seq[i - 1] != seq[i]) {
          ok = false;
        }
      }
      if (ok) {
        longest = std::max(longest, int(seq.size()));
      }
    }
    auto f = additive_triple_subsequence(a);
    assert(int(f.size()) == longest);
    for (int i = 0; i < int(f.size()); i++) {
      assert(f[i] >= 0 && f[i] < n && (i == 0 || f[i - 1] < f[i]));
      if (i >= 2) {
        assert(a[f[i - 2]] + a[f[i - 1]] == a[f[i]]);
      }
    }
    ++checks;
  }
  for (int t = 0; t < 500; t++) {
    int n = gen() % 8, faces = gen() % 5;
    V cap(faces);
    for (int &z : cap) {
      z = gen() % 5;
    }
    V ending(faces);
    int total = 0;
    auto fill = [&](auto &&self, int pos, int last, int run) -> void {
      if (pos == n) {
        if (last >= 0) {
          ++ending[last];
        }
        ++total;
        return;
      }
      for (int j = 0; j < faces; j++) {
        int k = last == j ? run + 1 : 1;
        if (k <= cap[j]) {
          self(self, pos + 1, j, k);
        }
      }
    };
    fill(fill, 0, -1, 0);
    auto q = face_run_capped_roll_counts(n, cap);
    assert(q.total == total && q.ending == ending);
    ++checks;
  }
  bool bad = false;
  try {
    activation_run_last_times({0, 0});
  } catch (const std::invalid_argument &) {
    bad = true;
  }
  assert(bad);
  assert(balanced_two_row_interval_selections({0}, {0}) == V{2});
  auto group = [](V a, int k) {
    for (int &x : a) {
      --x;
    }
    return activation_run_last_times(a)[k];
  };
  assert(group({3, 5, 1, 2, 4}, 1) == 4);
  assert(group({3, 1, 5, 4, 2}, 2) == -1);
  samples += 2;
  auto total = [](std::vector<std::uint32_t> a) {
    auto v = equal_xor_adjacent_pair_splits(a);
    return std::accumulate(v.begin(), v.end(), U(0));
  };
  assert(total({2, 3, 1, 6, 7}) == 4 && total({1, 1, 1, 1, 1}) == 10);
  samples += 2;
  assert(face_run_capped_roll_counts(2, {1, 1, 2, 2, 2, 3}).total == 34);
  assert(face_run_capped_roll_counts(2, {1, 1, 1, 1, 1, 1}).total == 30);
  assert(face_run_capped_roll_counts(3, {1, 1, 1, 2, 2, 3}).total == 181);
  samples += 3;
  assert(reversal_variation_maximum({2, 3, 1, 5, 4}).variation == 10);
  assert(reversal_variation_maximum({2, 4, 9, 24, 2, 1, 10}).variation == 68);
  samples += 2;
  assert(additive_triple_subsequence({1, 2, 3, 4, 5, 6, 7, 8}).size() == 5 &&
         additive_triple_subsequence({1, 3, 7, 11, 12, 14, 18}).size() == 3);
  samples += 2;
  std::cout << checks << " independent comparisons and " << samples << " LeetCode fixtures\n";
}

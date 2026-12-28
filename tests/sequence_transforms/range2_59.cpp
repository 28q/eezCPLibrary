#include "daily/algorithm/EqualPairThresholdEnds.hpp"
#include "daily/algorithm/SuffixOrSaturationWidths.hpp"
#include "daily/algorithm/DistinctDivisibilityBudgetWindows.hpp"
#include "daily/algorithm/SeparatedCoprimeRollSequences.hpp"
#include "daily/algorithm/SubsequenceSumUnionBits.hpp"
#include "daily/algorithm/LowerBoundedLabeledBipartitions.hpp"
#include "daily/algorithm/ForwardJumpEndpointScores.hpp"
#include "daily/algorithm/UnequispacedThreeColorTriplets.hpp"
#include <algorithm>
#include <cassert>
#include <functional>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::vector<std::uint32_t>;
using I = std::int64_t;
int main() {
  int checks = 0, official = 0;
  std::mt19937 g(59223);
  for (int trial = 0; trial < 1500; ++trial) {
    int n = g() % 11;
    V a(n);
    U b(n);
    for (int i = 0; i < n; ++i) {
      a[i] = int(g() % 9) - 4;
      b[i] = g() % 512;
    }
    int k = g() % 13, p = 1 + g() % 6;
    auto w = equal_pair_threshold_ends(a, k);
    auto orw = suffix_or_saturation_widths(b);
    I total = 0;
    std::set<V> distinct;
    for (int l = 0; l < n; ++l) {
      int end = -1, pairs = 0, mul = 0;
      std::uint32_t best = 0, cur = 0;
      int olen = 1;
      for (int j = l; j < n; ++j) {
        best |= b[j];
      }
      for (int r = l; r < n; ++r) {
        cur |= b[r];
        if (cur < best) {
          olen = r - l + 2;
        }
        for (int q = l; q < r; ++q) {
          pairs += a[q] == a[r];
        }
        if (pairs >= k) {
          ++total;
          if (end < 0) {
            end = r + 1;
          }
        }
        mul += a[r] % p == 0;
        if (mul <= k) {
          distinct.insert(V(a.begin() + l, a.begin() + r + 1));
        }
      }
      assert(w.first_end[l] == end && orw[l] == olen);
      checks += 2;
    }
    assert(w.count == total && distinct_divisibility_budget_windows(a, k, p) == I(distinct.size()));
    checks += 2;
    int left = g() % 15, right = g() % 15;
    V fees;
    for (int x : a) {
      fees.push_back(x + 4);
    }
    auto allcost = std::accumulate(fees.begin(), fees.end(), 0);
    int valid = 0;
    std::uint64_t united = 0;
    I best[2] = {-100000, -100000};
    if (!n) {
      best[0] = best[1] = 0;
    }
    for (int mask = 0; mask < (1 << n); ++mask) {
      int used = 0;
      std::uint64_t bits = 0;
      std::vector<int> path;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          used += fees[i];
          bits += b[i];
          path.push_back(i);
        }
      }
      united |= bits;
      valid += used >= left && allcost - used >= right;
      if (path.empty() || path.front() != 0 || path.back() != n - 1) {
        continue;
      }
      I sc[2] = {};
      for (std::size_t i = 1; i < path.size(); ++i) {
        int l = path[i - 1], r = path[i];
        sc[0] += I(r - l) * a[l];
        sc[1] += I(r - l) * a[r];
      }
      for (int q = 0; q < 2; ++q) {
        best[q] = std::max(best[q], sc[q]);
      }
    }
    assert(subsequence_sum_union_bits(b) == united &&
           lower_bounded_labeled_bipartitions(fees, left, right) == valid);
    checks += 2;
    for (int mode = 0; mode < 2; ++mode) {
      auto path = forward_jump_endpoint_scores(a, mode);
      assert(best[mode] == path.score);
      I replay = 0;
      if (n) {
        assert(path.positions.front() == 0 && path.positions.back() == n - 1);
      } else {
        assert(path.positions.empty());
      }
      for (std::size_t t = 1; t < path.positions.size(); ++t) {
        int l = path.positions[t - 1], r = path.positions[t];
        assert(r > l);
        replay += I(r - l) * a[mode ? r : l];
      }
      assert(replay == path.score);
      ++checks;
    }
    V col(n);
    for (auto &x : col) {
      x = g() % 3;
    }
    std::vector<I> triple(n);
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j < n; ++j) {
        for (int t = j + 1; t < n; ++t) {
          if (col[i] != col[j] && col[i] != col[t] && col[j] != col[t] && j - i != t - j) {
            ++triple[j];
          }
        }
      }
    }
    assert(unequispaced_three_color_triplets(col) == triple);
    ++checks;
  }
  for (int n = 0; n <= 10; ++n) {
    int ct = 0;
    V seq;
    std::function<void()> rec = [&] {
      if (int(seq.size()) == n) {
        ++ct;
        return;
      }
      for (int f = 1; f <= 6; ++f) {
        if (!seq.empty() && (std::gcd(seq.back(), f) != 1 || seq.back() == f)) {
          continue;
        }
        if (seq.size() >= 2 && seq[seq.size() - 2] == f) {
          continue;
        }
        seq.push_back(f);
        rec();
        seq.pop_back();
      }
    };
    rec();
    assert(separated_coprime_roll_sequences(n) == ct);
    ++checks;
  }
  auto sample = [&](bool v) {
    assert(v);
    ++official;
  };
  sample(distinct_divisibility_budget_windows({2, 3, 3, 2, 2}, 2, 2) == 11);
  sample(distinct_divisibility_budget_windows({1, 2, 3, 4}, 4, 1) == 10);
  sample(separated_coprime_roll_sequences(4) == 184);
  sample(separated_coprime_roll_sequences(2) == 22);
  sample(suffix_or_saturation_widths({1, 0, 2, 1, 3}) == V({3, 3, 2, 2, 1}));
  sample(suffix_or_saturation_widths({1, 2}) == V({2, 1}));
  sample(equal_pair_threshold_ends({1, 1, 1, 1, 1}, 10).count == 1);
  sample(equal_pair_threshold_ends({3, 1, 4, 3, 2, 2, 4}, 2).count == 4);
  sample(lower_bounded_labeled_bipartitions({1, 2, 3, 4}, 4, 4) == 6);
  sample(lower_bounded_labeled_bipartitions({3, 3, 3}, 4, 4) == 0);
  sample(lower_bounded_labeled_bipartitions({6, 6}, 2, 2) == 2);
  sample(forward_jump_endpoint_scores({1, 3, 1, 5}).score == 7);
  sample(forward_jump_endpoint_scores({4, 3, 1, 3, 2}).score == 16);
  auto rgb = unequispaced_three_color_triplets({0, 0, 1, 2});
  sample(std::accumulate(rgb.begin(), rgb.end(), I(0)) == 1);
  assert(subsequence_sum_union_bits({0xffffffffu, 0xffffffffu}) == 0x1ffffffffull);
  ++checks;
  std::cout << checks << " independent checks; " << official << " official samples\n";
}

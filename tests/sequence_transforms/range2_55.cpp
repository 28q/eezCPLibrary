#include "daily/algorithm/DistinctRewardPartition.hpp"
#include "daily/algorithm/ContainedSubarrayTotal.hpp"
#include "daily/algorithm/FourColorPrecedenceWords.hpp"
#include "daily/algorithm/DyadicBalancedAllocation.hpp"
#include "daily/algorithm/OrderedPhaseSegmentAssignment.hpp"
#include "daily/algorithm/CircularResidueDestinations.hpp"
#include "daily/algorithm/LabeledGapErasureList.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
using U = std::uint64_t;
int main() {
  int checks = 0, samples = 0;
  std::mt19937 g(557771);
  for (int t = 0; t < 620; ++t) {
    int n = 1 + g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 9) - 4;
    }
    int k = 1 + g() % n;
    std::vector<V> scores(k, V(n));
    for (auto &v : scores) {
      for (int &x : v) {
        x = int(g() % 15) - 7;
      }
    }
    int b1 = -1, b2 = -100000;
    for (int m = 0; m < 1 << (n - 1); ++m) {
      if (std::popcount(unsigned(m)) == k - 1) {
        int d = 0, s = 0, row = 0;
        std::set<int> f;
        for (int i = 0; i < n; ++i) {
          f.insert(a[i]);
          s += scores[row][i];
          if (i + 1 == n || (m >> i & 1)) {
            d += int(f.size());
            f.clear();
            ++row;
          }
        }
        b1 = std::max(b1, d);
        b2 = std::max(b2, s);
      }
    }
    auto z = distinct_reward_partition(a, k);
    auto q = ordered_phase_segment_assignment(scores);
    assert(z && q && z->score == b1 && q->score == b2);
    int p = 0, rs = 0;
    for (int j : z->ends) {
      assert(j > p && j <= n);
      rs += int(std::set<int>(a.begin() + p, a.begin() + j).size());
      p = j;
    }
    assert(rs == b1 && p == n);
    p = rs = 0;
    for (int i = 0; i < k; ++i) {
      assert(q->ends[i] > p && q->ends[i] <= n);
      for (int j = p; j < q->ends[i]; ++j) {
        rs += scores[i][j];
      }
      p = q->ends[i];
    }
    assert(rs == b2 && p == n);
    checks += 2;
    ContainedSubarrayTotal idx(a);
    for (int l = 0; l <= n; ++l) {
      for (int r = l; r <= n; ++r) {
        I v = 0;
        for (int i = l; i < r; ++i) {
          for (int j = i; j < r; ++j) {
            v += std::accumulate(a.begin() + i, a.begin() + j + 1, I(0));
          }
        }
        assert(idx.total(l, r) == v);
        ++checks;
      }
    }
    int mod = 1 + g() % 7, res = int(g() % 11) - 5;
    auto sol = circular_residue_destinations(a, mod, res);
    for (int i = 0; i < n; ++i) {
      int c = 0, v = 0;
      for (int j = 1; j < n; ++j) {
        v += a[(i + j - 1) % n];
        c += (v - res) % mod == 0;
      }
      assert(c == sol[i]);
      ++checks;
    }
  }
  for (int a = 0; a < 4; ++a) {
    for (int b = 0; b < 4; ++b) {
      for (int c = 0; c < 4; ++c) {
        for (int d = 0; d < 4; ++d) {
          V v;
          for (auto [k, m] : std::vector<std::pair<int, int>>{{0, a}, {1, b}, {2, c}, {3, d}}) {
            v.insert(v.end(), m, k);
          }
          int ways = 0;
          do {
            bool ok = true;
            for (int i = 0; i < int(v.size()); ++i) {
              for (int j = i + 1; j < int(v.size()); ++j) {
                if ((v[i] == 2 && v[j] == 0) || (v[i] == 3 && (v[j] == 0 || v[j] == 1))) {
                  ok = false;
                }
              }
            }
            ways += ok;
          } while (std::next_permutation(v.begin(), v.end()));
          assert(four_color_precedence_words(a, b, c, d) == ways);
          ++checks;
        }
      }
    }
  }
  for (int d = 0; d < 7; ++d) {
    for (U total = 0; total < 45; ++total) {
      DyadicBalancedAllocation a(d, total);
      std::vector<U> b;
      for (U i = 0; i < a.size(); ++i) {
        b.push_back(a.at(i));
      }
      U spread = 0;
      for (int j = d; j >= 0; --j) {
        auto [lo, hi] = std::minmax_element(b.begin(), b.end());
        spread = std::max(spread, *hi - *lo);
        for (int i = 0; i < int(b.size()); ++i) {
          assert(a.subtree_sum(j, U(i)) == b[i]);
          ++checks;
        }
        std::vector<U> next;
        for (std::size_t i = 0; i + 1 < b.size(); i += 2) {
          next.push_back(b[i] + b[i + 1]);
        }
        if (!j) {
          assert(b[0] == total);
        }
        b.swap(next);
      }
      assert(spread == U(a.optimum_spread()) && spread == (total % a.size() != 0));
    }
  }
  for (int rep = 0; rep < 220; ++rep) {
    V a{0};
    LabeledGapErasureList s;
    for (int j = 1; j <= 80; ++j) {
      if (a.size() < 2 || g() % 3) {
        int pos = g() % a.size();
        s.insert_after(a[pos], j);
        a.insert(a.begin() + pos + 1, j);
      } else {
        int p = g() % a.size(), q = g() % a.size();
        auto z = s.erase_between(a[p], a[q]);
        if (p > q) {
          std::swap(p, q);
        }
        int sum = 0;
        for (int i = p + 1; i < q; ++i) {
          sum += a[i];
          assert(!s.contains(a[i]));
        }
        assert(z.count == std::max(0, q - p - 1) && z.sum == sum);
        if (q > p) {
          a.erase(a.begin() + p + 1, a.begin() + q);
        }
      }
      ++checks;
    }
  }
  assert(!distinct_reward_partition({1}, 2) && distinct_reward_partition({}, 0)->score == 0);
  assert(!ordered_phase_segment_assignment({V{}, V{}}));
  auto large = DyadicBalancedAllocation(63, std::numeric_limits<U>::max());
  assert(large.at(0) == 2 && large.at(large.size() - 1) == 1);
  {
    assert(distinct_reward_partition({3, 1, 4, 1, 5}, 3)->score == 5);
  }
  ++samples;
  {
    assert(distinct_reward_partition({2, 5, 6, 4, 4, 1, 1, 3, 1, 4}, 3)->score == 9);
  }
  ++samples;
  {
    ContainedSubarrayTotal idx({2, 1, 3, 3, 1});
    assert(idx.total(1, 4) == 24);
    assert(idx.total(0, 4) == 44);
    assert(idx.total(0, 5) == 74);
    assert(idx.total(2, 3) == 3);
  }
  ++samples;
  {
    assert(four_color_precedence_words(1, 1, 1, 1) == 5);
  }
  ++samples;
  {
    assert(four_color_precedence_words(1, 2, 4, 8) == 2211);
  }
  ++samples;
  {
    assert(four_color_precedence_words(834150, 21994, 467364, 994225) == 947921688);
  }
  ++samples;
  {
    DyadicBalancedAllocation a(1, 11);
    assert(a.optimum_spread() == 1);
    U sum = 0;
    for (U j = 0; j < a.size(); ++j) {
      sum += a.at(j);
    }
    assert(sum == 11);
  }
  ++samples;
  {
    DyadicBalancedAllocation a(3, 56);
    assert(a.optimum_spread() == 0);
    U sum = 0;
    for (U j = 0; j < a.size(); ++j) {
      sum += a.at(j);
    }
    assert(sum == 56);
  }
  ++samples;
  {
    assert(ordered_phase_segment_assignment({{1, 4, 2, 4, 3}, {2, 3, 4, 2, 2}, {3, 2, 4, 4, 3}})
               ->score == 16);
  }
  ++samples;
  {
    assert(ordered_phase_segment_assignment({{1, 1, 1}, {1, 1, 1}, {1, 1, 1}})->score == 3);
  }
  ++samples;
  {
    assert(ordered_phase_segment_assignment(
               {{2, 10, 7, 7, 7, 11}, {5, 7, 9, 10, 9, 12}, {6, 6, 7, 10, 12, 7}})
               ->score == 50);
  }
  ++samples;
  {
    auto z = circular_residue_destinations({2, 1, 4, 3}, 3);
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 4);
  }
  ++samples;
  {
    auto z = circular_residue_destinations({1, 1}, 1000000);
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 0);
  }
  ++samples;
  {
    auto z = circular_residue_destinations({9, 9, 8, 2, 4, 4, 3, 5, 3}, 5);
    assert(std::accumulate(z.begin(), z.end(), I(0)) == 11);
  }
  ++samples;
  {
    LabeledGapErasureList s;
    s.insert_after(0, 1);
    s.insert_after(1, 2);
    s.insert_after(0, 3);
    assert(s.erase_between(2, 3).sum == 1);
    s.insert_after(2, 5);
    assert(s.erase_between(0, 5).sum == 5);
  }
  ++samples;
  {
    LabeledGapErasureList s;
    s.insert_after(0, 1);
    assert(s.erase_between(0, 1).sum == 0);
  }
  ++samples;
  {
    LabeledGapErasureList s;
    s.insert_after(0, 1);
    s.insert_after(1, 2);
    assert(s.erase_between(0, 2).sum == 1);
    assert(s.erase_between(0, 2).sum == 0);
    s.insert_after(0, 5);
    s.insert_after(5, 6);
    assert(s.erase_between(0, 5).sum == 0);
    assert(s.erase_between(2, 6).sum == 0);
    s.insert_after(6, 9);
    s.insert_after(9, 10);
  }
  ++samples;
  std::cout << checks << " independent checks and " << samples << " official samples passed\n";
}

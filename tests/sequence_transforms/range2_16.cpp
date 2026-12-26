#include "daily/algorithm/IsolatedIntersectingIntervalPairs.hpp"
#include "daily/algorithm/CoverageDepthPruning.hpp"
#include "daily/algorithm/SelectableIntervalSpread.hpp"
#include "daily/algorithm/AntennaRadiusCover.hpp"
#include "daily/algorithm/NoConsecutiveSkipStatistics.hpp"
#include "daily/algorithm/NoLossCyclicMovePlan.hpp"
#include "daily/algorithm/TwoEndReplacementSum.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using E = std::pair<int, int>;
static bool pairs_ok(const std::vector<E> &ranges, int mask) {
  for (int j = 0; j < (int)ranges.size(); ++j) {
    if (mask >> j & 1) {
      int intersect = 0;
      for (int i = 0; i < (int)ranges.size(); ++i) {
        if (i != j && (mask >> i & 1) &&
            std::max(ranges[j].first, ranges[i].first) <=
                std::min(ranges[j].second, ranges[i].second)) {
          ++intersect;
        }
      }
      if (intersect != 1) {
        return false;
      }
    }
  }
  return true;
}
static int antennas(int m, const std::vector<E> &a) {
  if (!m) {
    return 0;
  }
  if (a.empty()) {
    return INT_MAX;
  }
  int best = m;
  auto rec = [&](auto &&self, int k, unsigned covered, int cost) -> void {
    if (cost >= best) {
      return;
    }
    if (k == (int)a.size()) {
      if (covered == ((1u << m) - 1)) {
        best = cost;
      }
      return;
    }
    auto [x, s] = a[k];
    for (int z = s; z <= std::max(s, m); ++z) {
      auto mask = covered;
      for (int j = 0; j < m; ++j) {
        if (std::abs(j - x) <= z) {
          mask |= 1u << j;
        }
      }
      self(self, k + 1, mask, cost + z - s);
    }
  };
  rec(rec, 0, 0, 0);
  return best;
}
static int janken(const V &a, int i = 0, int last = -1) {
  if (i == (int)a.size()) {
    return 0;
  }
  int best = INT_MIN;
  for (int s = 0; s < 3; ++s) {
    if (s != last) {
      if (s == a[i]) {
        best = std::max(best, janken(a, i + 1, s));
      } else if (s == (a[i] + 1) % 3) {
        best = std::max(best, 1 + janken(a, i + 1, s));
      }
    }
  }
  return best;
}
int main() {
  std::mt19937 gen(167521);
  int cnt = 0;
  for (int rep = 0; rep < 510; ++rep) {
    int n = gen() % 9, m = gen() % 8;
    std::vector<E> seg(n);
    for (auto &[l, r] : seg) {
      l = int(gen() % 9) - 4;
      r = int(gen() % 9) - 4;
      if (l > r) {
        std::swap(l, r);
      }
    }
    int pairs = 0, k = gen() % 5, prune = n;
    for (int mask = 0; mask < (1 << n); ++mask) {
      int used = std::popcount((unsigned)mask);
      if (pairs_ok(seg, mask)) {
        pairs = std::max(pairs, used / 2);
      }
      bool ok = true;
      for (int t = -4; t <= 4; ++t) {
        int height = 0;
        for (int i = 0; i < n; ++i) {
          if ((mask >> i & 1) && seg[i].first <= t && t <= seg[i].second) {
            ++height;
          }
        }
        ok &= height <= k;
      }
      if (ok) {
        prune = std::min(prune, n - used);
      }
    }
    auto got = isolated_intersecting_interval_pairs(seg);
    int chosen = 0;
    for (auto [i, j] : got) {
      assert(i != j && !(chosen >> i & 1) && !(chosen >> j & 1));
      assert(std::max(seg[i].first, seg[j].first) <= std::min(seg[i].second, seg[j].second));
      chosen |= (1 << i) | (1 << j);
    }
    assert((int)got.size() == pairs && pairs_ok(seg, chosen));
    ++cnt;
    auto dropped = coverage_depth_pruning(seg, k);
    assert((int)dropped.size() == prune);
    for (int t = -4; t <= 4; ++t) {
      int d = 0;
      for (int i = 0; i < n; ++i) {
        if (!std::binary_search(dropped.begin(), dropped.end(), i) && seg[i].first <= t &&
            t <= seg[i].second) {
          ++d;
        }
      }
      assert(d <= k);
    }
    ++cnt;
    V a(n);
    for (int &x : a) {
      x = int(gen() % 17) - 8;
    }
    std::vector<E> edits;
    if (n) {
      for (int i = 0; i < m; ++i) {
        int l = gen() % n, r = l + 1 + gen() % (n - l);
        edits.emplace_back(l, r);
      }
    }
    L widest = 0;
    for (int mask = 0; mask < (1 << (int)edits.size()); ++mask) {
      V v = a;
      for (int i = 0; i < (int)edits.size(); ++i) {
        if (mask >> i & 1) {
          auto [l, r] = edits[i];
          for (int j = l; j < r; ++j) {
            --v[j];
          }
        }
      }
      if (n) {
        widest = std::max(widest, L(*std::max_element(v.begin(), v.end())) -
                                      *std::min_element(v.begin(), v.end()));
      }
    }
    auto spread = selectable_interval_spread(a, edits);
    assert(spread.spread == widest);
    if (n) {
      V v = a;
      for (int i : spread.selected) {
        for (int j = edits[i].first; j < edits[i].second; ++j) {
          --v[j];
        }
      }
      assert(v[spread.high] - v[spread.low] == widest);
    }
    ++cnt;
    std::vector<E> ants;
    if (m) {
      for (int i = 0; i < n % 5; ++i) {
        ants.emplace_back(gen() % m, gen() % 4);
      }
    }
    auto cover = antenna_radius_cover(m, ants);
    auto cost = antennas(m, ants);
    assert(bool(cover) == (cost != INT_MAX));
    if (cover) {
      int increase = 0;
      for (int i = 0; i < (int)ants.size(); ++i) {
        assert(cover->radius[i] >= ants[i].second);
        increase += cover->radius[i] - ants[i].second;
      }
      assert(cover->cost == cost && increase == cost);
      for (int j = 0; j < m; ++j) {
        bool seen = false;
        for (int i = 0; i < (int)ants.size(); ++i) {
          seen |= std::abs(j - ants[i].first) <= cover->radius[i];
        }
        assert(seen);
      }
    }
    ++cnt;
    if (n) {
      int med = INT_MIN;
      long double avg = -1e20L;
      for (int mask = 1; mask < (1 << n); ++mask) {
        bool ok = true;
        for (int i = 1; i < n; ++i) {
          if (!(mask >> (i - 1) & 3)) {
            ok = false;
          }
        }
        if (!ok) {
          continue;
        }
        V v;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            v.push_back(a[i]);
          }
        }
        std::sort(v.begin(), v.end());
        med = std::max(med, v[(v.size() - 1) / 2]);
        avg = std::max(avg, static_cast<long double>(std::accumulate(v.begin(), v.end(), L(0))) /
                                v.size());
      }
      auto stats = no_consecutive_skip_statistics(a);
      assert(med == stats.median && std::abs(avg - stats.average) < 1e-10L);
      auto replay = [&](const V &ids) {
        assert(!ids.empty() && std::is_sorted(ids.begin(), ids.end()));
        V v;
        int prior = -1;
        for (int i : ids) {
          assert(i > prior && i <= prior + 2);
          prior = i;
          v.push_back(a[i]);
        }
        assert(prior >= n - 2);
        return v;
      };
      auto v = replay(stats.median_indices);
      std::sort(v.begin(), v.end());
      assert(v[(v.size() - 1) / 2] == med);
      auto w = replay(stats.average_indices);
      assert(std::abs((long double)std::accumulate(w.begin(), w.end(), L(0)) / w.size() - avg) <
             1e-10L);
      ++cnt;
    }
    V opp(n);
    for (int &x : opp) {
      x = gen() % 3;
    }
    auto game = no_loss_cyclic_move_plan(opp);
    assert(game.wins == janken(opp));
    int wins = 0, last = -1;
    for (int i = 0; i < n; ++i) {
      int s = game.moves[i];
      assert(s != last && (s == opp[i] || s == (opp[i] + 1) % 3));
      wins += s != opp[i];
      last = s;
    }
    assert(wins == game.wins);
    ++cnt;
    V left(n), right(n);
    for (int &x : left) {
      x = int(gen() % 19) - 9;
    }
    for (int &x : right) {
      x = int(gen() % 19) - 9;
    }
    for (int variant = 0; variant < 2; ++variant) {
      int v = int(gen() % 15) - 7, w = int(gen() % 15) - 7;
      if (variant) {
        left.assign(n, v);
        right.assign(n, w);
      }
      L best = LLONG_MAX;
      for (int f = 0; f <= n; ++f) {
        for (int to = 0; to <= n; ++to) {
          V z = a;
          for (int i = 0; i < f; ++i) {
            z[i] = left[i];
          }
          for (int i = to; i < n; ++i) {
            z[i] = right[i];
          }
          best = std::min(best, std::accumulate(z.begin(), z.end(), L(0)));
        }
      }
      auto ans =
          variant ? two_end_replacement_sum(a, v, w) : two_end_replacement_sum(a, left, right);
      assert(ans.sum == best && ans.prefix_length <= ans.suffix_begin);
      L total = 0;
      for (int i = 0; i < n; ++i) {
        total += i < ans.prefix_length ? left[i] : i >= ans.suffix_begin ? right[i] : a[i];
      }
      assert(total == best);
      ++cnt;
    }
  }
  assert((antenna_radius_cover(5, {{1, 0}, {4, INT_MAX}})->cost == 0));
  assert(isolated_intersecting_interval_pairs({{INT_MIN, INT_MIN}, {INT_MIN, INT_MIN}}).size() ==
         1);
  assert(selectable_interval_spread({INT_MIN, INT_MAX}, {{0, 1}}).spread == 4294967296LL);
  cnt += 3;
  /* ABC236E sample 1 */ {
    auto w = no_consecutive_skip_statistics({2, 1, 2, 1, 1, 10});
    assert(w.median == 2 && std::abs(w.average - (4L)) < 1e-4L);
  }
  ++cnt;
  /* ABC236E sample 2 */ {
    auto w = no_consecutive_skip_statistics({3, 1, 4, 1, 5, 9, 2});
    assert(w.median == 4 && std::abs(w.average - (5.250000000L)) < 1e-4L);
  }
  ++cnt;
  /* ABC365D sample 1 */ assert(no_loss_cyclic_move_plan({1, 0, 2, 2, 0, 2}).wins == 5);
  ++cnt;
  /* ABC365D sample 2 */ assert(no_loss_cyclic_move_plan({2, 2, 2, 2, 2, 2, 2, 2, 2, 2}).wins == 5);
  ++cnt;
  /* ABC365D sample 3 */ assert(no_loss_cyclic_move_plan({2, 1, 0, 1, 2, 0, 0, 0, 0, 0, 1, 1,
                                                          0, 1, 0, 1, 2, 2, 0, 2, 1, 0, 2, 2})
                                    .wins == 18);
  ++cnt;
  /* ABC263D sample 1 */ assert(two_end_replacement_sum({5, 5, 0, 6, 3}, 4, 3).sum == 14);
  ++cnt;
  /* ABC263D sample 2 */ assert(two_end_replacement_sum({1, 2, 3, 4}, 10, 10).sum == 10);
  ++cnt;
  /* ABC263D sample 3 */ assert(
      two_end_replacement_sum({9, -6, 10, -1, 2, 10, -1, 7, -15, 5}, -5, -3).sum == -58);
  ++cnt;
  std::cout << cnt << " range edit 16 oracle comparisons passed\n";
}

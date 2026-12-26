#include "daily/algorithm/ParallelNeighborThresholdErasure.hpp"
#include "daily/algorithm/MandatoryCooldownWorkdays.hpp"
#include "daily/algorithm/BlankGapStampWidth.hpp"
#include "daily/algorithm/SkipSetAddStream.hpp"
#include "daily/algorithm/CircularNeighborFeedCover.hpp"
#include "daily/algorithm/AdjacentSumLuckyLabels.hpp"
#include "daily/algorithm/RepeatingThresholdPackages.hpp"
#include "daily/algorithm/RewardedRunResetSequence.hpp"
#include "daily/algorithm/RankWeightedRetention.hpp"
#include "daily/algorithm/RampedAdditionMexTimeline.hpp"
#include "daily/algorithm/CompressedAccelerationPeak.hpp"
#include "daily/algorithm/BundleRatioOfferBlocks.hpp"
#include "daily/algorithm/StableSortTailQueue.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
#include <numeric>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using II = std::pair<int, int>;
static bool work(const std::vector<bool> &a, int m, int k, int rest) {
  if (std::popcount((unsigned)m) != k) {
    return false;
  }
  int prev = -100;
  for (int i = 0; i < (int)a.size(); ++i) {
    if (m >> i & 1) {
      if (i - prev <= rest || !a[i]) {
        return false;
      }
      prev = i;
    }
  }
  return true;
}
static int beststamp(int n, int bad) {
  int all = (1 << n) - 1, ans = 1000;
  for (int k = 1; k <= n; ++k) {
    V dist(1 << n, 1000);
    dist[bad] = 0;
    for (int m = 0; m <= all; ++m) {
      if (dist[m] < 1000) {
        for (int j = 0; j + k <= n; ++j) {
          int stamp = ((1 << k) - 1) << j;
          if (!(bad & stamp)) {
            dist[m | stamp] = std::min(dist[m | stamp], dist[m] + 1);
          }
        }
      }
    }
    ans = std::min(ans, dist[all]);
  }
  return n ? ans : 0;
}
static int bundles(const std::vector<II> &a, int mask) {
  int l = 0, c = 0, n = (int)a.size();
  for (int r = 1; r <= n; ++r) {
    if (r == n || (mask >> (r - 1) & 1)) {
      bool ok = false;
      for (int x = 1; x <= 36; ++x) {
        bool pass = true;
        for (int i = l; i < r; ++i) {
          pass &= x % a[i].second == 0 && a[i].first * a[i].second % x == 0;
        }
        ok |= pass;
      }
      if (!ok) {
        return INT_MAX;
      }
      l = r;
      ++c;
    }
  }
  return c;
}
int main() {
  std::mt19937 g(270007);
  int tests = 0;
  for (int n = 0; n <= 7; ++n) {
    for (int bad = 0; bad < (1 << n); ++bad) {
      V b;
      for (int i = 0; i < n; ++i) {
        if (bad >> i & 1) {
          b.push_back(i);
        }
      }
      auto s = blank_gap_stamp_width(n, b);
      assert(s.stamps == beststamp(n, bad));
      ++tests;
    }
    for (int rep = 0; rep < 140; ++rep) {
      V a(n), b(n);
      for (int i = 0; i < n; ++i) {
        a[i] = g() % 6;
        b[i] = g() % 12;
      }
      auto erosion = parallel_neighbor_threshold_erasure(a, b);
      V live(n);
      std::iota(live.begin(), live.end(), 0);
      std::vector<V> trace;
      while (true) {
        V keep, drop;
        for (int j = 0; j < (int)live.size(); ++j) {
          int i = live[j],
              total = (j ? a[live[j - 1]] : 0) + (j + 1 < (int)live.size() ? a[live[j + 1]] : 0);
          (total > b[i] ? drop : keep).push_back(i);
        }
        if (drop.empty()) {
          break;
        }
        trace.push_back(drop);
        live = keep;
      }
      for (auto &layer : erosion.rounds) {
        std::sort(layer.begin(), layer.end());
      }
      assert(erosion.rounds == trace && erosion.survivors == live);
      ++tests;
      std::vector<bool> open(n);
      for (int i = 0; i < n; ++i) {
        open[i] = g() & 1;
      }
      int k = g() % (n + 2), c = g() % 5, mask = (1 << n) - 1;
      bool any = false;
      for (int m = 0; m < 1 << n; ++m) {
        if (work(open, m, k, c)) {
          mask &= m;
          any = true;
        }
      }
      auto fixed = mandatory_cooldown_workdays(open, k, c);
      assert(bool(fixed) == any);
      if (fixed) {
        V v;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            v.push_back(i);
          }
        }
        assert(*fixed == v);
      }
      ++tests;
      auto feed = circular_neighbor_feed_cover(a);
      int best = INT_MAX, actual = 0, f = 0;
      for (int m = 0; m < 1 << n; ++m) {
        bool ok = true;
        int cost = 0;
        for (int i = 0; i < n; ++i) {
          ok &= (m >> i & 1) || (m >> ((i + n - 1) % n) & 1);
          if (m >> i & 1) {
            cost += a[i];
          }
        }
        if (ok) {
          best = std::min(best, cost);
        }
      }
      for (int i : feed.buys) {
        actual += a[i];
        f |= 1 << i;
      }
      for (int i = 0; i < n; ++i) {
        assert((f >> i & 1) || (f >> ((i + n - 1) % n) & 1));
      }
      assert(feed.cost == best && actual == best);
      ++tests;
      V bonus = b;
      for (auto &x : a) {
        x -= 3;
      }
      for (auto &x : bonus) {
        x -= 6;
      }
      int rank = g() % (n + 2), profit = INT_MIN, schedule = INT_MIN;
      for (int m = 0; m < 1 << n; ++m) {
        int val = 0, streak = 0, items = 0, ret = 0;
        for (int i = 0; i < n; ++i) {
          if (m >> i & 1) {
            val += a[i] + bonus[streak++];
            ret += a[i] * (++items);
          } else {
            streak = 0;
          }
        }
        if (items == rank) {
          profit = std::max(profit, ret);
        }
        schedule = std::max(schedule, val);
      }
      auto rr = rank_weighted_retention(a, rank);
      assert(bool(rr) == (rank <= n) && (!rr || *rr == profit));
      ++tests;
      assert(rewarded_run_reset_sequence(a, bonus) == schedule);
      ++tests;
      std::vector<SetOrAddStep> stream;
      for (int x : a) {
        stream.push_back({bool(g() & 1), x});
      }
      int init = (int)(g() % 11) - 5, limit = g() % (n + 2);
      best = INT_MIN;
      for (int m = 0; m < 1 << n; ++m) {
        if (std::popcount((unsigned)m) <= limit) {
          int v = init;
          for (int i = 0; i < n; ++i) {
            if (!(m >> i & 1)) {
              auto op = stream[i];
              v = op.assignment ? op.value : v + op.value;
            }
          }
          best = std::max(best, v);
        }
      }
      assert(skip_set_add_stream(stream, limit, init) == best);
      ++tests;
      V tar;
      for (int i = 0; i < n; ++i) {
        tar.push_back((int)(g() % 9) - 4);
      }
      auto lucky = adjacent_sum_lucky_labels(a, tar);
      best = 0;
      for (int seed = -35; seed <= 35; ++seed) {
        int w = 0, x = seed;
        for (int j = 0; j <= n; ++j) {
          w += std::find(tar.begin(), tar.end(), x) != tar.end();
          if (j < n) {
            x = a[j] - x;
          }
        }
        best = std::max(best, w);
      }
      int score = 0;
      for (int i = 0; i <= n; ++i) {
        score += std::find(tar.begin(), tar.end(), lucky.values[i]) != tar.end();
        if (i < n) {
          assert(lucky.values[i] + lucky.values[i + 1] == a[i]);
        }
      }
      assert(score == best && lucky.count == best);
      ++tests;
      int rounds = g() % 17;
      V before = a, brute;
      for (int j = 1; j <= rounds; ++j) {
        for (int i = 0; i < n; ++i) {
          before[i] += i + 1;
        }
        int mex = 0;
        while (std::find(before.begin(), before.end(), mex) != before.end()) {
          ++mex;
        }
        brute.push_back(mex);
      }
      assert(ramped_addition_mex_timeline(a, rounds) == brute);
      ++tests;
      std::vector<II> runs, offers;
      int v = 0, p = 0, time = 0;
      std::optional<AccelerationPeak> peak;
      for (int i = 0; i < n; ++i) {
        int acc = (int)(g() % 9) - 4, len = g() % 8;
        runs.emplace_back(acc, len);
        for (int j = 0; j < len; ++j) {
          v += acc;
          p += v;
          ++time;
          if (!peak || p > peak->position) {
            peak = AccelerationPeak{p, time};
          }
        }
        offers.emplace_back(1 + g() % 6, 1 + g() % 6);
      }
      auto z = compressed_acceleration_peak(runs);
      assert(bool(z) == bool(peak) &&
             (!z || (z->position == peak->position && z->step == peak->step)));
      ++tests;
      auto pack = bundle_ratio_offer_blocks(offers);
      best = INT_MAX;
      for (int m = 0; m < 1 << n; ++m) {
        best = std::min(best, bundles(offers, m));
      }
      assert((int)pack.size() == best);
      int from = 0;
      for (auto seg : pack) {
        assert(seg.end > from && seg.end <= n);
        for (int j = from; j < seg.end; ++j) {
          auto [u, w] = offers[j];
          assert(seg.common % w == 0 && u * w % seg.common == 0);
        }
        from = seg.end;
      }
      assert(from == n);
      ++tests;
      if (n) {
        for (auto &x : a) {
          x = 1 + g() % 8;
        }
        int target = 1 + g() % 20;
        RepeatingThresholdPackages ix(a, target);
        int pos = 0;
        for (int j = 1; j <= 40; ++j) {
          int st = pos, sum = 0, count = 0;
          while (sum < target) {
            sum += a[pos];
            pos = (pos + 1) % n;
            ++count;
          }
          auto q = ix.at(j);
          assert(q.start == st && q.count == (unsigned)count);
          ++tests;
        }
      }
    }
  }
  for (int r = 0; r < 150; ++r) {
    StableSortTailQueue q;
    std::vector<II> src;
    int serial = 0;
    for (int i = 0; i < 80; ++i) {
      int k = g() % 3;
      if (k == 0) {
        int v = g() % 6;
        src.emplace_back(v, serial++);
        q.push(v);
      } else if (k == 1) {
        std::stable_sort(src.begin(), src.end(), [](II x, II y) { return x.first < y.first; });
        q.sort_all();
      } else {
        auto item = q.pop();
        assert(bool(item) == !src.empty());
        if (item) {
          assert(II(item->value, item->added) == src.front());
          src.erase(src.begin());
        }
      }
      ++tests;
    }
  }
  // 11 official AtCoder sample 1 inputs, zero-based adapter where needed.
  std::vector<bool> open;
  for (char c : std::string("ooxxxoxxxoo")) {
    open.push_back(c == 'o');
  }
  assert(mandatory_cooldown_workdays(open, 3, 2) == V({5}));
  assert(blank_gap_stamp_width(5, {0, 2}).stamps == 3);
  assert(skip_set_add_stream({{false, 4}, {false, -3}, {true, 2}, {false, 1}, {false, -3}}, 1) ==
         3);
  assert(circular_neighbor_feed_cover({2, 5, 3, 2, 5}).cost == 7);
  assert(adjacent_sum_lucky_labels({2, 3, 3, 4, -4, -7, -4, -1}, {-1, 5}).count == 4);
  RepeatingThresholdPackages boxes({3, 4, 1}, 5);
  assert(boxes.at(1).count == 2 && boxes.at(2).count == 3);
  assert(rewarded_run_reset_sequence({2, 7, 1, 8, 2, 8}, {0, 10, 1, 0, 5}) == 48);
  assert(rank_weighted_retention({5, 4, -1, 8}, 2) == 21);
  assert(ramped_addition_mex_timeline({-1, -1, -6}, 3) == V({2, 2, 0}));
  assert(compressed_acceleration_peak({{-1, 2}, {2, 3}, {-3, 2}})->position == 4);
  assert(compressed_acceleration_peak({{-4, 12},
                                       {1, 29},
                                       {2, 77},
                                       {-1, 86},
                                       {0, 51},
                                       {3, 81},
                                       {3, 17},
                                       {-2, 31},
                                       {-4, 65},
                                       {4, 23}})
             ->position == 53910);
  assert(compressed_acceleration_peak({{4, 1000000000}})->position == 2000000002000000000LL);
  StableSortTailQueue queue;
  for (int v : {4, 3, 2, 1}) {
    queue.push(v);
  }
  queue.sort_all();
  assert(queue.pop()->value == 1);
  queue.push(0);
  assert(queue.pop()->value == 2);
  assert(RepeatingThresholdPackages({1}, UINT64_MAX).at(UINT64_MAX).count == UINT64_MAX);
  std::cout << tests << " range edit 07 oracle comparisons passed; 11 official sample sets\n";
}

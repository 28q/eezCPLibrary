#include "daily/algorithm/InversionBudgetPartitionCounts.hpp"
#include "daily/algorithm/SingleMachineDeadlineReward.hpp"
#include "daily/algorithm/TouchingSegmentSetCounts.hpp"
#include "daily/algorithm/EqualValueIndexDistances.hpp"
#include "daily/algorithm/DelayedSharingCohorts.hpp"
#include "daily/algorithm/ClosestCappedSumIndex.hpp"
#include "daily/algorithm/FixedExtremaWindowStarts.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using I = std::int64_t;
int main() {
  std::mt19937 gen(47223);
  int checks = 0, samples = 0;
  for (int it = 0; it < 700; it++) {
    int n = gen() % 11;
    V a(n);
    for (int &x : a) {
      x = int(gen() % 7) - 3;
    }
    int lim = gen() % 16;
    auto parts = inversion_budget_partition_counts(a, lim);
    assert(parts[0] == 1);
    for (int len = 1; len <= n; len++) {
      int ct = 0;
      for (int mask = 0; mask < (1 << (len - 1)); mask++) {
        int l = 0;
        bool ok = true;
        for (int r = 0; r < len; r++) {
          if (r + 1 == len || (mask >> r & 1)) {
            int inv = 0;
            for (int i = l; i <= r; i++) {
              for (int j = i + 1; j <= r; j++) {
                inv += a[i] > a[j];
              }
            }
            ok = ok && inv <= lim;
            l = r + 1;
          }
        }
        ct += ok;
      }
      assert(parts[len] == ct);
      ++checks;
    }
    auto ed = equal_value_index_distances(a);
    for (int i = 0; i < n; i++) {
      I s = 0;
      for (int j = 0; j < n; j++) {
        if (a[j] == a[i]) {
          s += std::abs(j - i);
        }
      }
      assert(ed[i] == s);
      ++checks;
    }
    int lo = int(gen() % 7) - 4, hi = lo + gen() % 5;
    auto win = fixed_extrema_window_starts(a, lo, hi);
    for (int r = 0; r < n; r++) {
      for (int l = 0; l <= r; l++) {
        auto [p, q] = std::minmax_element(a.begin() + l, a.begin() + r + 1);
        auto [x, y] = win[r];
        assert((*p == lo && *q == hi) == (x <= l && l < y));
        ++checks;
      }
    }
    V b = a;
    for (int &x : b) {
      x = std::abs(x) * 3;
    }
    ClosestCappedSumIndex idx(b);
    for (int x = -2; x <= int(b.size()) * 9 + 3; ++x) {
      I diff = 100000, best = 0, value = 0;
      for (int cap = 0; cap <= 10; cap++) {
        I s = 0;
        for (int y : b) {
          s += std::min(y, cap);
        }
        I err = std::abs(I(x) - s);
        if (err < diff) {
          diff = err;
          best = cap;
          value = s;
        }
      }
      auto q = idx.closest(x);
      assert(q.cap == best && q.sum == value && idx.sum(q.cap) == value);
      ++checks;
    }
  }
  for (int it = 0; it < 350; it++) {
    int n = gen() % 8;
    std::vector<RewardDeadlineJob> jobs(n);
    for (auto &x : jobs) {
      x = {1 + int(gen() % 5), int(gen() % 12), int(gen() % 12) - 2};
    }
    int mx = 0, finish = 0;
    auto rec = [&](auto &&self, int mask, int tick, int val) -> void {
      if (val > mx || (val == mx && tick < finish)) {
        mx = val;
        finish = tick;
      }
      for (int j = 0; j < n; j++) {
        if (!(mask >> j & 1) && tick + jobs[j].duration <= jobs[j].deadline) {
          self(self, mask | (1 << j), tick + jobs[j].duration, val + jobs[j].reward);
        }
      }
    };
    rec(rec, 0, 0, 0);
    auto p = single_machine_deadline_reward(jobs);
    assert(p.reward == mx && p.finish == finish);
    std::set<int> used;
    int time = 0, profit = 0;
    for (int j : p.jobs) {
      assert(used.insert(j).second);
      time += jobs[j].duration;
      profit += jobs[j].reward;
      assert(time <= jobs[j].deadline);
    }
    assert(profit == mx && time == finish);
    ++checks;
  }
  for (int n = 0; n <= 9; n++) {
    V cnt(n + 3);
    auto choose = [&](auto &&self, int x, int k) -> void {
      ++cnt[k];
      for (int l = x; l < n; l++) {
        for (int r = l + 1; r < n; r++) {
          self(self, r, k + 1);
        }
      }
    };
    choose(choose, 0, 0);
    assert(cnt == touching_segment_set_counts(n, n + 2));
    checks += n + 3;
  }
  for (int n = 0; n <= 12; n++) {
    for (int d = 1; d < 7; d++) {
      for (int f = d + 1; f <= 10; f++) {
        auto z = delayed_sharing_cohorts(n, d, f);
        V born;
        for (int day = 0; day < n; day++) {
          int active = 0, aware = 0;
          for (int b : born) {
            if (day - b < f) {
              ++aware;
              if (day - b >= d) {
                ++active;
              }
            }
          }
          int add = day ? active : 1;
          born.insert(born.end(), add, day);
          assert(z[day].newly_informed == add && z[day].active == active &&
                 z[day].informed == aware + add);
          ++checks;
        }
      }
    }
  }
  assert(touching_segment_set_counts(4, 2)[2] == 5);
  assert(touching_segment_set_counts(3, 1)[1] == 3);
  assert(touching_segment_set_counts(30, 7)[7] == 796297179);
  samples += 3;
  assert(equal_value_index_distances({2, 1, 3, 1, 2, 3, 3}) ==
         std::vector<I>({4, 2, 7, 2, 4, 4, 5}));
  assert(equal_value_index_distances({10, 5, 10, 10}) == std::vector<I>({5, 0, 3, 4}));
  samples += 2;
  assert(delayed_sharing_cohorts(6, 2, 4).back().informed == 5 &&
         delayed_sharing_cohorts(4, 1, 3).back().informed == 6);
  samples += 2;
  assert(ClosestCappedSumIndex({4, 9, 3}).closest(10).cap == 3);
  assert(ClosestCappedSumIndex({2, 3, 5}).closest(10).cap == 5);
  assert(ClosestCappedSumIndex({60864, 25176, 27249, 21296, 20204}).closest(56803).cap == 11361);
  samples += 3;
  auto fb = [](V a, int l, int h) {
    I count = 0;
    for (auto [x, y] : fixed_extrema_window_starts(a, l, h)) {
      count += y - x;
    }
    return count;
  };
  assert(fb({1, 3, 5, 2, 7, 5}, 1, 5) == 2);
  assert(fb({1, 1, 1, 1}, 1, 1) == 10);
  samples += 2;
  assert(inversion_budget_partition_counts({3, 1, 4, 2}, 0).back() == 2);
  ++samples;
  assert(inversion_budget_partition_counts({5, 3, 7, 2, 1, 2, 3}, 2).back() == 44);
  ++samples;
  assert(inversion_budget_partition_counts({7, 6, 5, 4, 3, 2, 1}, 0).back() == 1);
  ++samples;
  assert(single_machine_deadline_reward({{3, 12, 69853}}).reward == 69853LL);
  ++samples;
  assert(single_machine_deadline_reward({{3, 7, 200000}, {2, 3, 100000}, {3, 5, 150000}}).reward ==
         350000LL);
  ++samples;
  assert(single_machine_deadline_reward({{640, 376, 602876667},
                                         {1868, 4015, 533609371},
                                         {152, 3330, 408704870},
                                         {798, 1874, 30417810},
                                         {1450, 2, 40706045},
                                         {1840, 3344, 801881841},
                                         {1229, 2853, 5235900},
                                         {1277, 458, 997429858}})
             .reward == 1744196082LL);
  ++samples;
  assert(single_machine_deadline_reward(
             {{640, 376, 602876667},  {868, 4015, 533609371}, {152, 3330, 408704870},
              {798, 1874, 30417810},  {450, 2, 40706045},     {840, 3344, 801881841},
              {229, 2853, 5235900},   {277, 458, 997429858},  {948, 1689, 981897272},
              {393, 4774, 997361572}, {750, 4237, 294800444}, {293, 4663, 277667068},
              {808, 2249, 444906878}, {137, 3341, 845317003}, {765, 3625, 739689211},
              {510, 911, 326127348},  {193, 1343, 235655766}, {323, 842, 406413067},
              {303, 1425, 68833418},  {808, 212, 745744264}})
             .reward == 6583558066LL);
  ++samples;
  assert(single_machine_deadline_reward(
             {{140, 376, 602876667},  {368, 4015, 533609371}, {152, 3330, 408704870},
              {298, 1874, 30417810},  {450, 2, 40706045},     {340, 3344, 801881841},
              {229, 2853, 5235900},   {277, 458, 997429858},  {448, 1689, 981897272},
              {393, 4774, 997361572}, {250, 4237, 294800444}, {293, 4663, 277667068},
              {308, 2249, 444906878}, {137, 3341, 845317003}, {265, 3625, 739689211},
              {10, 911, 326127348},   {193, 1343, 235655766}, {323, 842, 406413067},
              {303, 1425, 68833418},  {308, 212, 745744264},  {376, 3563, 196296968},
              {323, 4186, 275217640}, {361, 332, 337078801},  {245, 4466, 694789156},
              {250, 3763, 432518459}, {124, 2937, 581390864}, {227, 2255, 642944345},
              {480, 2851, 688009163}, {295, 1957, 5532462},   {445, 3277, 15791361}})
             .reward == 11420667389LL);
  ++samples;
  std::cout << checks << " independent comparisons, " << samples << " official fixtures\n";
}

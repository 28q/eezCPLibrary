#include "daily/algorithm/MonotoneIncrementWindowEnds.hpp"
#include "daily/algorithm/NestedRootChoiceCounts.hpp"
#include "daily/algorithm/TwoFrontDeckOptimalPlay.hpp"
#include "daily/algorithm/PairedRowLexicographicSubsequence.hpp"
#include "daily/algorithm/RepeatedSequenceInversionCounts.hpp"
#include "daily/algorithm/SavedPageStack.hpp"
#include "daily/algorithm/AdditiveReservationPricing.hpp"
#include <cassert>
#include <cmath>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::uint64_t;
using I = std::int64_t;
int main() {
  std::mt19937 g(511852);
  int checks = 0, samples = 0;
  for (int it = 0; it < 1800; it++) {
    int n = 1 + g() % 12;
    V a(n), b(n);
    for (int &x : a) {
      x = int(g() % 7) - 3;
    }
    for (int &x : b) {
      x = int(g() % 7) - 3;
    }
    int budget = g() % 12;
    auto ends = monotone_increment_window_ends(a, budget);
    for (int l = 0; l < n; l++) {
      int best = l;
      for (int r = l + 1; r <= n; r++) {
        int v = a[l], cost = 0;
        for (int j = l; j < r; j++) {
          v = std::max(v, a[j]);
          cost += v - a[j];
        }
        if (cost <= budget) {
          best = r;
        }
      }
      assert(ends[l] == best);
      ++checks;
    }
    V best;
    for (int mask = 1; mask < (1 << n); mask++) {
      V t;
      for (int j = 0; j < n; j++) {
        if (mask >> j & 1) {
          t.push_back(a[j]);
        }
      }
      for (int j = 0; j < n; j++) {
        if (mask >> j & 1) {
          t.push_back(b[j]);
        }
      }
      if (best.empty() || t < best) {
        best = std::move(t);
      }
    }
    auto p = paired_row_lexicographic_subsequence(a, b);
    V witness;
    for (int i : p.indices) {
      witness.push_back(a[i]);
    }
    for (int i : p.indices) {
      witness.push_back(b[i]);
    }
    assert(std::is_sorted(p.indices.begin(), p.indices.end()) &&
           std::adjacent_find(p.indices.begin(), p.indices.end()) == p.indices.end() &&
           witness == best && p.sequence == best);
    ++checks;
    RepeatedSequenceInversionCounts inv(a);
    int k = g() % 7;
    V all;
    for (int i = 0; i < k; i++) {
      all.insert(all.end(), a.begin(), a.end());
    }
    int v = 0;
    for (int j = 0; j < int(all.size()); j++) {
      for (int i = 0; i < j; i++) {
        v += all[i] > all[j];
      }
    }
    assert(inv.count(k) == v);
    ++checks;
    V base = a;
    for (int &x : base) {
      x = std::abs(x) * 2;
    }
    AdditiveReservationPricing shop(base);
    for (int item = 0; item <= 9; item++) {
      int mx = 0;
      for (int price = 0; price < 20; price++) {
        int sold =
            int(std::count_if(base.begin(), base.end(), [&](int x) { return x + item >= price; }));
        mx = std::max(mx, price * sold);
      }
      auto q = shop.offer(item);
      assert(q.revenue == mx && q.price * q.buyers == mx &&
             q.buyers == std::count_if(base.begin(), base.end(),
                                       [&](int x) { return I(x) + item >= q.price; }));
      ++checks;
    }
  }
  NestedRootChoiceCounts root(20000);
  std::vector<U> ways(20001);
  ways[1] = 1;
  for (int x = 1; x <= 20000; x++) {
    if (x > 1) {
      for (int j = 1; j * j <= x; j++) {
        ways[x] += ways[j];
      }
    }
    assert(root.count(x) == ways[x]);
    ++checks;
  }
  for (int it = 0; it < 620; it++) {
    V a(g() % 6), b(g() % 6);
    for (int &x : a) {
      x = int(g() % 15) - 7;
    }
    for (int &x : b) {
      x = int(g() % 15) - 7;
    }
    auto game = [&](auto &&self, int i, int j) -> I {
      if (i == int(a.size()) && j == int(b.size())) {
        return 0;
      }
      I v = -10000;
      if (i < int(a.size())) {
        v = std::max(v, I(a[i]) - self(self, i + 1, j));
      }
      if (j < int(b.size())) {
        v = std::max(v, I(b[j]) - self(self, i, j + 1));
      }
      return v;
    };
    auto q = two_front_deck_optimal_play(a, b);
    assert(q.first - q.second == game(game, 0, 0));
    int i = 0, j = 0;
    I s[2] = {};
    for (int r = 0; r < int(q.decks.size()); r++) {
      assert(q.decks[r] == 0 || q.decks[r] == 1);
      s[r % 2] += q.decks[r] == 0 ? a.at(i++) : b.at(j++);
    }
    assert(i == int(a.size()) && j == int(b.size()) && s[0] == q.first && s[1] == q.second);
    ++checks;
  }
  for (int t = 0; t < 100; t++) {
    SavedPageStack q;
    V v;
    std::map<int, V> pages;
    for (int i = 0; i < 250; i++) {
      int c = g() % 4, x = int(g() % 20) - 10;
      switch (c) {
      case 0:
        q.append(x);
        v.push_back(x);
        break;
      case 1:
        q.pop();
        if (!v.empty()) {
          v.pop_back();
        }
        break;
      case 2:
        q.save(x);
        pages[x] = v;
        break;
      default:
        q.load(x);
        v = pages[x];
      }
      assert(q.values() == v &&
             q.top() == (v.empty() ? std::optional<int>{} : std::optional<int>(v.back())));
      ++checks;
    }
  }
  auto c = [](V a, int k) {
    auto b = monotone_increment_window_ends(a, k);
    int v = 0;
    for (int i = 0; i < int(a.size()); i++) {
      v += b[i] - i;
    }
    return v;
  };
  assert(c({6, 3, 1, 2, 4, 4}, 7) == 17 && c({6, 3, 1, 3, 6}, 4) == 12);
  samples += 2;
  {
    NestedRootChoiceCounts q(1000000000000000000ULL);
    assert(q.count(16ULL) == 5ULL);
    assert(q.count(1ULL) == 1ULL);
    assert(q.count(123456789012ULL) == 4555793983ULL);
    assert(q.count(1000000000000000000ULL) == 23561347048791096ULL);
    ++samples;
  }
  {
    assert(paired_row_lexicographic_subsequence({2, 1, 3}, {1, 2, 2}).sequence == V({1, 2}));
    ++samples;
  }
  {
    assert(paired_row_lexicographic_subsequence({38, 38, 80, 62, 62, 67, 38, 78, 74, 52},
                                                {53, 77, 59, 83, 74, 63, 80, 61, 68, 55})
               .sequence == V({38, 38, 38, 52, 53, 77, 80, 55}));
    ++samples;
  }
  {
    assert(paired_row_lexicographic_subsequence({52, 73, 49, 63, 55, 74, 35, 68, 22, 22, 74, 50},
                                                {71, 60, 52, 62, 65, 54, 70, 59, 65, 54, 60, 52})
               .sequence == V({22, 22, 50, 65, 54, 52}));
    ++samples;
  }
  {
    assert(RepeatedSequenceInversionCounts({2, 1}).count(2ULL) == 3);
    ++samples;
  }
  {
    assert(RepeatedSequenceInversionCounts({1, 1, 1}).count(5ULL) == 0);
    ++samples;
  }
  {
    assert(RepeatedSequenceInversionCounts({10, 9, 8, 7, 5, 6, 3, 4, 2, 1}).count(998244353ULL) ==
           185297239);
    ++samples;
  }
  {
    SavedPageStack z;
    V got;
    z.append(3);
    got.push_back(z.top().value_or(-1));
    z.save(1);
    got.push_back(z.top().value_or(-1));
    z.append(4);
    got.push_back(z.top().value_or(-1));
    z.save(2);
    got.push_back(z.top().value_or(-1));
    z.load(1);
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.load(2);
    got.push_back(z.top().value_or(-1));
    z.save(1);
    got.push_back(z.top().value_or(-1));
    z.load(3);
    got.push_back(z.top().value_or(-1));
    z.load(1);
    got.push_back(z.top().value_or(-1));
    assert(got == V({3, 3, 4, 4, 3, -1, -1, 4, 4, -1, 4}));
    ++samples;
  }
  {
    SavedPageStack z;
    V got;
    z.append(4);
    got.push_back(z.top().value_or(-1));
    z.append(3);
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.append(10);
    got.push_back(z.top().value_or(-1));
    z.load(7);
    got.push_back(z.top().value_or(-1));
    z.save(5);
    got.push_back(z.top().value_or(-1));
    z.save(5);
    got.push_back(z.top().value_or(-1));
    z.append(4);
    got.push_back(z.top().value_or(-1));
    z.append(4);
    got.push_back(z.top().value_or(-1));
    z.append(5);
    got.push_back(z.top().value_or(-1));
    z.save(5);
    got.push_back(z.top().value_or(-1));
    z.append(2);
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.append(1);
    got.push_back(z.top().value_or(-1));
    z.save(5);
    got.push_back(z.top().value_or(-1));
    z.append(7);
    got.push_back(z.top().value_or(-1));
    z.append(8);
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.append(4);
    got.push_back(z.top().value_or(-1));
    z.pop();
    got.push_back(z.top().value_or(-1));
    z.load(5);
    got.push_back(z.top().value_or(-1));
    assert(got == V({4, 3, 4, 10, -1, -1, -1, 4, 4, 5, 5, 2, 5, 1, 1, 7, 8, 7, 4, 7, 1}));
    ++samples;
  }
  {
    AdditiveReservationPricing shelf({100, 200, 300, 400, 500});
    assert(shelf.offer(120).revenue == 1280LL);
    assert(shelf.offer(370).revenue == 2350LL);
    assert(shelf.offer(470).revenue == 2850LL);
    assert(shelf.offer(80).revenue == 1140LL);
    ++samples;
  }
  {
    AdditiveReservationPricing shelf({0, 2, 10, 2});
    assert(shelf.offer(13).revenue == 52LL);
    assert(shelf.offer(13).revenue == 52LL);
    assert(shelf.offer(0).revenue == 10LL);
    assert(shelf.offer(4).revenue == 18LL);
    ++samples;
  }
  {
    AdditiveReservationPricing shelf({16, 592, 222, 983, 729, 338, 747, 61, 451, 815, 838, 281});
    assert(shelf.offer(406).revenue == 6280LL);
    assert(shelf.offer(319).revenue == 5466LL);
    assert(shelf.offer(305).revenue == 5382LL);
    assert(shelf.offer(519).revenue == 7410LL);
    assert(shelf.offer(317).revenue == 5454LL);
    assert(shelf.offer(590).revenue == 8120LL);
    assert(shelf.offer(507).revenue == 7290LL);
    assert(shelf.offer(946).revenue == 11680LL);
    assert(shelf.offer(365).revenue == 5870LL);
    assert(shelf.offer(5).revenue == 3670LL);
    assert(shelf.offer(673).revenue == 8950LL);
    assert(shelf.offer(478).revenue == 7000LL);
    assert(shelf.offer(340).revenue == 5620LL);
    assert(shelf.offer(176).revenue == 4608LL);
    assert(shelf.offer(2).revenue == 3655LL);
    ++samples;
  }
  {
    AdditiveReservationPricing shelf({1000000000, 1000000000, 1000000000, 1000000000, 1000000000});
    assert(shelf.offer(1000000000).revenue == 10000000000LL);
    assert(shelf.offer(1000000000).revenue == 10000000000LL);
    assert(shelf.offer(1000000000).revenue == 10000000000LL);
    assert(shelf.offer(1000000000).revenue == 10000000000LL);
    assert(shelf.offer(1000000000).revenue == 10000000000LL);
    ++samples;
  }
  std::cout << checks << " independent comparisons and " << samples << " official fixtures\n";
}

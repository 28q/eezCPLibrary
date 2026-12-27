#include "daily/algorithm/DequeTakeAndReturnBudget.hpp"
#include "daily/algorithm/UpperBoundedXorSumChoice.hpp"
#include "daily/algorithm/RecursiveBurgerLayers.hpp"
#include "daily/algorithm/AdjacentProductBoundWordCounts.hpp"
#include "daily/algorithm/ScoredTakeAwayGame.hpp"
#include "daily/algorithm/SelfLoopDieBoardExpectations.hpp"
#include "daily/algorithm/KnockoutPrizeAllocation.hpp"
#include "daily/algorithm/ConsecutiveTargetSumChain.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
#include <string>
using namespace eez::daily;
using I = std::int64_t;
using U = std::uint64_t;
using V = std::vector<int>;
constexpr I M = 998244353;
static I pw(I a, I e) {
  I z = 1;
  for (; e; e /= 2, a = a * a % M) {
    if (e % 2) {
      z = z * a % M;
    }
  }
  return z;
}
int main() {
  std::mt19937 g(411122);
  int checks = 0, samples = 0;
  for (int t = 0; t < 240; ++t) {
    int n = g() % 6, k = g() % 6;
    V a(n);
    for (int &x : a) {
      x = int(g() % 14) - 7;
    }
    auto q = deque_take_and_return_budget(a, k);
    I best = 0;
    auto go = [&](auto &&self, V v, V hand, int rem) -> void {
      best = std::max<I>(best, std::accumulate(hand.begin(), hand.end(), I(0)));
      if (!rem) {
        return;
      }
      if (!v.empty()) {
        for (int side = 0; side < 2; ++side) {
          int pos = side ? int(v.size()) - 1 : 0;
          V w = v, h = hand;
          h.push_back(w[pos]);
          w.erase(w.begin() + pos);
          self(self, w, h, rem - 1);
        }
      }
      for (int j = 0; j < int(hand.size()); ++j) {
        for (int side = 0; side < 2; ++side) {
          V w = v, h = hand;
          w.insert(side ? w.end() : w.begin(), h[j]);
          h.erase(h.begin() + j);
          self(self, w, h, rem - 1);
        }
      }
    };
    go(go, a, {}, k);
    assert(q.value == best);
    std::set<int> keep;
    for (int i = 0; i < q.left; ++i) {
      keep.insert(i);
    }
    for (int i = n - q.right; i < n; ++i) {
      keep.insert(i);
    }
    for (int j : q.returned) {
      assert(keep.erase(j));
    }
    I sum = 0;
    for (int j : keep) {
      sum += a[j];
    }
    assert(sum == best && q.left + q.right + int(q.returned.size()) <= k);
    ++checks;
  }
  for (int t = 0; t < 1300; ++t) {
    int n = g() % 12, k = g() % 201;
    std::vector<U> a(n);
    for (U &x : a) {
      x = g() % 255;
    }
    auto q = upper_bounded_xor_sum_choice(a, k);
    U best = 0, xbest = 0;
    for (int x = 0; x <= k; ++x) {
      U s = 0;
      for (U y : a) {
        s += y ^ U(x);
      }
      if (s > best) {
        best = s;
        xbest = x;
      }
    }
    assert(q.sum == best && q.x == xbest);
    ++checks;
  }
  {
    bool fail = false;
    try {
      (void)upper_bounded_xor_sum_choice({UINT64_MAX, UINT64_MAX}, 0);
    } catch (const std::overflow_error &) {
      fail = true;
    }
    assert(fail);
  }
  for (int l = 0; l <= 12; ++l) {
    std::string s = "P";
    for (int i = 0; i < l; ++i) {
      s = "B" + s + "P" + s + "B";
    }
    RecursiveBurgerLayers idx(l);
    int cnt = 0;
    assert(idx.prefix(0) == 0);
    for (int i = 0; i < int(s.size()); ++i) {
      if (s[i] == 'P') {
        ++cnt;
        assert(idx.select(cnt) == i);
      }
      assert(idx.prefix(i + 1) == cnt);
      ++checks;
    }
  }
  for (int n = 1; n <= 19; ++n) {
    for (int k = 0; k <= 6; ++k) {
      std::vector<I> cnt(n, 1);
      if (k > 0) {
        for (int j = 1; j < k; ++j) {
          std::vector<I> v(n);
          for (int p = 1; p <= n; ++p) {
            for (int q = 1; q <= n; ++q) {
              if (p * q <= n) {
                v[q - 1] += cnt[p - 1];
              }
            }
          }
          cnt.swap(v);
        }
      }
      I total = k ? std::accumulate(cnt.begin(), cnt.end(), I(0)) : 1;
      for (int m : {1, 19, 1000000007}) {
        assert(adjacent_product_bound_word_counts(n, k, m) == total % m);
        ++checks;
      }
    }
  }
  for (int t = 0; t < 480; ++t) {
    int n = 1 + g() % 12;
    V moves{1};
    for (int d = 2; d <= 6; ++d) {
      if (g() % 2) {
        moves.push_back(d);
      }
    }
    auto q = scored_take_away_game(n, moves);
    auto game = [&](auto &&self, int rem, bool our) -> int {
      if (!rem) {
        return 0;
      }
      int val = our ? -1 : 1000;
      for (int d : moves) {
        if (d <= rem) {
          int r = self(self, rem - d, !our) + (our ? d : 0);
          val = our ? std::max(val, r) : std::min(val, r);
        }
      }
      return val;
    };
    for (int j = 1; j <= n; ++j) {
      int f = q.first[j];
      assert(j >= f && std::find(moves.begin(), moves.end(), f) != moves.end() &&
             q.points[j] == game(game, j, true) && f + game(game, j - f, false) == q.points[j]);
      ++checks;
    }
  }
  for (int t = 0; t < 650; ++t) {
    int n = 1 + g() % 11;
    V a(n - 1);
    for (int i = 0; i < n - 1; ++i) {
      a[i] = 1 + g() % (n - i - 1);
    }
    auto q = self_loop_die_board_expectations(a);
    assert(q.back() == 0);
    for (int i = 0; i < n - 1; ++i) {
      I sum = 0;
      for (int j = 0; j <= a[i]; ++j) {
        sum += q[i + j];
      }
      assert((sum % (M)*pw(a[i] + 1, M - 2) + 1) % M == q[i]);
      ++checks;
    }
  }
  for (int t = 0; t < 360; ++t) {
    int r = g() % 4, n = 1 << r;
    std::vector<V> c(n, V(r + 1));
    for (auto &v : c) {
      for (int &x : v) {
        x = int(g() % 21) - 10;
      }
    }
    auto q = knockout_prize_allocation(c);
    std::vector<I> best(n, INT64_MIN);
    for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
      V cur(n), wins(n);
      std::iota(cur.begin(), cur.end(), 0);
      int at = 0;
      while (cur.size() > 1) {
        V next;
        for (int i = 0; i < int(cur.size()); i += 2) {
          int w = cur[i + (mask >> at & 1)];
          ++at;
          ++wins[w];
          next.push_back(w);
        }
        cur = next;
      }
      I score = 0;
      for (int j = 0; j < n; ++j) {
        score += c[j][wins[j]];
      }
      best[cur[0]] = std::max(best[cur[0]], score);
    }
    assert(q.champion == best && q.best == *std::max_element(best.begin(), best.end()));
    ++checks;
  }
  for (int t = 0; t < 1100; ++t) {
    int n = g() % 13, k = g() % 5;
    V a(n);
    std::vector<I> tar(k);
    for (int &v : a) {
      v = int(g() % 8) - 3;
    }
    for (I &v : tar) {
      v = int(g() % 11) - 5;
    }
    std::optional<V> best;
    for (unsigned s = 0; s < (1u << (n + 1)); ++s) {
      if (std::popcount(s) == k + 1) {
        V b;
        for (int j = 0; j <= n; ++j) {
          if (s >> j & 1) {
            b.push_back(j);
          }
        }
        bool ok = true;
        for (int j = 0; j < k; ++j) {
          if (std::accumulate(a.begin() + b[j], a.begin() + b[j + 1], I(0)) != tar[j]) {
            ok = false;
          }
        }
        if (ok && (!best || b < *best)) {
          best = b;
        }
      }
    }
    assert(best == consecutive_target_sum_chain(a, tar));
    ++checks;
  }
  assert(deque_take_and_return_budget({-10, 8, 2, 1, 2, 6}, 4).value == 14LL);
  ++samples;
  assert(deque_take_and_return_budget({-6, -100, 50, -2, -5, -3}, 4).value == 44LL);
  ++samples;
  assert(deque_take_and_return_budget({-6, -100, 50, -2, -5, -3}, 3).value == 0LL);
  ++samples;
  assert(RecursiveBurgerLayers(2).prefix(7LL) == 4LL);
  ++samples;
  assert(RecursiveBurgerLayers(1).prefix(1LL) == 0LL);
  ++samples;
  assert(RecursiveBurgerLayers(50).prefix(4321098765432109LL) == 2160549382716056LL);
  ++samples;
  assert(adjacent_product_bound_word_counts(3, 2) == 5);
  ++samples;
  assert(adjacent_product_bound_word_counts(10, 3) == 147);
  ++samples;
  assert(adjacent_product_bound_word_counts(314159265, 35) == 457397712);
  ++samples;
  assert(scored_take_away_game(10, {1, 4}).points.back() == 5);
  ++samples;
  assert(scored_take_away_game(11, {1, 2, 3, 6}).points.back() == 8);
  ++samples;
  assert(scored_take_away_game(10000, {1, 2, 4, 8, 16, 32, 64, 128, 256, 512}).points.back() ==
         5136);
  ++samples;
  assert(self_loop_die_board_expectations({1, 1})[0] == 4);
  ++samples;
  assert(self_loop_die_board_expectations({3, 1, 2, 1})[0] == 332748122);
  ++samples;
  assert(knockout_prize_allocation({{0, 2, 5}, {0, 6, 5}, {0, 2, 1}, {0, 7, 9}}).best == 15LL);
  ++samples;
  assert(knockout_prize_allocation({{0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1},
                                    {0, 1, 1, 1}})
             .best == 4LL);
  ++samples;
  assert(bool(consecutive_target_sum_chain({1, 3, 2, 2, 2, 3, 1, 4, 3, 2}, {5, 7, 5})) == true);
  ++samples;
  assert(bool(consecutive_target_sum_chain({31, 41, 59, 26, 53, 58, 97, 93, 23},
                                           {100, 101, 100})) == false);
  ++samples;
  assert(bool(consecutive_target_sum_chain({1, 1, 1, 1, 1, 1, 1}, {1, 1, 1})) == true);
  ++samples;
  std::cout << checks << " independent checks and " << samples << " AtCoder fixtures\n";
}

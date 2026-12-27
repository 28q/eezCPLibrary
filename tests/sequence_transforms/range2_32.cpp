#include "daily/algorithm/DominatedOrBlockEraseCost.hpp"
#include "daily/algorithm/EvenPositionReversalGain.hpp"
#include "daily/algorithm/ProductEqualsPairedSumCount.hpp"
#include "daily/algorithm/ForcedStopSellerRemoval.hpp"
#include "daily/algorithm/PrefixQuestUnlockRewards.hpp"
#include "daily/algorithm/FirstCandidateVoteTransfer.hpp"
#include "daily/algorithm/SequentialAttributeChecks.hpp"
#include "daily/algorithm/ExteriorSeatArrivalMaximum.hpp"
#include <cassert>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace eez::daily;
using V = std::vector<int>;
using P = std::pair<int, int>;
using I = std::int64_t;
int main() {
  std::mt19937 g(320147);
  int checks = 0;
  for (int t = 0; t < 420; ++t) {
    int n = g() % 8, k = 1 + g() % 5, c = g() % 10, s = g() % 10, inf = 1000;
    V a(n);
    std::iota(a.begin(), a.end(), -3);
    std::shuffle(a.begin(), a.end(), g);
    V dist(1 << n, inf);
    dist.back() = 0;
    for (int mask = (1 << n) - 1; mask >= 0; --mask) {
      V seq;
      for (int j = 0; j < n; ++j) {
        if (mask >> j & 1) {
          seq.push_back(j);
        }
      }
      for (int i = 0; i < (int)seq.size(); ++i) {
        int v = seq[i];
        if ((i && a[seq[i - 1]] > a[v]) || (i + 1 < (int)seq.size() && a[seq[i + 1]] > a[v])) {
          int nx = mask ^ (1 << v);
          dist[nx] = std::min(dist[nx], dist[mask] + s);
        }
        if (i + k <= (int)seq.size()) {
          int nx = mask;
          for (int r = i; r < i + k; ++r) {
            nx ^= 1 << seq[r];
          }
          dist[nx] = std::min(dist[nx], dist[mask] + c);
        }
      }
    }
    for (int mask = 0; mask < (1 << n); ++mask) {
      V b;
      for (int j = 0; j < n; ++j) {
        if (mask >> j & 1) {
          b.push_back(a[j]);
        }
      }
      auto z = dominated_or_block_erase_cost(a, b, k, c, s);
      assert(bool(z) == (dist[mask] < inf));
      if (z) {
        assert(*z == dist[mask]);
      }
      ++checks;
    }
  }
  for (int t = 0; t < 1000; ++t) {
    int n = g() % 14;
    V a(n);
    for (int &i : a) {
      i = int(g() % 12) - 6;
    }
    auto sum = [](const V &v) {
      I r = 0;
      for (int i = 0; i < (int)v.size(); i += 2) {
        r += v[i];
      }
      return r;
    };
    I best = sum(a);
    for (int i = 0; i < n; ++i) {
      for (int j = i + 1; j <= n; ++j) {
        V v = a;
        std::reverse(v.begin() + i, v.begin() + j);
        best = std::max(best, sum(v));
      }
    }
    auto q = even_position_reversal_gain(a);
    assert(q.l >= 0 && q.l <= q.r && q.r <= n);
    std::reverse(a.begin() + q.l, a.begin() + q.r);
    assert(q.sum == best && sum(a) == best);
    ++checks;
  }
  for (int t = 0; t < 1200; ++t) {
    int n = 1 + g() % 45;
    std::vector<P> a(n);
    for (auto &[x, b] : a) {
      x = 1 + g() % (2 * n);
      b = 1 + g() % n;
    }
    if (t % 7 == 0) {
      a[0].first = INT32_MAX;
    }
    I count = 0;
    for (int i = 0; i < n; ++i) {
      for (int j = 0; j < i; ++j) {
        if (I(a[i].first) * a[j].first == a[i].second + a[j].second) {
          ++count;
        }
      }
    }
    assert(product_equals_paired_sum_count(a) == count);
    ++checks;
  }
  for (int t = 0; t < 830; ++t) {
    int n = 1 + g() % 25, d = 1 + g() % 28;
    V a;
    for (int i = 1; i <= n; ++i) {
      if (g() % 4 == 0) {
        a.push_back(i);
      }
    }
    if (a.empty()) {
      a.push_back(1 + g() % n);
    }
    int best = 100;
    V ids;
    for (int skip = 0; skip < (int)a.size(); ++skip) {
      std::set<int> shops(a.begin(), a.end());
      shops.erase(a[skip]);
      int last = 1, c = 1;
      for (int j = 2; j <= n; ++j) {
        if (shops.count(j) || j - last >= d) {
          ++c;
          last = j;
        }
      }
      if (c < best) {
        best = c;
        ids.clear();
      }
      if (c == best) {
        ids.push_back(skip);
      }
    }
    auto q = forced_stop_seller_removal(n, d, a);
    assert(q.stops == best && q.sellers == ids);
    ++checks;
  }
  for (int t = 0; t < 420; ++t) {
    int n = g() % 6, K = g() % 7;
    std::vector<P> a(n);
    for (auto &[x, y] : a) {
      x = g() % 8;
      y = g() % 9;
    }
    auto dfs = [&](auto &&self, int got, int rem) -> int {
      int b = 0;
      if (rem) {
        if (got < n) {
          b = a[got].first + self(self, got + 1, rem - 1);
        }
        for (int j = 0; j < got; ++j) {
          b = std::max(b, a[j].second + self(self, got, rem - 1));
        }
      }
      return b;
    };
    auto p = prefix_quest_unlock_rewards(a, K);
    assert(p.first_count >= 0 && p.first_count <= n && p.first_count + p.repeat_count <= K);
    I score = 0;
    for (int j = 0; j < p.first_count; ++j) {
      score += a[j].first;
    }
    if (p.repeat_count) {
      assert(p.repeat_index >= 0 && p.repeat_index < p.first_count);
      score += I(p.repeat_count) * a[p.repeat_index].second;
    }
    assert(score == p.score && p.score == dfs(dfs, 0, K));
    ++checks;
  }
  for (int t = 0; t < 650; ++t) {
    int n = 1 + g() % 9, c = g() % 8;
    V a(n), ans(n, n);
    for (int &i : a) {
      i = g() % 9;
    }
    for (int m = 1; m < (1 << n); ++m) {
      int z = c, first = 0, keep = 0;
      while (!(m >> first & 1)) {
        ++first;
      }
      for (int i = 0; i < n; ++i) {
        if (m >> i & 1) {
          ++keep;
        } else {
          z += a[i];
        }
      }
      int winner = first, best = z + a[first];
      for (int i = first + 1; i < n; ++i) {
        if ((m >> i & 1) && a[i] > best) {
          winner = i;
          best = a[i];
        }
      }
      ans[winner] = std::min(ans[winner], n - keep);
    }
    assert(first_candidate_vote_transfer(a, c) == ans);
    ++checks;
  }
  for (int t = 0; t < 950; ++t) {
    int n = g() % 18;
    V a(n);
    for (int &i : a) {
      i = (int)(g() % 7) - 3;
    }
    int m = int(std::count(a.begin(), a.end(), 0));
    int best = 0;
    for (int s = 0; s < (1 << m); ++s) {
      int ai = 0, bi = 0, k = 0, z = 0;
      for (int x : a) {
        if (!x) {
          if (s >> k & 1) {
            ++ai;
          } else {
            ++bi;
          }
          ++k;
        } else if (x > 0 && ai >= x) {
          ++z;
        } else if (x < 0 && bi >= -x) {
          ++z;
        }
      }
      best = std::max(best, z);
    }
    assert(sequential_attribute_checks(a) == best);
    ++checks;
  }
  assert(sequential_attribute_checks({INT32_MIN, 0, INT32_MAX}) == 0);
  for (int t = 0; t < 460; ++t) {
    int m = 1 + g() % 7, n = g() % 8;
    V a(n);
    for (int &x : a) {
      int k = g() % (m + 2);
      x = k < m ? k + 1 : k == m ? -1 : -2;
    }
    int best = 0;
    std::sort(a.begin(), a.end());
    do {
      std::set<int> s;
      for (int x : a) {
        int v = x > 0     ? x
                : x == -1 ? (s.empty() ? m : *s.begin() - 1)
                          : (s.empty() ? 1 : *s.rbegin() + 1);
        if (v >= 1 && v <= m) {
          s.insert(v);
        }
      }
      best = std::max(best, (int)s.size());
    } while (std::next_permutation(a.begin(), a.end()));
    assert(exterior_seat_arrival_maximum(m, a) == best);
    ++checks;
  }
  std::cout << checks << " independent checks\n";
}

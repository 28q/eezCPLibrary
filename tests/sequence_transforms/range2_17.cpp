#include "daily/algorithm/LengthCodedSubsequenceBlocks.hpp"
#include "daily/algorithm/AppendRepeatPointIndex.hpp"
#include "daily/algorithm/LimitedBlueStrokePenalty.hpp"
#include "daily/algorithm/PrescribedMaximumSubarrayFill.hpp"
#include "daily/algorithm/MaximumMinimumMexPartition.hpp"
#include "daily/algorithm/GcdChainSingleErasure.hpp"
#include "daily/algorithm/LastVisitDiscountedRewards.hpp"
#include "daily/algorithm/ProductCollapseMaximumSum.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
#include <map>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
static bool valid(const V &a) {
  for (int i = 0; i < (int)a.size();) {
    if (a[i] <= 0 || a[i] > (int)a.size() - i - 1) {
      return false;
    }
    i += a[i] + 1;
  }
  return true;
}
template <class T> static L maxsum(const std::vector<T> &a) {
  L best = LLONG_MIN;
  for (int i = 0; i < (int)a.size(); ++i) {
    L s = 0;
    for (int j = i; j < (int)a.size(); ++j) {
      s += a[j];
      best = std::max(best, s);
    }
  }
  return best;
}
static bool canfill(const std::vector<std::optional<int>> &v, int k, int i, V &w) {
  if (i == (int)v.size()) {
    return maxsum(w) == k;
  }
  if (v[i]) {
    w[i] = *v[i];
    return canfill(v, k, i + 1, w);
  }
  for (int x = -16; x <= 8; ++x) {
    w[i] = x;
    if (canfill(v, k, i + 1, w)) {
      return true;
    }
  }
  return false;
}
static int mex(const V &a, int l, int r) {
  int q = 0;
  for (;; ++q) {
    if (std::find(a.begin() + l, a.begin() + r, q) == a.begin() + r) {
      return q;
    }
  }
}
int main() {
  std::mt19937 g(1703117);
  int cnt = 0;
  for (int rep = 0; rep < 450; ++rep) {
    int n = g() % 9;
    V a(n);
    for (int &x : a) {
      x = int(g() % 9) - 3;
    }
    int longest = 0, ways = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      V w;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          w.push_back(a[i]);
        }
      }
      if (valid(w)) {
        longest = std::max(longest, (int)w.size());
        ways += mask != 0;
      }
    }
    auto ix = length_coded_best(a);
    V w;
    for (int x : ix) {
      w.push_back(a[x]);
    }
    int mod = 1 + g() % 17;
    assert(valid(w) && (int)w.size() == longest && std::is_sorted(ix.begin(), ix.end()) &&
           length_coded_count(a, mod) == ways % mod);
    ++cnt;
    AppendRepeatPointIndex aidx;
    V expanded;
    for (int t = 0; t < 9; ++t) {
      if (expanded.size() > 150 || g() % 2) {
        int x = int(g() % 7) - 3;
        aidx.append(x);
        expanded.push_back(x);
      } else {
        int ex = g() % 4;
        aidx.repeat(ex);
        auto copy = expanded;
        for (int k = 0; k < ex; ++k) {
          expanded.insert(expanded.end(), copy.begin(), copy.end());
        }
      }
      assert(aidx.size() == expanded.size());
      for (int j = 0; j < (int)expanded.size(); ++j) {
        assert(aidx.at(j) == expanded[j]);
      }
      ++cnt;
    }
    V target(n), price(n);
    for (int j = 0; j < n; ++j) {
      target[j] = g() % 2;
      price[j] = g() % 12;
    }
    int k = g() % 6, best = INT_MAX;
    for (int mask = 0; mask < (1 << n); ++mask) {
      int runs = 0, mx = 0;
      for (int j = 0; j < n; ++j) {
        int b = mask >> j & 1;
        if (b && (!j || !(mask >> (j - 1) & 1))) {
          ++runs;
        }
        if (b != target[j]) {
          mx = std::max(mx, price[j]);
        }
      }
      if (runs <= k) {
        best = std::min(best, mx);
      }
    }
    auto blue = limited_blue_stroke_penalty(target, price, k);
    assert(blue.penalty == best && (int)blue.strokes.size() <= k);
    V painted(n);
    for (auto [l, r] : blue.strokes) {
      assert(l >= 0 && l < r && r <= n);
      std::fill(painted.begin() + l, painted.begin() + r, 1);
    }
    for (int j = 0; j < n; ++j) {
      assert(painted[j] == target[j] || price[j] <= best);
    }
    ++cnt;
    int sn = g() % 5;
    std::vector<std::optional<int>> free(sn);
    int freecnt = 0;
    for (auto &x : free) {
      if (g() % 3 || freecnt == 2) {
        x = int(g() % 5) - 2;
      } else {
        ++freecnt;
      }
    }
    V literal(sn);
    for (int goal = -3; goal <= 4; ++goal) {
      auto filled = prescribed_maximum_subarray_fill(free, goal);
      assert(bool(filled) == canfill(free, goal, 0, literal));
      if (filled) {
        for (int j = 0; j < sn; ++j) {
          assert(!free[j] || (*filled)[j] == *free[j]);
        }
        assert(maxsum(*filled) == goal);
      }
      ++cnt;
    }
    for (int d = 1; d <= n + 1; ++d) {
      int result = -1;
      if (n) {
        for (int mask = 0; mask < (1 << (n - 1)); ++mask) {
          if (std::popcount((unsigned)mask) != d - 1) {
            continue;
          }
          int score = n + 1, l = 0;
          for (int i = 0; i < n; ++i) {
            if (i == n - 1 || (mask >> i & 1)) {
              score = std::min(score, mex(a, l, i + 1));
              l = i + 1;
            }
          }
          result = std::max(result, score);
        }
      }
      auto mp = maximum_minimum_mex_partition(a, d);
      assert(bool(mp) == (result >= 0));
      if (mp) {
        int l = 0, mx = n + 1;
        assert((int)mp->ends.size() == d);
        for (int r : mp->ends) {
          assert(l < r && r <= n);
          mx = std::min(mx, mex(a, l, r));
          l = r;
        }
        assert(l == n && mp->mex == result && mx == result);
      }
      ++cnt;
    }
    V pos(n);
    for (auto &x : pos) {
      x = 1 + g() % 11;
    }
    auto chain = gcd_chain_single_erasure(pos);
    auto sorted = [&](int d) {
      V keep;
      for (int i = 0; i < n; ++i) {
        if (i != d) {
          keep.push_back(pos[i]);
        }
      }
      V gc;
      for (int i = 1; i < (int)keep.size(); ++i) {
        gc.push_back(std::gcd(keep[i - 1], keep[i]));
      }
      return std::is_sorted(gc.begin(), gc.end());
    };
    bool possible = false;
    for (int d = -1; d < n; ++d) {
      possible |= sorted(d);
    }
    assert(bool(chain) == possible);
    if (chain) {
      assert(*chain >= -1 && *chain < n && sorted(*chain));
    }
    ++cnt;
    int cap = g() % 8, decay = g() % 6;
    L high = 0;
    for (int mask = 0; mask < (1 << n); ++mask) {
      if (std::popcount((unsigned)mask) <= cap) {
        int day = 0;
        L score = 0;
        for (int i = 0; i < n; ++i) {
          if (mask >> i & 1) {
            score += a[i] - decay * (i + 1 - day);
            day = i + 1;
          }
        }
        high = std::max(high, score);
      }
    }
    auto plan = last_visit_discounted_rewards(a, cap, decay);
    int last = 0;
    L score = 0;
    for (int i : plan.days) {
      assert(last <= i && i < n);
      score += a[i] - decay * (i + 1 - last);
      last = i + 1;
    }
    assert(plan.score == high && score == high && (int)plan.days.size() <= cap);
    ++cnt;
    L maximum = LLONG_MIN;
    auto pc = product_collapse_maximum_sum(pos);
    L sum = std::accumulate(pos.begin(), pos.end(), L(0));
    for (int i = 0; i < n; ++i) {
      L p = 1, inside = 0;
      for (int j = i; j < n; ++j) {
        p *= pos[j];
        inside += pos[j];
        maximum = std::max(maximum, sum - inside + p);
      }
    }
    assert(bool(pc) == (n > 0));
    if (pc) {
      L v = sum, pr = 1;
      for (int i = pc->left; i < pc->right; ++i) {
        pr *= pos[i];
        v -= pos[i];
      }
      assert(v + pr == maximum && pc->sum == maximum);
    }
    ++cnt;
  }
  AppendRepeatPointIndex ix;
  ix.append(2);
  ix.append(9);
  ix.repeat(UINT64_MAX);
  ix.append(-1);
  assert(ix.size() == UINT64_MAX && ix.at(UINT64_MAX - 1) == 2);
  auto pc = product_collapse_maximum_sum(V(90, 2));
  assert(pc && pc->left == 0 && pc->right == 90 && !pc->sum);
  assert(gcd_chain_single_erasure({12, 12, 3, 3, 2, 2}) == std::nullopt);
  cnt += 3;
  std::cout << cnt << " range edit 17 oracle comparisons passed\n";
}

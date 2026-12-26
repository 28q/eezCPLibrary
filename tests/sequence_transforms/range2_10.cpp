#include "daily/algorithm/MajorityDistrictPartition.hpp"
#include "daily/algorithm/LineDeliveryPriceUpdates.hpp"
#include "daily/algorithm/LeftmostCapacityAllocation.hpp"
#include "daily/algorithm/IntervalChampionEliminations.hpp"
#include "daily/algorithm/ImmutableRangeCopyView.hpp"
#include "daily/algorithm/IntervalAndPreimage.hpp"
#include "daily/algorithm/EditableRunStatistics.hpp"
#include "daily/algorithm/RecurrenceRangeAddSum.hpp"
#include "daily/algorithm/AlternatingSubsequenceEditIndex.hpp"
#include <cassert>
#include <climits>
#include <iostream>
#include <numeric>
#include <random>
using namespace eez::daily;
using V = std::vector<int>;
using L = std::int64_t;
using U = std::uint32_t;
static int districts(const V &a, int k) {
  int n = (int)a.size(), ans = n;
  for (int mask = 0; mask < (1 << n); ++mask) {
    int left = 0, cost = 0;
    L s = 0;
    bool ok = true;
    for (int i = 0; i < n; ++i) {
      ++left;
      s += a[i];
      if (i + 1 == n || (mask >> i & 1)) {
        ok &= left <= k;
        cost += s <= 0;
        left = 0;
        s = 0;
      }
    }
    if (ok) {
      ans = std::min(ans, cost);
    }
  }
  return ans;
}
static L alt(const V &a, int l, int r) {
  L best = 0;
  for (int mask = 0; mask < (1 << (r - l)); ++mask) {
    L s = 0;
    int sign = 1;
    for (int i = l; i < r; ++i) {
      if (mask >> (i - l) & 1) {
        s += L(sign) * a[i];
        sign = -sign;
      }
    }
    best = std::max(best, s);
  }
  return best;
}
static std::optional<std::vector<U>> andbrute(int n, const std::vector<AndObservation> &obs) {
  bool found = false;
  std::vector<U> minimum(n, 3), w(n);
  for (int mask = 0; mask < (1 << (2 * n)); ++mask) {
    for (int i = 0; i < n; ++i) {
      w[i] = U((mask >> (2 * i)) & 3);
    }
    bool ok = true;
    for (auto [l, r, x] : obs) {
      U v = 3;
      for (int j = l; j < r; ++j) {
        v &= w[j];
      }
      ok &= v == x;
    }
    if (ok) {
      found = true;
      for (int i = 0; i < n; ++i) {
        minimum[i] &= w[i];
      }
    }
  }
  if (!found) {
    return {};
  }
  return minimum;
}
static std::pair<int, L> runbrute(const V &a) {
  int n = (int)a.size(), best = 0;
  L cnt = 0;
  for (int l = 0; l < n; ++l) {
    int blocks = 0, length = 0;
    for (int r = l; r < n; ++r) {
      if (r == l || a[r - 1] != a[r]) {
        ++blocks;
        length = 0;
      }
      best = std::max(best, ++length);
      cnt += blocks;
    }
  }
  return {best, cnt};
}
static int mod(L x, int m) { return int((x % m + m) % m); }
int main() {
  int cnt = 0;
  std::mt19937 gen(9122181);
  for (int rep = 0; rep < 450; ++rep) {
    int n = int(gen() % 9), k = int(gen() % 10) + 1;
    V a(n);
    for (auto &x : a) {
      x = int(gen() % 11) - 5;
    }
    auto p = majority_district_partition(a, k);
    assert(p.failed == districts(a, k));
    int l = 0, cost = 0;
    for (int r : p.ends) {
      assert(l < r && r <= n && r - l <= k);
      cost += std::accumulate(a.begin() + l, a.begin() + r, L(0)) <= 0;
      l = r;
    }
    assert(l == n && cost == p.failed);
    ++cnt;
    LineDeliveryPriceUpdates lp(a);
    EditableRunStatistics rs(a);
    AlternatingSubsequenceEditIndex as(a);
    for (int t = 0; t < 18; ++t) {
      if (n) {
        int i = gen() % n, j = gen() % n;
        if (t % 3 == 0) {
          std::swap(a[i], a[j]);
          as.swap_points(i, j);
          lp.set(i, a[i]);
          lp.set(j, a[j]);
          rs.set(i, a[i]);
          rs.set(j, a[j]);
        } else {
          a[i] = t == 5 ? INT_MIN : t == 9 ? INT_MAX : int(gen() % 13) - 6;
          as.set(i, a[i]);
          lp.set(i, a[i]);
          rs.set(i, a[i]);
        }
        for (int pos = 0; pos < n; ++pos) {
          std::pair<L, int> best = {LLONG_MAX, 0};
          for (int j2 = 0; j2 < n; ++j2) {
            best = std::min(best, std::pair<L, int>{L(a[j2]) + std::abs(pos - j2), j2});
          }
          assert(lp.cheapest(pos) == best);
          ++cnt;
        }
      }
      auto bb = runbrute(a);
      assert(bb.first == rs.longest() && bb.second == rs.all_subarray_runs());
      ++cnt;
      int i = int(gen() % (n + 1)), j = int(gen() % (n + 1));
      if (i > j) {
        std::swap(i, j);
      }
      assert(as.best(i, j) == alt(a, i, j));
      ++cnt;
    }
    V cap(n);
    for (auto &x : cap) {
      x = gen() % 10;
    }
    LeftmostCapacityAllocation al(cap);
    for (int t = 0; t < 18; ++t) {
      int take = t % 4 == 0 ? 0 : int(gen() % 12);
      auto it = std::find_if(cap.begin(), cap.end(), [&](int x) { return x >= take; });
      std::optional<int> correct;
      if (it != cap.end()) {
        correct = int(it - cap.begin());
        *it -= take;
      }
      assert(al.request(take) == correct);
      for (int i = 0; i < n; ++i) {
        assert(al.remaining(i) == cap[i]);
      }
      ++cnt;
    }
    V by(n, -1);
    std::vector<ChampionRound> rounds;
    if (n) {
      for (int t = 0; t < 10; ++t) {
        V live;
        for (int i = 0; i < n; ++i) {
          if (by[i] == -1) {
            live.push_back(i);
          }
        }
        int c = live[gen() % live.size()], ll = int(gen() % (c + 1)),
            rr = c + 1 + int(gen() % (n - c));
        rounds.push_back({ll, rr, c});
        for (int i = ll; i < rr; ++i) {
          if (i != c && by[i] < 0) {
            by[i] = c;
          }
        }
        assert(interval_champion_eliminations(n, rounds) == by);
        ++cnt;
      }
    } else {
      assert(interval_champion_eliminations(0, {}).empty());
      ++cnt;
    }
    int m = int(gen() % 10);
    V src(m), dest(n), origin(n, -1);
    for (auto &x : src) {
      x = int(gen() % 5);
    }
    for (auto &x : dest) {
      x = int(gen() % 5);
    }
    ImmutableRangeCopyView cv(src, dest);
    for (int t = 0; t < 12; ++t) {
      int len = int(gen() % (std::min(n, m) + 1)), from = int(gen() % (m - len + 1)),
          to = int(gen() % (n - len + 1));
      cv.copy(from, to, len);
      for (int j = 0; j < len; ++j) {
        dest[to + j] = src[from + j];
        origin[to + j] = from + j;
      }
      for (int i = 0; i < n; ++i) {
        auto v = cv.at(i);
        assert(v.value == dest[i] && v.source.value_or(-1) == origin[i]);
        ++cnt;
      }
    }
    int sn = gen() % 5;
    std::vector<AndObservation> obs;
    if (sn) {
      for (int f = 0; f < 6; ++f) {
        int left = gen() % sn, right = left + 1 + gen() % (sn - left);
        obs.push_back({left, right, U(gen() % 4)});
        assert(interval_and_preimage(sn, obs) == andbrute(sn, obs));
        ++cnt;
      }
    } else {
      assert(interval_and_preimage(sn, obs) == andbrute(sn, obs));
      ++cnt;
    }
  }
  for (int m : {1, 4, 7, 1000000007, INT_MAX}) {
    for (int rep = 0; rep < 75; ++rep) {
      int n = int(gen() % 14);
      int u = rep % 6 == 0 ? INT_MIN : int(gen() % 13) - 6,
          v = rep % 5 == 0 ? INT_MAX : int(gen() % 13) - 6;
      V a(n);
      for (int &i : a) {
        i = int(gen() % 17) - 8;
      }
      RecurrenceRangeAddSum rs(a, u, v, m);
      for (int &x : a) {
        x = mod(x, m);
      }
      for (int t = 0; t < 15; ++t) {
        int l = int(gen() % (n + 1)), r = int(gen() % (n + 1));
        if (l > r) {
          std::swap(l, r);
        }
        int first = t % 4 == 0 ? INT_MAX : int(gen() % 19) - 9,
            second = t % 5 == 0 ? INT_MIN : int(gen() % 19) - 9;
        rs.add(l, r, first, second);
        int f = mod(first, m), g = mod(second, m);
        for (int j = l; j < r; ++j) {
          a[j] = mod(L(a[j]) + f, m);
          int h = mod(L(mod(u, m)) * f + L(mod(v, m)) * g, m);
          f = g;
          g = h;
        }
        for (int j = 0; j <= n; ++j) {
          int k = j + gen() % (n - j + 1);
          assert(rs.sum(j, k) == mod(std::accumulate(a.begin() + j, a.begin() + k, L(0)), m));
          ++cnt;
        }
      }
    }
  }
  assert(interval_and_preimage(2, {{0, 2, U(1) << 31}}).value() == std::vector<U>(2, U(1) << 31));
  bool e = false;
  try {
    interval_champion_eliminations(3, {{0, 3, 1}, {0, 2, 0}});
  } catch (const std::invalid_argument &) {
    e = true;
  }
  assert(e);
  assert(majority_district_partition({INT_MIN, INT_MAX}, INT_MAX).failed == 1);
  cnt += 3;
  std::cout << cnt << " range edit 10 oracle comparisons passed\n";
}

#include "daily/algorithm/PeriodicPairMinimumSum.hpp"
#include "daily/algorithm/NeighborSponsoredHolidayBlock.hpp"
#include "daily/algorithm/ThreeSlopeRunMaximumSum.hpp"
#include "daily/algorithm/SingleRepairArithmeticRun.hpp"
#include "daily/algorithm/DistinctParityBalanceWindow.hpp"
#include "daily/algorithm/ContainedNondecreasingRuns.hpp"
#include "daily/algorithm/MaximumInteriorPeaksByRaises.hpp"
#include <cassert>
#include <numeric>
#include <random>
#include <set>
#include <map>
#include <iostream>
#include <functional>
using namespace eez::daily;
using V = std::vector<int>;
using U = std::vector<std::uint32_t>;
using I = std::int64_t;
#include "daily/algorithm/HalfSubtractArrayBudget.hpp"
#include "daily/algorithm/OrderedDualDiscounts.hpp"
int main() {
  int tests = 0, samples = 0;
  std::mt19937 g(633591);
  constexpr I M = 998244353;
  for (int it = 0; it < 1200; ++it) {
    int n = 1 + g() % 10, m = 1 + g() % 11;
    V a(n), b(m), price(n);
    for (int &x : a) {
      x = int(g() % 17) - 8;
    }
    for (int &x : b) {
      x = int(g() % 17) - 8;
    }
    for (int &x : price) {
      x = g() % 20;
    }
    std::uint64_t steps = g() % 300;
    I na = 0;
    for (std::uint64_t i = 0; i < steps; ++i) {
      na += std::min(a[i % n], b[i % m]);
    }
    assert(periodic_pair_minimum_sum(a, b, steps) == (na % M + M) % M);
    ++tests;
    int k = g() % (n + 1), most = -1;
    I cheap = 999999, raises = 999999;
    for (int mask = 0; mask < (1 << n); ++mask) {
      I cost = 0, inc = 0;
      int count = 0, active = mask;
      for (int i = 0; i < n; ++i) {
        if (mask >> i & 1) {
          cost += price[i];
          if (i && i + 1 < n) {
            ++count;
            inc += std::max(0, 1 + std::max(a[i - 1], a[i + 1]) - a[i]);
          }
        }
      }
      for (int i = 1; i + 1 < n; ++i) {
        if ((active >> (i - 1) & 1) && (active >> (i + 1) & 1)) {
          active |= 1 << i;
        }
      }
      int run = 0, peak = 0;
      for (int i = 0; i < n; ++i) {
        run = (active >> i & 1) ? run + 1 : 0;
        peak = std::max(peak, run);
      }
      if (peak >= k) {
        cheap = std::min(cheap, cost);
      }
      if (!(mask & 1) && !(mask >> (n - 1)) && !(mask & (mask << 1)) &&
          (count > most || (count == most && inc < raises))) {
        most = count;
        raises = inc;
      }
    }
    auto hp = neighbor_sponsored_holiday_block(price, k);
    assert(hp.cost == cheap && hp.end - hp.left >= k);
    I replay = 0;
    int active = 0;
    for (int j : hp.paid) {
      replay += price[j];
      active |= 1 << j;
    }
    for (int i = 1; i + 1 < n; ++i) {
      if ((active >> (i - 1) & 1) && (active >> (i + 1) & 1)) {
        active |= 1 << i;
      }
    }
    for (int j = hp.left; j < hp.end; ++j) {
      assert(active >> j & 1);
    }
    assert(replay == cheap);
    auto pk = maximum_interior_peaks_by_raises(a);
    assert(int(pk.peaks.size()) == most && pk.cost == raises);
    std::vector<I> z(a.begin(), a.end());
    for (std::size_t t = 0; t < pk.peaks.size(); ++t) {
      z[pk.peaks[t]] += pk.raises[t];
    }
    int actual = 0;
    for (int i = 1; i + 1 < n; ++i) {
      actual += z[i] > z[i - 1] && z[i] > z[i + 1];
    }
    assert(actual == most);
    tests += 2;
    std::optional<I> trio;
    for (int l = 0; l < n; ++l) {
      for (int p = l + 1; p < n; ++p) {
        for (int q = p + 1; q < n; ++q) {
          for (int r = q + 1; r < n; ++r) {
            bool ok = true;
            for (int i = l; i < r; ++i) {
              ok = ok && ((i < p || i >= q) ? a[i] < a[i + 1] : a[i] > a[i + 1]);
            }
            if (ok) {
              trio = std::max(trio.value_or(-999999),
                              std::accumulate(a.begin() + l, a.begin() + r + 1, I(0)));
            }
          }
        }
      }
    }
    auto tp = three_slope_run_maximum_sum(a);
    assert(bool(tp) == bool(trio));
    if (tp) {
      auto f = *tp;
      assert(f.sum == *trio && f.left < f.peak && f.peak < f.trough && f.trough + 1 < f.end);
      for (int i = f.left; i + 1 < f.end; ++i) {
        assert((i < f.peak || i >= f.trough) ? a[i] < a[i + 1] : a[i] > a[i + 1]);
      }
    }
    ++tests;
    int longest = 1;
    for (int j = 0; j < n; ++j) {
      for (int v = -24; v <= 24; ++v) {
        auto t = a;
        t[j] = v;
        int l = 0;
        for (int i = 1; i < n; ++i) {
          if (i >= 2 && t[i] - t[i - 1] != t[i - 1] - t[i - 2]) {
            l = i - 1;
          }
          longest = std::max(longest, i - l + 1);
        }
      }
    }
    auto ap = single_repair_arithmetic_run(a);
    assert(ap.end - ap.left == longest);
    std::vector<I> cp(a.begin(), a.end());
    if (ap.index >= 0) {
      cp[ap.index] = ap.value;
    }
    for (int i = ap.left; i + 1 < ap.end; ++i) {
      assert(cp[i + 1] - cp[i] == ap.delta);
    }
    ++tests;
    ContainedNondecreasingRuns idx(a);
    int longest_bal = 0;
    for (int l = 0; l < n; ++l) {
      std::set<int> ev, od;
      for (int r = l; r < n; ++r) {
        (a[r] % 2 ? od : ev).insert(a[r]);
        if (ev.size() == od.size()) {
          longest_bal = std::max(longest_bal, r - l + 1);
        }
        I ways = 0;
        for (int x = l; x <= r; ++x) {
          for (int y = x; y <= r; ++y) {
            ways += std::is_sorted(a.begin() + x, a.begin() + y + 1);
          }
        }
        assert(idx.count(l, r + 1) == ways);
        ++tests;
      }
    }
    auto bb = distinct_parity_balance_window(a);
    assert((bb ? bb->second - bb->first : 0) == longest_bal);
    ++tests;
    U pu(price.begin(), price.end());
    int disc = g() % 14, h = g() % 5, s = g() % 5;
    assert(std::uint64_t(half_subtract_array_budget(price, disc, h, s)) ==
           two_discount_minimum(pu, disc, h, s));
    ++tests;
  }
  auto sample = [&](bool ok) {
    assert(ok);
    ++samples;
  };
  sample(periodic_pair_minimum_sum({3, 1, 4}, {1, 5}, 5) == 7);
  sample(periodic_pair_minimum_sum({6, 1, 10, 42}, {87, 6, 21, 33}, 27) == 317);
  sample(periodic_pair_minimum_sum(
             {763832259, 547096173, 408327452, 685495693, 212251318},
             {850800766, 845647066, 240229336, 648345577, 691868483, 740301913, 740485849},
             583272014892537201ull) == 931208848);
  sample(neighbor_sponsored_holiday_block({3, 1, 4, 1, 5}, 2).cost == 2);
  sample(neighbor_sponsored_holiday_block({24, 3, 22, 39, 4, 29}, 4).cost == 29);
  sample(neighbor_sponsored_holiday_block({220651272, 302798780, 874479994, 657822311, 613294668,
                                           479624013, 241168404, 610547619, 762548286, 256160531,
                                           823041612, 951553052, 226556081, 649525901, 153805947},
                                          7)
             .cost == 1902064780);
  sample(three_slope_run_maximum_sum({0, -2, -1, -3, 0, 2, -1})->sum == -4);
  sample(three_slope_run_maximum_sum({1, 4, 2, 7})->sum == 14);
  auto ar = [](V a) {
    auto p = single_repair_arithmetic_run(a);
    return p.end - p.left;
  };
  sample(ar({9, 7, 5, 10, 1}) == 5);
  sample(ar({1, 2, 6, 7}) == 3);
  auto bl = [](V a) {
    auto p = distinct_parity_balance_window(a);
    return p ? p->second - p->first : 0;
  };
  sample(bl({2, 5, 4, 3}) == 4);
  sample(bl({3, 2, 2, 5, 4}) == 5);
  sample(bl({1, 2, 3, 2}) == 3);
  ContainedNondecreasingRuns d1({3, 1, 2}), d2({2, 2});
  sample(d1.count(0, 2) == 2 && d1.count(1, 3) == 3 && d1.count(0, 3) == 4);
  sample(d2.count(0, 2) == 3 && d2.count(0, 1) == 1);
  sample(maximum_interior_peaks_by_raises({1, 2, 2}).cost == 1);
  sample(maximum_interior_peaks_by_raises({2, 1, 1, 3}).cost == 2);
  sample(maximum_interior_peaks_by_raises({5, 2, 1, 4, 3}).cost == 4);
  std::cout << tests << " comparisons (including 1200 compatibility checks), " << samples
            << " official cases\n";
}

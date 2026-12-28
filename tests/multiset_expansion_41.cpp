#include "daily/algorithm/CappedFairGiftContributions.hpp"
#include "daily/algorithm/RollingFrequencyCutoff.hpp"
#include "daily/algorithm/RentalEventBilling.hpp"
#include "daily/algorithm/LosingDistrictVoteCeiling.hpp"
#include "daily/algorithm/CommonPerformerChangeOrder.hpp"
#include "daily/algorithm/ExclusiveProjectSignups.hpp"
#include "daily/algorithm/CommonAgingServiceQueue.hpp"
#include "daily/algorithm/ReleasedTitleReadingOrder.hpp"
#include "daily/algorithm/DistrictWastedVoteLedger.hpp"
#include "daily/algorithm/DoublingDemandInventory.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
using W = uint32_t;
static U checks;
static void ck(bool x) {
  ++checks;
  assert(x);
}
static mt19937 gen(412394);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
  {

    for (int t = 0; t < 600; ++t) {
      unsigned n = 1 + R(5);
      vector<W> c(n), x(n), ord(n);
      iota(ord.begin(), ord.end(), 0);
      for (auto &y : c) {
        y = R(5);
      }
      sort(ord.begin(), ord.end(),
           [&](auto i, auto j) { return c[i] != c[j] ? c[i] > c[j] : i < j; });
      unsigned v = R(15);
      optional<vector<W>> best;
      vector<int> key;
      auto f = [&](auto &&self, unsigned i, unsigned s) -> void {
        if (i < n) {
          for (x[i] = 0; x[i] <= c[i] && s + x[i] <= v; ++x[i]) {
            self(self, i + 1, s + x[i]);
          }
          return;
        }
        if (s != v) {
          return;
        }
        vector<int> k;
        for (auto y : x) {
          k.push_back(abs(int(n * y) - int(v)));
        }
        sort(k.rbegin(), k.rend());
        for (auto j : ord) {
          k.push_back(-int(x[j]));
        }
        if (!best || k < key) {
          key = k;
          best = x;
        }
      };
      f(f, 0, 0);
      ck(capped_fair_gift_contributions(c, v) == best);
    }
  }
  {

    for (unsigned t = 0; t < 170; ++t) {
      unsigned days = 1 + R(5), cut = R(4);
      RollingFrequencyCutoff a(days, cut);
      vector<vector<string>> h;
      for (unsigned d = 0; d < 20; ++d) {
        vector<string> w(R(20));
        for (auto &x : w) {
          x = string(1 + R(4), char('a' + R(4)));
        }
        a.add_day(w);
        h.push_back(w);
        map<string, long> cnt;
        for (size_t j = h.size() > days ? h.size() - days : 0; j < h.size(); ++j) {
          for (auto &s : h[j]) {
            if (s.size() >= cut) {
              ++cnt[s];
            }
          }
        }
        vector<pair<string, int64_t>> v(cnt.begin(), cnt.end());
        sort(v.begin(), v.end(), [](const auto &x, const auto &y) {
          return x.second != y.second ? x.second > y.second : x.first < y.first;
        });
        unsigned k = R(6);
        if (!k) {
          v.clear();
        } else if (k < v.size()) {
          auto stop = v[k - 1].second;
          while (v.back().second < stop) {
            v.pop_back();
          }
        }
        ck(a.top(k) == v);
      }
    }
  }
  {

    for (unsigned t = 0; t < 600; ++t) {
      map<string, RentalEventBilling::Tariff> cars{{"x", {101, 3, 4}}, {"y", {95, 7, 2}}};
      RentalEventBilling b(cars);
      string name = "p";
      vector<pair<char, W>> v(R(18));
      for (auto &[op, q] : v) {
        op = "pra"[R(3)];
        q = R(5);
        if (op == 'p') {
          b.pickup(name, q % 2 ? "x" : "y");
        }
        if (op == 'r') {
          b.give_back(name, q);
        }
        if (op == 'a') {
          b.damage(name, q);
        }
      }
      map<string, optional<U>> ex;
      if (!v.empty()) {
        size_t i = 0;
        U z = 0;
        bool ok = true;
        while (i < v.size() && ok) {
          if (v[i].first != 'p') {
            ok = false;
            break;
          }
          auto c = cars.at(v[i++].second % 2 ? "x" : "y");
          z += c.pickup;
          while (i < v.size() && v[i].first == 'a') {
            auto price = c.price * v[i++].second;
            z += price / 100 + (price % 100 != 0);
          }
          if (i == v.size() || v[i].first != 'r') {
            ok = false;
          } else {
            z += c.per_km * v[i++].second;
          }
        }
        ex[name] = ok ? optional{z} : nullopt;
      }
      ck(b.charges() == ex);
    }
  }
  {

    for (unsigned t = 0; t < 500; ++t) {
      unsigned n = R(8), k = R(n + 2);
      vector<W> v(n);
      for (auto &x : v) {
        x = 2 * R(3) + 1;
      }
      U best = 0;
      for (unsigned m = 0; m < (1u << n); ++m) {
        if (unsigned(popcount(m)) <= k) {
          U s = 0;
          for (unsigned j = 0; j < n; ++j) {
            s += (m >> j & 1) ? v[j] : v[j] / 2;
          }
          best = max(best, s);
        }
      }
      auto [z, w] = losing_district_vote_ceiling(v, k);
      unsigned win = 0;
      for (unsigned j = 0; j < n; ++j) {
        ck(w[j] <= v[j]);
        win += w[j] > v[j] / 2;
      }
      ck(win <= k && z == best && accumulate(w.begin(), w.end(), U{}) == z);
    }
  }
  {

    for (unsigned t = 0; t < 220; ++t) {
      unsigned n = R(8);
      vector<U> v(n);
      for (auto &x : v) {
        x = R(256);
      }
      vector<unsigned> w(n);
      iota(w.begin(), w.end(), 0);
      auto score = [&](const auto &o) {
        int s = 0;
        for (unsigned i = 1; i < n; ++i) {
          s += popcount(v[o[i]] & v[o[i - 1]]);
        }
        return s;
      };
      int best = 999;
      do {
        best = min(best, score(w));
      } while (next_permutation(w.begin(), w.end()));
      auto [z, q] = common_performer_change_order(v);
      ck(q.size() == n && z == best && score(q) == z);
      sort(q.begin(), q.end());
      ck(q == w);
    }
  }
  {

    for (unsigned t = 0; t < 350; ++t) {
      map<string, vector<string>> s;
      for (unsigned n = R(10); n--;) {
        auto &v = s[to_string(n)];
        for (unsigned m = R(20); m--;) {
          v.push_back(to_string(R(22)));
        }
      }
      auto z = exclusive_project_signups(s);
      ck(z.size() == s.size());
      for (size_t i = 0; i < z.size(); ++i) {
        auto &[g, count] = z[i];
        size_t expected = 0;
        for (unsigned j = 0; j < 22; ++j) {
          auto w = to_string(j);
          int n = 0;
          for (auto &[h, v] : s) {
            n += find(v.begin(), v.end(), w) != v.end();
          }
          auto &v = s[g];
          expected += n == 1 && find(v.begin(), v.end(), w) != v.end();
        }
        ck(count == expected);
        if (i) {
          ck(z[i - 1].second > count || (z[i - 1].second == count && z[i - 1].first < g));
        }
      }
    }
  }
  {

    for (unsigned t = 0; t < 250; ++t) {
      unsigned k = R(10);
      CommonAgingServiceQueue q(k);
      map<string, pair<unsigned, unsigned>> a;
      for (unsigned time = 0; time < 60; ++time) {
        unsigned op = R(3);
        if (!op) {
          auto nm = to_string(time);
          auto p = R(20);
          a[nm] = {time, p};
          q.arrive(time, nm, p);
        } else if (op == 1) {
          auto nm = to_string(R(time + 1));
          ck(q.leave(nm) == bool(a.erase(nm)));
        } else {
          optional<string> best;
          unsigned sc = 0;
          for (auto &[nm, v] : a) {
            auto z = v.second + k * (time - v.first);
            if (!best || z > sc) {
              best = nm;
              sc = z;
            }
          }
          ck(q.serve() == best);
          if (best) {
            a.erase(*best);
          }
        }
      }
    }
  }
  {

    for (unsigned t = 0; t < 500; ++t) {
      unsigned n = R(16);
      vector<ReleasedTitleBook> b;
      for (unsigned i = 0; i < n; ++i) {
        b.push_back({R(20), to_string(R(6)), R(5)});
      }
      vector<U> w(n);
      vector<bool> done(n);
      U now = 0;
      for (unsigned k = 0; k < n;) {
        unsigned best = n;
        for (unsigned j = 0; j < n; ++j) {
          if (!done[j] && b[j].arrival <= now && (best == n || b[j].title < b[best].title)) {
            best = j;
          }
        }
        if (best == n) {
          ++now;
        } else {
          done[best] = true;
          now += b[best].length;
          w[best] = now;
          ++k;
        }
      }
      ck(w == released_title_reading_order(b));
    }
  }
  {

    for (unsigned a = 0; a <= 16; ++a) {
      for (unsigned b = 0; b <= 16; ++b) {
        if (a != b) {
          vector<tuple<size_t, W, W>> p{{0, a / 2, b / 2}, {0, a - a / 2, b - b / 2}};
          auto z = district_wasted_vote_ledger(1, p);
          unsigned need = 0;
          while (need <= a + b - need) {
            ++need;
          }
          auto x = a - (a > b ? need : 0), y = b - (b > a ? need : 0);
          ck(z.district[0].a_wins == (a > b) && z.district[0].wasted_a == x &&
             z.district[0].wasted_b == y && z.total == a + b &&
             z.gap_numerator == max(x, y) - min(x, y));
        }
      }
    }
  }
  {

    for (unsigned t = 0; t < 2000; ++t) {
      U x = R(12), first = x;
      unsigned m = 1 + R(11);
      vector<U> v(R(18));
      for (auto &y : v) {
        y = R(24);
      }
      optional<size_t> bad;
      for (size_t j = 0; j < v.size(); ++j) {
        x *= 2;
        if (v[j] > x) {
          bad = j;
          break;
        }
        x -= v[j];
      }
      auto z = doubling_demand_inventory(v, first, m);
      ck(z.first_shortage == bad && (bad || z.final_residue == x % m));
    }
    const U hi = numeric_limits<U>::max();
    vector<U> v{hi, hi};
    auto z = doubling_demand_inventory(v, hi, 97);
    ck(!z.first_shortage && z.final_residue == hi % 97);
  }
  cout << checks << " independent checks passed\n";
}

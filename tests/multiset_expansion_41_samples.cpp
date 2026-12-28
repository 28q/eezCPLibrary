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
int main(int argc, char **argv) {
  if (argc != 2) {
    return 1;
  }
  string id = argv[1];
  cout << setprecision(16);
  if (id == "ka_fairdivision") {
    unsigned T;
    cin >> T;
    while (T--) {
      unsigned p, n;
      cin >> p >> n;
      vector<W> c(n);
      for (auto &x : c) {
        cin >> x;
      }
      auto z = capped_fair_gift_contributions(c, p);
      if (!z) {
        cout << "IMPOSSIBLE";
      } else {
        for (auto x : *z) {
          cout << x << " ";
        }
      }
      cout << "\n";
    }
    return 0;
  }
  if (id == "ka_trendingtopic") {
    RollingFrequencyCutoff a(7, 4);
    string s;
    while (cin >> s) {
      if (s == "<text>") {
        vector<string> w;
        while (cin >> s && s != "</text>") {
          w.push_back(s);
        }
        a.add_day(w);
      } else {
        unsigned n;
        cin >> n >> s;
        cout << "<top " << n << ">\n";
        for (auto &[w, k] : a.top(n)) {
          cout << w << " " << k << "\n";
        }
        cout << "</top>\n";
      }
    }
    return 0;
  }
  if (id == "ka_administrativeproblems") {
    unsigned T;
    cin >> T;
    while (T--) {
      unsigned n, m;
      cin >> n >> m;
      map<string, RentalEventBilling::Tariff> cars;
      while (n--) {
        string z;
        RentalEventBilling::Tariff p;
        cin >> z >> p.price >> p.pickup >> p.per_km;
        cars[z] = p;
      }
      RentalEventBilling b(cars);
      while (m--) {
        unsigned time;
        string name;
        char op;
        cin >> time >> name >> op;
        if (op == 'p') {
          string model;
          cin >> model;
          b.pickup(name, model);
        } else {
          W q;
          cin >> q;
          if (op == 'a') {
            b.damage(name, q);
          } else {
            b.give_back(name, q);
          }
        }
      }
      for (auto &[n, z] : b.charges()) {
        cout << n << " ";
        if (z) {
          cout << *z;
        } else {
          cout << "INCONSISTENT";
        }
        cout << "\n";
      }
    }
    return 0;
  }
  if (id == "ka_electionparadox") {
    unsigned n;
    cin >> n;
    vector<W> v(n);
    for (auto &x : v) {
      cin >> x;
    }
    cout << losing_district_vote_ceiling(v, n / 2).first;
    return 0;
  }
  if (id == "ka_dancerecital") {
    unsigned n;
    cin >> n;
    vector<U> v(n);
    for (auto &x : v) {
      string s;
      cin >> s;
      for (char c : s) {
        x |= U{1} << (c - 'A');
      }
    }
    cout << common_performer_change_order(v).first;
    return 0;
  }
  if (id == "ka_opensource") {
    string z, g;
    map<string, vector<string>> s;
    while (getline(cin, z) && z != "0") {
      if (z == "1") {
        for (auto &[name, n] : exclusive_project_signups(s)) {
          cout << name << " " << n << "\n";
        }
        s.clear();
      } else if (!z.empty() && z[0] >= 'A' && z[0] <= 'Z') {
        g = z;
        s[g];
      } else {
        s[g].push_back(z);
      }
    }
    return 0;
  }
  if (id == "ka_clinic") {
    unsigned n, k;
    cin >> n >> k;
    CommonAgingServiceQueue q(k);
    while (n--) {
      unsigned op, t;
      cin >> op >> t;
      if (op == 2) {
        cout << q.serve().value_or("doctor takes a break") << "\n";
      } else {
        string s;
        cin >> s;
        if (op == 1) {
          unsigned v;
          cin >> v;
          q.arrive(t, s, v);
        } else {
          q.leave(s);
        }
      }
    }
    return 0;
  }
  if (id == "ka_janeeyre") {
    unsigned n, m, k;
    cin >> n >> m >> k;
    vector<ReleasedTitleBook> b{{0, "Jane Eyre", k}};
    for (unsigned j = 0; j < n + m; ++j) {
      ReleasedTitleBook z{};
      if (j >= n) {
        cin >> z.arrival;
      }
      cin >> quoted(z.title) >> z.length;
      b.push_back(z);
    }
    cout << released_title_reading_order(b)[0];
    return 0;
  }
  if (id == "ka_gerrymandering") {
    unsigned n, d;
    cin >> n >> d;
    vector<tuple<size_t, W, W>> v(n);
    for (auto &[i, a, b] : v) {
      cin >> i >> a >> b;
      --i;
    }
    auto z = district_wasted_vote_ledger(d, v);
    for (auto r : z.district) {
      cout << (r.a_wins ? 'A' : 'B') << " " << r.wasted_a << " " << r.wasted_b << "\n";
    }
    cout << fixed << setprecision(10) << double(z.gap_numerator) / z.total;
    return 0;
  }
  if (id == "ka_disastrousdoubling") {
    unsigned n;
    cin >> n;
    vector<U> v(n);
    for (auto &x : v) {
      cin >> x;
    }
    auto z = doubling_demand_inventory(v, 1, 1000000007);
    if (z.first_shortage) {
      cout << "error";
    } else {
      cout << z.final_residue;
    }
    return 0;
  }
  return 2;
}

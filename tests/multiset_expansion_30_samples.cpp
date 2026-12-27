#include "daily/algorithm/AdjacentGearRatioSpread.hpp"
#include "daily/algorithm/ThreeVendorCompatibilityPackage.hpp"
#include "daily/algorithm/ReciprocalExchangePartners.hpp"
#include "daily/algorithm/RepeatedEightCoinVend.hpp"
#include "daily/algorithm/TwoKindConsistentBallots.hpp"
#include "daily/algorithm/RedundantSubjectStaffing.hpp"
#include "daily/algorithm/TwoLabLotAllocation.hpp"
#include "daily/algorithm/KnockoutWalkoverRounds.hpp"
#include "daily/algorithm/AtLeastPackagePriceTable.hpp"
#include "daily/algorithm/DelayedSupplyBatchCommitments.hpp"
#include "daily/algorithm/SpareChopstickTripleCost.hpp"
#include "daily/algorithm/AlternatingColorFloorTower.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
using namespace eez::daily;
using namespace std;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    unsigned n;
    if (id == "11242") {
        unsigned m;
        while (cin >> n && n) {
            cin >> m;
            vector<unsigned> a(n), b(m);
            for (auto &x : a)
                cin >> x;
            for (auto &x : b)
                cin >> x;
            auto z = adjacent_gear_ratio_spread(a, b);
            cout << fixed << setprecision(2) << double(z->first) / z->second << '\n';
        }
    } else if (id == "10662") {
        array<unsigned, 3> size;
        while (cin >> size[0] >> size[1] >> size[2]) {
            array<vector<uint32_t>, 3> p;
            array<vector<vector<uint8_t>>, 3> ok;
            for (unsigned t = 0; t < 3; ++t) {
                p[t].resize(size[t]);
                ok[t].resize(size[t]);
                for (unsigned i = 0; i < size[t]; ++i) {
                    cin >> p[t][i];
                    for (unsigned j = 0; j < size[(t + 1) % 3]; ++j) {
                        unsigned x;
                        cin >> x;
                        ok[t][i].push_back(!x);
                    }
                }
            }
            auto z = three_vendor_compatibility_package(p, ok);
            if (!z)
                cout << "Don't get married!\n";
            else
                cout << z->companies[0] << ' ' << z->companies[1] << ' ' << z->companies[2] << ':' << z->price
                     << '\n';
        }
    } else if (id == "10763") {
        while (cin >> n && n) {
            vector<pair<uint32_t, uint32_t>> a(n);
            for (auto &[x, y] : a)
                cin >> x >> y;
            cout << (reciprocal_exchange_partners(a) ? "YES" : "NO") << '\n';
        }
    } else if (id == "10626") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned a, b, c;
            cin >> n >> a >> b >> c;
            cout << *repeated_eight_coin_vend(n, a, b, c) << '\n';
        }
    } else if (id == "12168") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned c, d;
            cin >> c >> d >> n;
            vector<KeepRejectBallot> a;
            while (n--) {
                char s, u;
                unsigned x, y;
                cin >> s >> x >> u >> y;
                a.push_back({s == 'C', x, y});
            }
            cout << two_kind_consistent_ballots(a).size() << '\n';
        }
    } else if (id == "10817") {
        unsigned m, t;
        while (cin >> n >> m >> t && n) {
            vector<unsigned> d(n, 2);
            vector<StaffSkillOffer> a;
            string line;
            getline(cin, line);
            for (unsigned i = 0; i < m + t; ++i) {
                getline(cin, line);
                istringstream in(line);
                unsigned w, s, mask = 0;
                in >> w;
                while (in >> s)
                    mask |= 1u << (s - 1);
                a.push_back({w, mask, i < m});
            }
            cout << *redundant_subject_staffing(d, a) << '\n';
        }
    } else if (id == "10086") {
        unsigned c;
        while (cin >> n >> c && (n || c)) {
            unsigned t;
            cin >> t;
            vector<LaboratoryLot> a(t);
            for (auto &l : a) {
                unsigned m;
                cin >> m;
                l.first.resize(m + 1);
                l.second.resize(m + 1);
                for (unsigned i = 1; i <= m; ++i)
                    cin >> l.first[i];
                for (unsigned i = 1; i <= m; ++i)
                    cin >> l.second[i];
            }
            auto z = two_lab_lot_allocation(a, n);
            uint64_t s = 0;
            unsigned f = 0, g = 0;
            for (unsigned i = 0; i < t; ++i) {
                auto q = z->first_counts[i], r = unsigned(a[i].first.size() - 1) - q;
                s += a[i].first.at(q) + a[i].second.at(r);
                f += q;
                g += r;
            }
            assert(f == n && g == c && s == z->price);
            cout << s << '\n';
        }
    } else if (id == "1241") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned m;
            cin >> n >> m;
            vector<unsigned> a(m);
            for (auto &x : a) {
                cin >> x;
                --x;
            }
            cout << knockout_walkover_rounds(n, a).total << '\n';
        }
    } else if (id == "10980") {
        string price, line;
        unsigned m, num = 0;
        auto cents = [](string s) {
            auto j = s.find('.');
            return unsigned(stoul(s.substr(0, j)) * 100 + stoul(s.substr(j + 1)));
        };
        while (cin >> price >> m) {
            vector<pair<uint32_t, uint32_t>> p{{1, cents(price)}};
            for (unsigned i = 0; i < m; ++i) {
                unsigned a;
                cin >> a >> price;
                p.emplace_back(a, cents(price));
            }
            getline(cin, line);
            getline(cin, line);
            istringstream is(line);
            vector<unsigned> q;
            for (unsigned a; is >> a;)
                q.push_back(a);
            auto z = at_least_package_price_table(p, *max_element(q.begin(), q.end()));
            cout << "Case " << ++num << ":\n";
            for (auto a : q)
                cout << "Buy " << a << " for $" << *z[a] / 100 << '.' << setw(2) << setfill('0')
                     << *z[a] % 100 << '\n';
        }
    } else if (id == "11608") {
        int init;
        unsigned num = 0;
        while (cin >> init && init >= 0) {
            vector<pair<uint32_t, uint32_t>> p(12);
            for (auto &x : p)
                cin >> x.first;
            for (auto &x : p)
                cin >> x.second;
            cout << "Case " << ++num << ":\n";
            for (auto z : delayed_supply_batch_commitments(init, p))
                cout << (z.filled ? "No problem! :D" : "No problem. :(") << '\n';
        }
    } else if (id == "10271") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned k;
            cin >> k >> n;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << *spare_chopstick_triple_cost(a, k + 8) << '\n';
        }
    } else if (id == "11039") {
        unsigned t;
        cin >> t;
        while (t--) {
            cin >> n;
            vector<pair<uint32_t, uint32_t>> a(n);
            for (auto &x : a) {
                int v;
                cin >> v;
                x = {unsigned(abs(v)), unsigned(v < 0)};
            }
            cout << alternating_color_floor_tower(a).size() << '\n';
        }
    } else
        return 1;
}

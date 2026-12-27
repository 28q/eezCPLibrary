#include "daily/algorithm/FavoriteLabelHandAllocation.hpp"
#include "daily/algorithm/FixedWithdrawalShareThreshold.hpp"
#include "daily/algorithm/CheapestTaggedStockDispatch.hpp"
#include "daily/algorithm/DonationCapRanking.hpp"
#include "daily/algorithm/IndependentSecondBidMean.hpp"
#include "daily/algorithm/FixedFeeDeadlineRecruitment.hpp"
#include "daily/algorithm/RandomOrderCapacityPrefix.hpp"
#include "daily/algorithm/IndependentSetupPaybackDay.hpp"
#include "daily/algorithm/PriorityFallbackRoundDraft.hpp"
#include "daily/algorithm/BottleneckNoOverflowFill.hpp"
#include "daily/algorithm/PerPeriodPriceMenuInventory.hpp"
#include "daily/algorithm/RotatingDoublesStreaks.hpp"
#include <cassert>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    unsigned n, m, k;
    cout << setprecision(14);
    if (id == "999F") {
        cin >> n >> k;
        vector<uint32_t> a(n * k), f(n), j(k + 1);
        for (auto &v : a)
            cin >> v;
        for (auto &v : f)
            cin >> v;
        for (unsigned t = 1; t <= k; ++t)
            cin >> j[t];
        cout << favorite_label_hand_allocation(a, f, j);
    } else if (id == "991C") {
        uint64_t a;
        cin >> a;
        cout << *fixed_withdrawal_share_threshold(a, a / 2 + a % 2);
    } else if (id == "799B") {
        cin >> n;
        vector<TaggedSaleItem> v(n);
        for (auto &x : v)
            cin >> x.price;
        for (unsigned l = 0; l < 2; ++l)
            for (auto &x : v) {
                unsigned c;
                cin >> c;
                x.tags.push_back(c);
            }
        cin >> m;
        vector<uint32_t> q(m);
        for (auto &x : q)
            cin >> x;
        for (auto y : cheapest_tagged_stock_dispatch(v, q))
            if (y)
                cout << v[*y].price << ' ';
            else
                cout << "-1 ";
    } else if (id == "725D") {
        uint64_t s, dummy;
        cin >> n >> s >> dummy;
        vector<pair<uint64_t, uint64_t>> a(n - 1);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << donation_cap_ranking(s, a).rank;
    } else if (id == "513C") {
        cin >> n;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << independent_second_bid_mean(a);
    } else if (id == "377B") {
        uint64_t b;
        cin >> n >> m >> b;
        vector<uint32_t> a(m);
        vector<pair<uint32_t, uint32_t>> w(n);
        for (auto &x : a)
            cin >> x;
        for (auto &[x, y] : w)
            cin >> x;
        for (auto &[x, y] : w)
            cin >> y;
        auto z = fixed_fee_deadline_recruitment(a, w, b);
        if (!z)
            cout << "NO";
        else {
            vector<unsigned> load(n);
            uint64_t paid = 0;
            for (unsigned i = 0; i < m; ++i) {
                auto j = z->assigned.at(i);
                assert(w.at(j).first >= a[i]);
                if (!load.at(j)++)
                    paid += w[j].second;
            }
            assert(paid == z->fee && paid <= b && *max_element(load.begin(), load.end()) == z->days);
            cout << "YES " << z->days;
        }
    } else if (id == "261B") {
        cin >> n;
        vector<uint32_t> w(n);
        for (auto &x : w)
            cin >> x;
        cin >> k;
        cout << random_order_capacity_prefix(w, k).mean;
    } else if (id == "financialplanning") {
        uint64_t b;
        cin >> n >> b;
        vector<pair<uint32_t, uint32_t>> p(n);
        for (auto &[x, y] : p)
            cin >> x >> y;
        cout << independent_setup_payback_day(p, b)->day;
    } else if (id == "fantasydraft") {
        cin >> n >> k;
        vector<vector<string>> private_ranks(n);
        for (auto &v : private_ranks) {
            cin >> m;
            v.resize(m);
            for (auto &s : v)
                cin >> s;
        }
        cin >> m;
        vector<string> names(m);
        map<string, size_t> idx;
        for (unsigned j = 0; j < m; ++j) {
            cin >> names[j];
            idx[names[j]] = j;
        }
        vector<vector<size_t>> r(n);
        for (unsigned i = 0; i < n; ++i)
            for (const auto &s : private_ranks[i])
                r[i].push_back(idx.at(s));
        for (auto &v : priority_fallback_round_draft(m, r, k)) {
            for (auto j : v)
                cout << names[j] << ' ';
            cout << '\n';
        }
    } else if (id.starts_with("inflation")) {
        cin >> n;
        vector<uint32_t> a(n), c(n);
        for (auto &x : a)
            cin >> x;
        iota(c.begin(), c.end(), 1u);
        auto z = bottleneck_no_overflow_fill(a, c);
        if (!z)
            cout << "impossible";
        else
            cout << static_cast<long double>(z->numerator) / z->denominator;
    } else if (id == "ticketpricing") {
        cin >> n >> m;
        vector<vector<pair<uint32_t, uint32_t>>> v(m + 1);
        for (auto &a : v) {
            cin >> k;
            a.resize(k);
            for (auto &[x, y] : a)
                cin >> x;
            for (auto &[x, y] : a)
                cin >> y;
        }
        auto z = per_period_price_menu_inventory(n, v);
        cout << z.revenue << ' ' << v[0][z.choice[0]].first;
    } else if (id == "foosball") {
        cin >> n;
        vector<string> names(n);
        for (auto &s : names)
            cin >> s;
        string t;
        cin >> t;
        vector<unsigned> side;
        for (auto c : t)
            side.push_back(c == 'B');
        for (auto [x, y] : rotating_doubles_streaks(n, side).teams)
            cout << names[x] << ' ' << names[y] << '\n';
    } else
        return 2;
}

#include "daily/algorithm/EarliestExchangePurchases.hpp"
#include "daily/algorithm/TwoSwapBagBalance.hpp"
#include "daily/algorithm/TwoPackChargeLifetime.hpp"
#include "daily/algorithm/PreparationAndPrebuiltOffers.hpp"
#include "daily/algorithm/TwoSessionAttendanceSplit.hpp"
#include "daily/algorithm/BalancedFinalistWinDepth.hpp"
#include "daily/algorithm/ParityTargetRemovalGame.hpp"
#include "daily/algorithm/PrefixHullPurchaseCost.hpp"
#include "daily/algorithm/PatientServiceQueueOrder.hpp"
#include "daily/algorithm/EqualNeighborCountSpectrum.hpp"
#include "daily/algorithm/AbsentBidderAuction.hpp"
#include "daily/algorithm/OrderedFractionalCupFill.hpp"
#include <cassert>
#include <iostream>
#include <string>
#include <set>
using namespace eez::daily;
using namespace std;
using U = uint64_t;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string s = argv[1];
    if (s == "735C") {
        uint64_t v;
        cin >> v;
        cout << balanced_finalist_win_depth(v);
        return 0;
    }
    unsigned n;
    cin >> n;
    if (s == "609D") {
        unsigned m, k;
        U budget;
        cin >> m >> k >> budget;
        vector<vector<uint32_t>> r(2, vector<uint32_t>(n));
        for (auto &row : r)
            for (auto &x : row)
                cin >> x;
        vector<pair<size_t, uint32_t>> g(m);
        for (auto &[c, x] : g) {
            cin >> c >> x;
            --c;
        }
        auto a = earliest_exchange_purchases(r, g, k, budget);
        if (!a) {
            cout << -1;
            return 0;
        }
        set<size_t> seen;
        U cost = 0;
        for (auto [i, d] : a->purchases) {
            assert(i < m && d <= a->day && seen.insert(i).second);
            cost += U(g[i].second) * r[g[i].first][d];
        }
        assert(seen.size() == k && cost == a->cost && cost <= budget);
        cout << a->day + 1;
    } else if (s == "620D") {
        vector<int32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cin >> n;
        vector<int32_t> b(n);
        for (auto &x : b)
            cin >> x;
        auto z = two_swap_bag_balance(a, b);
        assert(z.swaps.size() <= 2);
        for (auto [i, j] : z.swaps)
            swap(a.at(i), b.at(j));
        assert(z.gap ==
               abs(accumulate(a.begin(), a.end(), int64_t{}) - accumulate(b.begin(), b.end(), int64_t{})));
        cout << z.gap;
    } else if (s == "651A") {
        unsigned b;
        cin >> b;
        cout << two_pack_charge_lifetime(n, b);
    } else if (s == "734C") {
        unsigned m, k, u, p;
        cin >> m >> k >> u >> p;
        vector<pair<uint32_t, uint32_t>> a(m), b(k);
        for (auto &x : a)
            cin >> x.second;
        for (auto &x : a)
            cin >> x.first;
        for (auto &x : b)
            cin >> x.second;
        for (auto &x : b)
            cin >> x.first;
        cout << preparation_and_prebuilt_offers(n, u, a, b, p).time;
    } else if (s == "1598B") {
        while (n--) {
            unsigned m;
            cin >> m;
            vector<vector<uint8_t>> a(m, vector<uint8_t>(5));
            for (auto &row : a)
                for (auto &x : row) {
                    unsigned v;
                    cin >> v;
                    x = v;
                }
            auto z = two_session_attendance_split(a, 5, m / 2);
            if (z) {
                assert(z->first != z->second &&
                       unsigned(count(z->assigned.begin(), z->assigned.end(), z->first)) == m / 2);
                for (unsigned i = 0; i < m; ++i)
                    assert(a[i][z->assigned[i]]);
            }
            cout << (z ? "YES" : "NO") << '\n';
        }
    } else if (s == "735C") {
        cout << balanced_finalist_win_depth(n);
    } else if (s == "549C") {
        unsigned k, o = 0;
        cin >> k;
        for (unsigned i = 0, x; i < n; ++i) {
            cin >> x;
            o += x % 2;
        }
        cout << (parity_target_removal_game(o, n - o, k) ? "Stannis" : "Daenerys");
    } else if (s == "1621B") {
        while (n--) {
            unsigned m;
            cin >> m;
            vector<HullPurchaseOffer> a(m);
            for (auto &x : a)
                cin >> x.left >> x.right >> x.price;
            for (auto z : prefix_hull_purchase_cost(a))
                cout << z.cost << '\n';
        }
    } else if (s == "545D") {
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << patient_service_queue_order(a).satisfied;
    } else if (s == "1574B") {
        while (n--) {
            vector<uint32_t> a(3);
            unsigned k;
            cin >> a[0] >> a[1] >> a[2] >> k;
            auto [lo, hi] = equal_neighbor_count_spectrum(a);
            cout << (lo <= k && k <= hi ? "YES" : "NO") << '\n';
        }
    } else if (s == "749D") {
        vector<pair<uint32_t, U>> a(n);
        for (auto &[i, v] : a)
            cin >> i >> v;
        AbsentBidderAuction q(a);
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned m;
            cin >> m;
            vector<uint32_t> b(m);
            for (auto &x : b)
                cin >> x;
            auto z = q.query(b);
            if (z)
                cout << z->first << ' ' << z->second << '\n';
            else
                cout << "0 0\n";
        }
    } else if (s == "808C") {
        U w;
        cin >> w;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = ordered_fractional_cup_fill(a, w);
        if (z) {
            assert(accumulate(z->begin(), z->end(), U{}) == w);
            for (unsigned i = 0; i < n; ++i) {
                assert((*z)[i] <= a[i] && (*z)[i] * 2 >= a[i]);
                for (unsigned j = 0; j < n; ++j)
                    if (a[i] > a[j])
                        assert((*z)[i] >= (*z)[j]);
            }
        }
        cout << bool(z);
    } else
        return 1;
}

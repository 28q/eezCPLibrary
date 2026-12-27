#include "daily/algorithm/LongestLegMajorityRemoval.hpp"
#include "daily/algorithm/FancyDenominationPayment.hpp"
#include "daily/algorithm/MexRemovalCostPath.hpp"
#include "daily/algorithm/SynchronizedHalfPeriod.hpp"
#include "daily/algorithm/PrebidAlternatingDraft.hpp"
#include "daily/algorithm/UniversalTriangleCopies.hpp"
#include "daily/algorithm/BagSeparationThreshold.hpp"
#include "daily/algorithm/MaximumLargerNumeratorRemainder.hpp"
#include "daily/algorithm/TwoAndThreePointLine.hpp"
#include "daily/algorithm/BugBudgetLineAllocation.hpp"
#include "daily/algorithm/BalancedPlaylistQuota.hpp"
#include "daily/algorithm/CompatiblePortPurchases.hpp"
#include <iostream>
#include <string>
#include <cassert>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string s = argv[1];
    unsigned n;
    cin >> n;
    if (s == "557C") {
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &x : a)
            cin >> x.first;
        for (auto &x : a)
            cin >> x.second;
        cout << longest_leg_majority_removal(a)->first;
    } else if (s == "1860B") {
        while (n--) {
            U m, k, a, b;
            cin >> m >> k >> a >> b;
            cout << fancy_denomination_payment(m, k, a, b).extra << '\n';
        }
    } else if (s == "1875D") {
        while (n--) {
            unsigned t;
            cin >> t;
            vector<uint32_t> a(t);
            for (auto &x : a)
                cin >> x;
            cout << mex_removal_cost_path(a).cost << '\n';
        }
    } else if (s == "1993C") {
        while (n--) {
            unsigned t;
            U k;
            cin >> t >> k;
            vector<U> a(t);
            for (auto &x : a)
                cin >> x;
            auto z = synchronized_half_period(a, k);
            if (z)
                cout << z->first;
            else
                cout << -1;
            cout << '\n';
        }
    } else if (s == "2004C") {
        while (n--) {
            unsigned t;
            U k;
            cin >> t >> k;
            vector<uint32_t> a(t);
            for (auto &x : a)
                cin >> x;
            cout << prebid_alternating_draft(a, k).gap << '\n';
        }
    } else if (s == "2032C") {
        while (n--) {
            unsigned t;
            cin >> t;
            vector<uint32_t> a(t);
            for (auto &x : a)
                cin >> x;
            cout << universal_triangle_copies(a).size() << '\n';
        }
    } else if (s == "439D") {
        unsigned m;
        cin >> m;
        vector<int32_t> a(n), b(m);
        for (auto &x : a)
            cin >> x;
        for (auto &x : b)
            cin >> x;
        cout << bag_separation_threshold(a, b).first;
    } else if (s == "484B") {
        vector<unsigned> a(n);
        for (auto &x : a)
            cin >> x;
        cout << maximum_larger_numerator_remainder(a)->remainder;
    } else if (s == "493C") {
        vector<unsigned> a(n);
        for (auto &x : a)
            cin >> x;
        unsigned m;
        cin >> m;
        vector<unsigned> b(m);
        for (auto &x : b)
            cin >> x;
        auto z = two_and_three_point_line(a, b);
        cout << z.first << ':' << z.second;
    } else if (s == "543A") {
        unsigned l, b, m;
        cin >> l >> b >> m;
        vector<unsigned> a(n);
        for (auto &x : a)
            cin >> x;
        cout << bug_budget_line_allocation(a, l, b, m);
    } else if (s == "723C") {
        unsigned m;
        cin >> m;
        vector<int32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = balanced_playlist_quota(a, m);
        set<size_t> seen;
        for (auto [i, v] : z.edits) {
            assert(seen.insert(i).second && i < n && v && v <= m && a[i] != int(v));
            a[i] = v;
        }
        vector<unsigned> cnt(m);
        for (auto x : a)
            if (x >= 1 && static_cast<unsigned>(x) <= m)
                ++cnt[x - 1];
        assert(*min_element(cnt.begin(), cnt.end()) == z.minimum);
        cout << z.minimum << ' ' << z.edits.size();
    } else if (s == "762B") {
        size_t b, u, m;
        cin >> b >> u >> m;
        vector<size_t> port{n, b};
        vector<pair<unsigned, uint32_t>> a(m);
        for (auto &[t, c] : a) {
            string name;
            cin >> c >> name;
            t = name == "USB" ? 0 : 1;
        }
        auto z = compatible_port_purchases(a, port, u);
        cout << z.devices.size() << ' ' << z.cost;
    } else
        return 2;
}

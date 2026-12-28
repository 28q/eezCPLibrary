#include "daily/algorithm/ReviewLimitedStorePrice.hpp"
#include "daily/algorithm/AdversarialFreeItemResale.hpp"
#include "daily/algorithm/GreedyJewelStallPrices.hpp"
#include "daily/algorithm/ReleasedTaskAttendance.hpp"
#include "daily/algorithm/BudgetRoundRobinPlacement.hpp"
#include "daily/algorithm/CaptainBoostedTeams.hpp"
#include "daily/algorithm/ThreePowerWeightDivisions.hpp"
#include "daily/algorithm/FirstExcessBanknoteAmount.hpp"
#include "daily/algorithm/SparseForbiddenCourseMenu.hpp"
#include "daily/algorithm/ThreeColorSquaredDispersion.hpp"
#include "daily/algorithm/StreamingCompleteKits.hpp"
#include "daily/algorithm/GeometricThematicContests.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <string>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string s = argv[1];
    unsigned n;
    cin >> n;
    if (s == "2051E" || s == "1969D") {
        while (n--) {
            unsigned m, k;
            cin >> m >> k;
            vector<pair<uint32_t, uint32_t>> a(m);
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            if (s == "2051E")
                cout << review_limited_store_price(a, k).revenue << '\n';
            else
                cout << adversarial_free_item_resale(a, k).profit << '\n';
        }
    } else if (s == "1951D") {
        while (n--) {
            U m, k;
            cin >> m >> k;
            auto z = greedy_jewel_stall_prices(m, k);
            if (z) {
                U count = 0;
                assert(z->size() <= 60);
                for (auto p : *z) {
                    assert(p);
                    count += m / p;
                    m %= p;
                }
                assert(count == k);
            }
            cout << (z ? "YES" : "NO") << '\n';
        }
    } else if (s == "1902B") {
        while (n--) {
            unsigned m, l, t;
            U goal;
            cin >> m >> goal >> l >> t;
            cout << m - *released_task_attendance(m, goal, l, t) << '\n';
        }
    } else if (s == "1783C") {
        while (n--) {
            unsigned m;
            U p;
            cin >> m >> p;
            vector<uint32_t> a(m);
            for (auto &v : a)
                cin >> v;
            cout << budget_round_robin_placement(a, p).rank << '\n';
        }
    } else if (s == "1725B") {
        U p;
        cin >> p;
        vector<uint32_t> a(n);
        for (auto &v : a)
            cin >> v;
        cout << captain_boosted_teams(a, p).size();
    } else if (s == "1626D") {
        while (n--) {
            unsigned m;
            cin >> m;
            vector<int32_t> a(m);
            for (auto &x : a)
                cin >> x;
            cout << three_power_weight_divisions(a).added << '\n';
        }
    } else if (s == "1606C") {
        while (n--) {
            unsigned m, k;
            cin >> m >> k;
            vector<U> a(m);
            for (auto &x : a) {
                unsigned exp;
                cin >> exp;
                x = 1;
                while (exp--)
                    x *= 10;
            }
            cout << first_excess_banknote_amount(a, k).amount << '\n';
        }
    } else if (s == "1487E") {
        vector<unsigned> sz(4);
        sz[0] = n;
        cin >> sz[1] >> sz[2] >> sz[3];
        vector<vector<uint32_t>> a(4);
        for (unsigned j = 0; j < 4; ++j) {
            a[j].resize(sz[j]);
            for (auto &v : a[j])
                cin >> v;
        }
        vector<vector<pair<size_t, size_t>>> f(3);
        for (auto &v : f) {
            unsigned m;
            cin >> m;
            while (m--) {
                unsigned x, y;
                cin >> x >> y;
                v.emplace_back(x - 1, y - 1);
            }
        }
        auto z = sparse_forbidden_course_menu(a, f);
        if (z)
            cout << z->cost;
        else
            cout << -1;
    } else if (s == "1336B") {
        while (n--) {
            array<unsigned, 3> sz;
            cin >> sz[0] >> sz[1] >> sz[2];
            array<vector<int32_t>, 3> groups;
            for (unsigned i = 0; i < 3; ++i) {
                groups[i].resize(sz[i]);
                for (auto &v : groups[i])
                    cin >> v;
            }
            cout << three_color_squared_dispersion(groups)->score << '\n';
        }
    } else if (s == "1100B") {
        unsigned m;
        cin >> m;
        vector<size_t> a(m);
        for (auto &x : a) {
            cin >> x;
            --x;
        }
        vector<uint32_t> need(n, 1);
        size_t prev = 0;
        for (auto z : streaming_complete_kits(need, a)) {
            cout << (prev < z);
            prev = z;
        }
    } else if (s == "1077E") {
        map<int, uint32_t> counts;
        for (unsigned i = 0; i < n; ++i) {
            int v;
            cin >> v;
            ++counts[v];
        }
        vector<uint32_t> f;
        for (auto kv : counts)
            f.push_back(kv.second);
        cout << geometric_thematic_contests(f).total;
    } else
        return 1;
}

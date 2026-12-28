#include "daily/algorithm/GiftBoxOrUpgradeAllocation.hpp"
#include "daily/algorithm/SharedDiscountRetagProfit.hpp"
#include "daily/algorithm/BudgetPrefixRecordGifts.hpp"
#include "daily/algorithm/CommonAndPrivateRoundStock.hpp"
#include "daily/algorithm/BoostedExcludedMedianScore.hpp"
#include "daily/algorithm/MajorMinorStockQueue.hpp"
#include "daily/algorithm/RemovableCoverageProviders.hpp"
#include "daily/algorithm/AdaptiveWinnerStaysTournament.hpp"
#include "daily/algorithm/ReservedTeamPeerProbability.hpp"
#include "daily/algorithm/SeededTwoKindCloning.hpp"
#include "daily/algorithm/IncumbentStreakChampion.hpp"
#include "daily/algorithm/UnlabeledCircularGroupCounts.hpp"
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
    if (argc != 2)
        return 1;
    string id = argv[1];
    cout << setprecision(16);
    if (id == "CF2182E") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, m;
            U b;
            cin >> n >> m >> b;
            vector<W> x(m);
            for (auto &v : x)
                cin >> v;
            vector<array<W, 3>> f(n);
            for (auto &v : f)
                for (auto &y : v)
                    cin >> y;
            cout << *gift_box_or_upgrade_allocation(x, f, b) << " ";
        }
        return 0;
    }
    if (id == "CF2144D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, f;
            cin >> n >> f;
            vector<W> a(n);
            for (auto &x : a)
                cin >> x;
            cout << shared_discount_retag_profit(a, f).first << " ";
        }
        return 0;
    }
    if (id == "CF2174B") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, k;
            cin >> n >> k;
            vector<W> a(n);
            for (auto &x : a)
                cin >> x;
            cout << budget_prefix_record_gifts(a, k) << " ";
        }
        return 0;
    }
    if (id == "CF2182D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, pool;
            cin >> n >> pool;
            vector<W> a(n);
            for (auto &x : a)
                cin >> x;
            cout << common_and_private_round_stock(pool, a) << " ";
        }
        return 0;
    }
    if (id == "CF1998C") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            U k;
            cin >> n >> k;
            vector<W> a(n);
            vector<unsigned> f(n);
            for (auto &x : a)
                cin >> x;
            for (auto &x : f)
                cin >> x;
            cout << boosted_excluded_median_score(a, f, k) << " ";
        }
        return 0;
    }
    if (id == "CF1371C") {
        unsigned t;
        cin >> t;
        while (t--) {
            U a, b, x, y;
            cin >> a >> b >> x >> y;
            cout << (major_minor_stock_queue(a, b, x, y) ? "Yes " : "No ");
        }
        return 0;
    }
    if (id == "CF985B") {
        unsigned n, m;
        cin >> n >> m;
        vector<unsigned> r(m, 1);
        vector<vector<size_t>> p(n);
        for (auto &v : p) {
            string s;
            cin >> s;
            for (unsigned i = 0; i < m; ++i)
                if (s[i] == '1')
                    v.push_back(i);
        }
        cout << (removable_coverage_providers(r, p).empty() ? "NO" : "YES");
        return 0;
    }
    if (id == "CF678E") {
        unsigned n;
        cin >> n;
        vector<vector<double>> p(n, vector<double>(n));
        for (auto &v : p)
            for (auto &x : v)
                cin >> x;
        cout << adaptive_winner_stays_tournament(p, 0);
        return 0;
    }
    if (id == "CF107B") {
        unsigned k, m, h;
        cin >> k >> m >> h;
        vector<W> g(m);
        for (auto &x : g)
            cin >> x;
        cout << reserved_team_peer_probability(g, h - 1, k).value_or(-1);
        return 0;
    }
    if (id == "CF922A") {
        U x, y;
        cin >> x >> y;
        cout << (seeded_two_kind_cloning(y, x) ? "Yes" : "No");
        return 0;
    }
    if (id == "CF879B") {
        unsigned n;
        U k;
        cin >> n >> k;
        vector<int64_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << a[incumbent_streak_champion(a, k).first];
        return 0;
    }
    if (id == "CF1433E") {
        unsigned n;
        cin >> n;
        vector<unsigned> v{n / 2, n / 2};
        cout << unlabeled_circular_group_counts(v);
        return 0;
    }
    return 2;
}

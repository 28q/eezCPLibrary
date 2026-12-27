#include "daily/algorithm/TwoRecipientMaximaGap.hpp"
#include "daily/algorithm/ProportionalCupAllocation.hpp"
#include "daily/algorithm/NeighborPrizeExpectation.hpp"
#include "daily/algorithm/SeparatedCurrencyPairPurchase.hpp"
#include "daily/algorithm/CompleteTaskBonusBudget.hpp"
#include "daily/algorithm/OptionalPairDistanceSum.hpp"
#include "daily/algorithm/TwoMinimumCapacityGroups.hpp"
#include "daily/algorithm/ToleranceBarrelStaves.hpp"
#include "daily/algorithm/ReplicableExtractionPattern.hpp"
#include "daily/algorithm/RemoveOrTrainAverage.hpp"
#include "daily/algorithm/DistinctPileDecrementGame.hpp"
#include "daily/algorithm/DailySweetPenaltyCurve.hpp"
#include <cassert>
#include <iostream>
#include <iomanip>
#include <set>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    unsigned n;
    cin >> n;
    cout << setprecision(18);
    if (id == "1802D") {
        while (n--) {
            unsigned m;
            cin >> m;
            vector<pair<int32_t, int32_t>> a(m);
            for (auto &[x, y] : a)
                cin >> x >> y;
            cout << two_recipient_maxima_gap(a)->gap << '\n';
        }
    } else if (id == "557B") {
        unsigned stock;
        cin >> stock;
        vector<uint32_t> r(2 * n, 1), c(2 * n);
        for (unsigned i = 0; i < n; ++i)
            r[i] = 2;
        for (auto &x : c)
            cin >> x;
        auto z = proportional_cup_allocation(r, c, stock);
        cout << static_cast<long double>(z.numerator) * (3 * n) / z.denominator;
    } else if (id == "621C") {
        unsigned p;
        cin >> p;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << 2000.L * neighbor_prize_expectation(a, p);
    } else if (id == "799C") {
        vector<uint32_t> b(2);
        cin >> b[0] >> b[1];
        vector<CurrencyItem> a(n);
        for (auto &x : a) {
            char ch;
            cin >> x.value >> x.price >> ch;
            x.currency = ch == 'C' ? 0 : 1;
        }
        auto z = separated_currency_pair_purchase(a, b);
        cout << (z ? z->value : 0);
    } else if (id == "846B") {
        unsigned k, m;
        cin >> k >> m;
        vector<uint32_t> t(k);
        for (auto &x : t)
            cin >> x;
        cout << complete_task_bonus_budget(n, t, m);
    } else if (id == "863B") {
        vector<int32_t> a(2 * n);
        for (auto &x : a)
            cin >> x;
        cout << *optional_pair_distance_sum(a, 2);
    } else if (id == "925B") {
        uint64_t x, y;
        cin >> x >> y;
        vector<uint32_t> a(n);
        for (auto &v : a)
            cin >> v;
        auto z = two_minimum_capacity_groups(a, x, y);
        if (z) {
            set<size_t> seen;
            for (unsigned j = 0; j < 2; ++j) {
                assert(!(*z)[j].empty());
                unsigned m = UINT32_MAX;
                for (auto i : (*z)[j]) {
                    assert(i < n && seen.insert(i).second);
                    m = min(m, a[i]);
                }
                assert(uint64_t(m) * (*z)[j].size() >= (j ? y : x));
            }
        }
        cout << (z ? "Yes" : "No");
    } else if (id == "985C") {
        unsigned k, t;
        cin >> k >> t;
        vector<uint32_t> a(n * k);
        for (auto &v : a)
            cin >> v;
        cout << tolerance_barrel_staves(a, k, t).value_or(0);
    } else if (id == "1077D") {
        unsigned k;
        cin >> k;
        vector<int32_t> a(n);
        map<int32_t, size_t> f, g;
        for (auto &x : a) {
            cin >> x;
            ++f[x];
        }
        auto z = *replicable_extraction_pattern(a, k);
        assert(z.items.size() == k);
        for (auto x : z.items)
            ++g[x];
        size_t copies = n;
        for (auto [x, t] : g)
            copies = min(copies, f[x] / t);
        assert(copies == z.copies);
        cout << copies;
    } else if (id == "1111B") {
        unsigned k, m;
        cin >> k >> m;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = remove_or_train_average(a, k, m);
        cout << static_cast<long double>(z.numerator) / z.denominator;
    } else if (id == "1191D") {
        vector<uint64_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << (distinct_pile_decrement_first_wins(a) ? "sjfnb" : "cslnb");
    } else if (id == "1253C") {
        unsigned m;
        cin >> m;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = daily_sweet_penalty_curve(a, m);
        for (size_t j = 1; j < z.size(); ++j)
            cout << z[j] << ' ';
    } else
        return 2;
}

#include "daily/algorithm/GluedBoxInsphere.hpp"
#include "daily/algorithm/QuantityDependentBasket.hpp"
#include "daily/algorithm/WholePizzaTasteAllocation.hpp"
#include "daily/algorithm/WidthTwoMeanRedistribution.hpp"
#include "daily/algorithm/TwoDayConsecutiveStudy.hpp"
#include "daily/algorithm/SharedChargerSurvival.hpp"
#include "daily/algorithm/OneStepOccupiedHouses.hpp"
#include "daily/algorithm/NestedQuotaGroups.hpp"
#include "daily/algorithm/IndependentRangeTriangles.hpp"
#include "daily/algorithm/ValueMidpointRetainedSums.hpp"
#include "daily/algorithm/RepeatedFrequencyReplacement.hpp"
#include "daily/algorithm/PivotAndOrTripleSum.hpp"
#include <iostream>
#include <cassert>
#include <set>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    if (id == "733D") {
        size_t n;
        cin >> n;
        vector<array<uint32_t, 3>> a(n);
        for (auto &x : a)
            cin >> x[0] >> x[1] >> x[2];
        auto z = *glued_box_insphere(a);
        assert(z.boxes.size() == 1 || z.boxes.size() == 2);
        auto x = a.at(z.boxes.front());
        uint64_t val = *min_element(x.begin(), x.end());
        if (z.boxes.size() == 2) {
            assert(z.boxes[0] != z.boxes[1]);
            auto y = a.at(z.boxes.back());
            val = 0;
            sort(x.begin(), x.end());
            do {
                sort(y.begin(), y.end());
                do {
                    if (x[0] == y[0] && x[1] == y[1])
                        val = max(val, min({uint64_t(x[0]), uint64_t(x[1]), uint64_t(x[2]) + y[2]}));
                } while (next_permutation(y.begin(), y.end()));
            } while (next_permutation(x.begin(), x.end()));
        }
        assert(val == z.diameter);
        cout << val;
    } else if (id == "812C") {
        unsigned n;
        uint64_t b;
        cin >> n >> b;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (unsigned i = 0; i < n; ++i) {
            cin >> a[i].first;
            a[i].second = i + 1;
        }
        auto z = quantity_dependent_basket(a, b);
        cout << z.items.size() << ' ' << z.cost;
    } else if (id == "865B") {
        unsigned n, s;
        cin >> n >> s;
        vector<PizzaTasteDemand> a(n);
        for (auto &v : a)
            cin >> v.servings >> v.first >> v.second;
        cout << whole_pizza_tastes(s, a).value;
    } else if (id == "931C") {
        unsigned n;
        cin >> n;
        vector<int32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = width_two_mean_redistribution(a);
        assert(z.values.size() == a.size());
        assert(accumulate(a.begin(), a.end(), int64_t{0}) ==
               accumulate(z.values.begin(), z.values.end(), int64_t{0}));
        multiset<int32_t> m(a.begin(), a.end());
        size_t common = 0;
        for (auto x : z.values) {
            assert(x >= *min_element(a.begin(), a.end()) && x <= *max_element(a.begin(), a.end()));
            auto it = m.find(x);
            if (it != m.end()) {
                m.erase(it);
                ++common;
            }
        }
        assert(common == z.shared);
        cout << common;
    } else if (id == "1072C") {
        unsigned a, b;
        cin >> a >> b;
        auto z = two_day_consecutive_study(a, b);
        set<unsigned> used;
        auto check = [&](const auto &v, unsigned cap) {
            uint64_t s = 0;
            for (auto x : v) {
                assert(x && used.insert(x).second);
                s += x;
            }
            assert(s <= cap);
        };
        check(z.first, a);
        check(z.second, b);
        cout << used.size();
    } else if (id == "1132D") {
        unsigned n, k;
        cin >> n >> k;
        vector<pair<uint64_t, uint32_t>> a(n);
        for (auto &v : a)
            cin >> v.first;
        for (auto &v : a)
            cin >> v.second;
        auto z = shared_charger_survival(a, k - 1);
        cout << (z ? int64_t(*z) : -1);
    } else if (id == "1283E") {
        unsigned n;
        cin >> n;
        vector<int32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto [lo, hi] = one_step_occupied_houses(a);
        cout << lo << ' ' << hi;
    } else if (id == "1342D") {
        unsigned n, k;
        cin >> n >> k;
        vector<unsigned> a(n), cap(k);
        for (auto &x : a)
            cin >> x;
        for (auto &x : cap)
            cin >> x;
        auto z = *nested_quota_groups(a, cap);
        vector<unsigned> seen(n);
        for (auto &g : z) {
            vector<unsigned> f(k);
            for (auto i : g) {
                assert(!seen.at(i)++);
                for (unsigned t = 0; t < a[i]; ++t)
                    ++f[t];
            }
            for (unsigned t = 0; t < k; ++t)
                assert(f[t] <= cap[t]);
        }
        assert(count(seen.begin(), seen.end(), 1U) == static_cast<ptrdiff_t>(n));
        cout << z.size();
    } else if (id == "1355C") {
        int a, b, c, d;
        cin >> a >> b >> c >> d;
        cout << independent_range_triangles({pair{a, b}, pair{b, c}, pair{c, d}});
    } else if (id == "1461D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, q;
            cin >> n >> q;
            vector<int32_t> a(n);
            for (auto &x : a)
                cin >> x;
            auto z = value_midpoint_retained_sums(a);
            while (q--) {
                int64_t s;
                cin >> s;
                cout << (binary_search(z.begin(), z.end(), s) ? "Yes" : "No") << '\n';
            }
        }
    } else if (id == "1602B") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, q;
            cin >> n;
            vector<int64_t> a(n);
            for (auto &x : a)
                cin >> x;
            RepeatedFrequencyReplacement z(a);
            cin >> q;
            while (q--) {
                unsigned i;
                uint64_t k;
                cin >> i >> k;
                cout << z.at(i - 1, k) << '\n';
            }
        }
    } else if (id == "1466E") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<uint64_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << pivot_and_or_triple_sum(a) << '\n';
        }
    } else
        return 2;
}

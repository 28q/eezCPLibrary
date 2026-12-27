#include "daily/algorithm/StageQuotaAdmissions.hpp"
#include "daily/algorithm/TwoColorJewelDescent.hpp"
#include "daily/algorithm/LeadTrumpTrickWinner.hpp"
#include "daily/algorithm/StrictFeatureDominance.hpp"
#include "daily/algorithm/FlexibleDayFarePasses.hpp"
#include "daily/algorithm/CappedMenuPairTotal.hpp"
#include "daily/algorithm/TwoTasteMealStopping.hpp"
#include "daily/algorithm/UniversalExpenseCeiling.hpp"
#include "daily/algorithm/BottleneckTimesSumSelection.hpp"
#include "daily/algorithm/QuadraticVendorBudget.hpp"
#include "daily/algorithm/AnchoredSubsetGcdCeilings.hpp"
#include "daily/algorithm/BestAverageCardinalityWindow.hpp"
#include "daily/algorithm/ExactTwoBundleFactory.hpp"
#include "daily/algorithm/IncrementBudgetSubsetAnd.hpp"
#include "daily/algorithm/PairAdditionDigitSumTotal.hpp"
#include <iostream>
#include <iomanip>
#include <cassert>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string s = argv[1];
    cout << setprecision(18);
    if (s == "abc260_b") {
        unsigned n, x, y, z;
        cin >> n >> x >> y >> z;
        vector<int64_t> a(n), b(n), c(n);
        for (auto &u : a)
            cin >> u;
        for (auto &u : b)
            cin >> u;
        for (unsigned i = 0; i < n; ++i)
            c[i] = a[i] + b[i];
        vector<AdmissionRound> r{{x, a}, {y, b}, {z, c}};
        auto p = stage_quota_admissions(n, r);
        for (unsigned i = 0; i < n; ++i)
            if (p.stage[i])
                cout << i + 1 << '\n';
    } else if (s == "abc260_c") {
        unsigned n, x, y;
        cin >> n >> x >> y;
        cout << two_color_jewel_descent(n, x, y).red;
    } else if (s == "abc299_b") {
        unsigned n, tr;
        cin >> n >> tr;
        vector<pair<uint32_t, int32_t>> a(n);
        for (auto &x : a)
            cin >> x.first;
        for (auto &x : a)
            cin >> x.second;
        cout << *lead_trump_trick_winner(a, tr) + 1;
    } else if (s == "abc310_b") {
        unsigned n, m;
        cin >> n >> m;
        vector<FeaturePricedProduct> a(n);
        for (auto &x : a) {
            unsigned c;
            cin >> x.price >> c;
            x.features.resize(c);
            for (auto &v : x.features)
                cin >> v;
        }
        cout << (strict_feature_dominance(a) ? "Yes" : "No");
    } else if (s == "abc318_c") {
        unsigned n, d;
        uint64_t p;
        cin >> n >> d >> p;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << flexible_day_fare_passes(a, d, p).cost;
    } else if (s == "abc321_d") {
        unsigned n, m, cap;
        cin >> n >> m >> cap;
        vector<uint32_t> a(n), b(m);
        for (auto &x : a)
            cin >> x;
        for (auto &x : b)
            cin >> x;
        cout << capped_menu_pair_total(a, b, cap);
    } else if (s == "abc364_c" || s == "abc364_e") {
        unsigned n;
        uint64_t x, y;
        cin >> n >> x >> y;
        vector<TwoTasteDish> a(n);
        if (s == "abc364_c") {
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            cout << minimum_two_taste_meals(a, x, y);
        } else {
            for (auto &[a1, b] : a)
                cin >> a1 >> b;
            cout << maximum_two_taste_meals(a, static_cast<uint32_t>(x), static_cast<uint32_t>(y));
        }
    } else if (s == "abc365_c") {
        unsigned n;
        uint64_t b;
        cin >> n >> b;
        vector<uint64_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = universal_expense_ceiling(a, b);
        if (z)
            cout << *z;
        else
            cout << "infinite";
    } else if (s == "abc376_e") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, k;
            cin >> n >> k;
            vector<pair<uint32_t, uint32_t>> a(n);
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            cout << bottleneck_times_sum_selection(a, k)->value << '\n';
        }
    } else if (s == "abc389_e") {
        unsigned n;
        uint64_t b;
        cin >> n >> b;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << quadratic_vendor_budget(a, b).units;
    } else if (s == "abc393_e") {
        unsigned n, k;
        cin >> n >> k;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        for (auto x : anchored_subset_gcd_ceilings(a, k))
            cout << x << '\n';
    } else if (s == "abc057_d_mean" || s == "abc057_d_count") {
        unsigned n, a, b;
        cin >> n >> a >> b;
        vector<int64_t> v(n);
        for (auto &x : v)
            cin >> x;
        auto z = best_average_cardinality_window(v, a, b);
        if (s == "abc057_d_mean")
            cout << static_cast<long double>(z.numerator) / z.denominator;
        else
            cout << z.ways;
    } else if (s == "arc139_b") {
        unsigned t;
        cin >> t;
        while (t--) {
            uint64_t n, a, b, x, y, z;
            cin >> n >> a >> b >> x >> y >> z;
            cout << exact_two_bundle_factory(n, x, a, y, b, z).cost << '\n';
        }
    } else if (s == "arc146_b") {
        unsigned n, m, k;
        cin >> n >> m >> k;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << increment_budget_subset_and(a, k, m).value;
    } else if (s == "arc158_c") {
        unsigned n;
        cin >> n;
        vector<uint64_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << pair_addition_digit_sum_total(a);
    } else
        return 1;
}

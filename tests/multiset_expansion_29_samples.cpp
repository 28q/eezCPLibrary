#include "daily/algorithm/RoamingOccupancyCount.hpp"
#include "daily/algorithm/DisjointChangePaymentChoices.hpp"
#include "daily/algorithm/WithoutReplacementColorProfile.hpp"
#include "daily/algorithm/DistinctColorGroupSpectrum.hpp"
#include "daily/algorithm/FiveClassBaggagePacking.hpp"
#include "daily/algorithm/RandomBoxProductGrowth.hpp"
#include "daily/algorithm/CustomerOffsetStoreRevenue.hpp"
#include "daily/algorithm/RepeatedCookieTopTotals.hpp"
#include "daily/algorithm/TeamSizeConsentSplits.hpp"
#include "daily/algorithm/LargestPileOrLayerGame.hpp"
#include "daily/algorithm/BoundedMultiplicityMeanSpectrum.hpp"
#include "daily/algorithm/DyadicUnitMultisetCount.hpp"
#include <iostream>
#include <map>
#include <string>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    unsigned n;
    cin >> n;
    if (id == "abc156_e") {
        U k;
        cin >> k;
        cout << roaming_occupancy_count(n, k);
    } else if (id == "abc182_f") {
        U v;
        cin >> v;
        vector<U> a(n);
        for (auto &x : a)
            cin >> x;
        cout << disjoint_change_payment_choices(a, v);
    } else if (id == "abc215_g") {
        map<unsigned, unsigned> f;
        for (unsigned j = 0, x; j < n; ++j) {
            cin >> x;
            ++f[x];
        }
        vector<uint32_t> counts;
        for (auto kv : f)
            counts.push_back(kv.second);
        auto a = without_replacement_color_profile(counts);
        for (unsigned i = 1; i <= n; ++i)
            cout << a[i] << '\n';
    } else if (id == "abc217_g") {
        unsigned m;
        cin >> m;
        vector<uint32_t> counts(m);
        for (unsigned i = 0; i < n; ++i)
            ++counts[i % m];
        auto z = distinct_color_group_spectrum(counts);
        for (unsigned i = 1; i <= n; ++i)
            cout << z[i] << '\n';
    } else if (id == "abc226_g") {
        while (n--) {
            array<U, 5> a, b;
            for (auto &x : a)
                cin >> x;
            for (auto &x : b)
                cin >> x;
            cout << (five_class_baggage_packing(a, b) ? "Yes" : "No") << '\n';
        }
    } else if (id == "abc231_g") {
        U k;
        cin >> k;
        vector<uint32_t> a(n), w(n, 1);
        for (auto &x : a)
            cin >> x;
        cout << random_box_product_growth(a, w, k);
    } else if (id == "abc289_g") {
        unsigned m;
        cin >> m;
        vector<uint32_t> a(n), b(m);
        for (auto &x : a)
            cin >> x;
        for (auto &x : b)
            cin >> x;
        for (auto z : customer_offset_store_revenue(a, b))
            cout << z.revenue << ' ';
    } else if (id == "abc440_e") {
        unsigned k, x;
        cin >> k >> x;
        vector<int32_t> a(n);
        for (auto &v : a)
            cin >> v;
        for (auto s : repeated_cookie_top_totals(a, k, x))
            cout << s << '\n';
    } else if (id == "abc453_e") {
        vector<pair<unsigned, unsigned>> a(n);
        for (auto &v : a)
            cin >> v.first >> v.second;
        auto z = team_size_consent_splits(a);
        U ans = 0;
        for (auto x : z)
            ans += x;
        cout << ans % 998244353;
    } else if (id == "agc002_e") {
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << (largest_pile_or_layer_game(a) ? "First" : "Second");
    } else if (id == "arc104_d") {
        unsigned k, mod;
        cin >> k >> mod;
        for (auto x : bounded_multiplicity_mean_spectrum(n, k, mod))
            cout << x << '\n';
    } else if (id == "arc107_d") {
        unsigned k;
        cin >> k;
        cout << dyadic_unit_multiset_count(n, k);
    } else
        return 1;
}

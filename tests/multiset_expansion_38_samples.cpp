#include "daily/algorithm/PricedDistinctRaises.hpp"
#include "daily/algorithm/ThreeCoinContingencyWallet.hpp"
#include "daily/algorithm/AlternatingMixClosestTemperature.hpp"
#include "daily/algorithm/TricolorProductPairPacking.hpp"
#include "daily/algorithm/SchoolTeamSizeScoreProfile.hpp"
#include "daily/algorithm/DoublingRosterTotalPlan.hpp"
#include "daily/algorithm/SelfFundedGroupPairing.hpp"
#include "daily/algorithm/PaidPrefixPermutationInventory.hpp"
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
    if (id == "CF1310A") {
        unsigned n;
        cin >> n;
        vector<pair<W, W>> a(n);
        for (auto &v : a)
            cin >> v.first;
        for (auto &v : a)
            cin >> v.second;
        cout << priced_distinct_raises(a).first;
        return 0;
    }
    if (id == "CF1620D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<W> a(n);
            for (auto &v : a)
                cin >> v;
            auto [x, y, z] = three_coin_contingency_wallet(a);
            cout << x + y + z << " ";
        }
        return 0;
    }
    if (id == "CF1359C") {
        unsigned q;
        cin >> q;
        while (q--) {
            unsigned h, c, t;
            cin >> h >> c >> t;
            cout << alternating_mix_closest_temperature(h, c, t) << " ";
        }
        return 0;
    }
    if (id == "CF1398D") {
        array<unsigned, 3> n;
        cin >> n[0] >> n[1] >> n[2];
        array<vector<W>, 3> a;
        for (unsigned i = 0; i < 3; ++i) {
            a[i].resize(n[i]);
            for (auto &v : a[i])
                cin >> v;
        }
        cout << tricolor_product_pair_packing(a);
        return 0;
    }
    if (id == "CF1519C") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<pair<int, W>> a(n);
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            for (auto x : school_team_size_score_profile(a))
                cout << x << " ";
        }
        return 0;
    }
    if (id == "CF1348D") {
        unsigned q;
        cin >> q;
        while (q--) {
            W n;
            cin >> n;
            auto v = doubling_roster_total_plan(n);
            if (v.empty() || v[0] != 1 || accumulate(v.begin(), v.end(), U(0)) != n)
                return 3;
            for (unsigned i = 1; i < v.size(); ++i)
                if (v[i] < v[i - 1] || v[i] > 2ULL * v[i - 1])
                    return 3;
            cout << v.size() - 1 << " ";
        }
        return 0;
    }
    if (id == "CF1729D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<pair<W, W>> a(n);
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            cout << self_funded_group_pairing(a).size() << " ";
        }
        return 0;
    }
    if (id == "CF1810C") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, c, d;
            cin >> n >> c >> d;
            vector<W> a(n);
            for (auto &v : a)
                cin >> v;
            cout << paid_prefix_permutation_inventory(a, c, d).first << " ";
        }
        return 0;
    }
    return 2;
}

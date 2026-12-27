#include "daily/algorithm/QuotientPairRemovalScore.hpp"
#include "daily/algorithm/NearestDivisibilityChain.hpp"
#include "daily/algorithm/EqualTableDrawSchedule.hpp"
#include "daily/algorithm/ReversibleTwoIngredientKits.hpp"
#include "daily/algorithm/PairedBundleQuotients.hpp"
#include "daily/algorithm/ParallelShelfSearch.hpp"
#include "daily/algorithm/EqualQuotientRemainderPairs.hpp"
#include "daily/algorithm/AggregateScorelineAllocation.hpp"
#include "daily/algorithm/TwoDominoLabelShelves.hpp"
#include "daily/algorithm/PrescribedMexXorBag.hpp"
#include "daily/algorithm/OneSharedGiftShop.hpp"
#include "daily/algorithm/HomogeneousUnitThresholds.hpp"
#include "daily/algorithm/FactorialInventoryPayment.hpp"
#include "daily/algorithm/OneItemPerBoxRelocation.hpp"
#include "daily/algorithm/PairSumResidueTotal.hpp"
#include <cassert>
#include <iostream>
#include <string>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    if (id == "abc353_c") {
        unsigned n;
        cin >> n;
        vector<U> a(n);
        for (auto &x : a)
            cin >> x;
        cout << pair_sum_residue_total(a, 100000000);
        return 0;
    }
    if (id == "abc360_c") {
        unsigned n;
        cin >> n;
        vector<pair<size_t, uint32_t>> a(n);
        for (auto &x : a) {
            cin >> x.first;
            --x.first;
        }
        for (auto &x : a)
            cin >> x.second;
        cout << one_item_per_box_relocation(a).cost;
        return 0;
    }
    if (id == "1773F") {
        unsigned n, a, b;
        cin >> n >> a >> b;
        auto z = aggregate_scoreline_allocation(n, a, b);
        U u = 0, v = 0, c = 0;
        for (auto [x, y] : z.matches) {
            u += x;
            v += y;
            c += x == y;
        }
        assert(u == a && v == b && c == z.draws && z.matches.size() == n);
        cout << c;
        return 0;
    }
    if (id == "1753B") {
        unsigned n, x;
        cin >> n >> x;
        vector<uint32_t> a(n);
        for (auto &v : a)
            cin >> v;
        cout << (factorial_inventory_payment(a, x) ? "Yes" : "No");
        return 0;
    }
    if (id == "1657D") {
        unsigned n, cap;
        cin >> n >> cap;
        vector<pair<unsigned, U>> a(n);
        for (auto &[c, v] : a) {
            U d, h;
            cin >> c >> d >> h;
            v = d * h;
        }
        HomogeneousUnitThresholds q(cap, a);
        unsigned m;
        cin >> m;
        while (m--) {
            U d, h;
            cin >> d >> h;
            auto z = q.above(d * h);
            cout << (z ? int(*z) : -1) << ' ';
        }
        return 0;
    }
    unsigned tc;
    cin >> tc;
    while (tc--) {
        if (id == "1618D") {
            unsigned n, k;
            cin >> n >> k;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << quotient_pair_removal_score(a, k).score;
        } else if (id == "1311D") {
            unsigned a, b, c;
            cin >> a >> b >> c;
            auto z = nearest_divisibility_chain(a, b, c);
            auto [x, y, h] = z.values;
            auto gap = [](unsigned u, unsigned v) { return max(u, v) - min(u, v); };
            assert(x && y && h && y % x == 0 && h % y == 0 && z.changes == gap(x, a) + gap(y, b) + gap(h, c));
            cout << z.changes;
        } else if (id == "1487C") {
            unsigned n;
            cin >> n;
            EqualTableDrawSchedule s(n);
            unsigned ties = 0;
            vector<unsigned> score(n);
            for (unsigned i = 0; i < n; ++i)
                for (unsigned j = i + 1; j < n; ++j) {
                    auto z = s.result(i, j);
                    assert(z >= -1 && z <= 1 && s.result(j, i) == -z);
                    score[i] += z > 0 ? 3 : z == 0;
                    score[j] += z < 0 ? 3 : z == 0;
                    ties += !z;
                }
            assert(*min_element(score.begin(), score.end()) == *max_element(score.begin(), score.end()) &&
                   ties == s.draws());
            cout << ties;
        } else if (id == "1538G") {
            U r, b;
            unsigned a, c;
            cin >> r >> b >> a >> c;
            auto z = reversible_two_ingredient_kits(r, b, a, c);
            cout << z.first + z.second;
        } else if (id == "1690E") {
            unsigned n, k;
            cin >> n >> k;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << paired_bundle_quotients(a, k).total;
        } else if (id == "1814C") {
            unsigned n, s, t;
            cin >> n >> s >> t;
            vector<uint32_t> w(n), speeds{s, t};
            for (auto &x : w)
                cin >> x;
            auto z = parallel_shelf_search(w, speeds);
            vector<bool> seen(n);
            U obj = 0;
            for (size_t j = 0; j < 2; ++j)
                for (size_t k = 0; k < z.at(j).size(); ++k) {
                    auto i = z[j][k];
                    assert(i < n && !seen[i]);
                    seen[i] = true;
                    obj += U(k + 1) * speeds[j] * w[i];
                }
            assert(count(seen.begin(), seen.end(), true) == static_cast<ptrdiff_t>(n));
            cout << obj;
        } else if (id == "1485C") {
            U x, y;
            cin >> x >> y;
            cout << equal_quotient_remainder_pairs(x, y);
        } else if (id == "1702E") {
            unsigned n;
            cin >> n;
            vector<pair<int64_t, int64_t>> d(n);
            for (auto &[x, y] : d)
                cin >> x >> y;
            cout << (two_domino_label_shelves(d) ? "YES" : "NO");
        } else if (id == "1567B") {
            unsigned a, b;
            cin >> a >> b;
            cout << prescribed_mex_xor_bag(a, b).size();
        } else if (id == "1619D") {
            unsigned m, n;
            cin >> m >> n;
            vector<vector<int32_t>> a(m, vector<int32_t>(n));
            for (auto &v : a)
                for (auto &x : v)
                    cin >> x;
            cout << one_shared_gift_shop(a).threshold;
        } else
            return 2;
        cout << '\n';
    }
}

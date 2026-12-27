#include "daily/algorithm/ThreeIngredientApproval.hpp"
#include "daily/algorithm/OpponentAdjustedSportsRatings.hpp"
#include "daily/algorithm/SurprisingJuryTotals.hpp"
#include "daily/algorithm/RenewableActivityEnergy.hpp"
#include "daily/algorithm/PeriodicStockConsumptionBounds.hpp"
#include "daily/algorithm/EvenCommitteeTie.hpp"
#include "daily/algorithm/RoundedSurveyShares.hpp"
#include "daily/algorithm/DistinctTwoResourceBundles.hpp"
#include "daily/algorithm/CommonInkQuota.hpp"
#include "daily/algorithm/MultiplicativeIndexTriples.hpp"
#include "daily/algorithm/TargetDiceGroupRerolls.hpp"
#include <iostream>
#include <iomanip>
#include <cassert>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    cout << setprecision(18);
    if (id == "rpi") {
        unsigned j, n;
        cin >> j >> n;
        vector<string> a(n);
        for (auto &x : a)
            cin >> x;
        cout << opponent_adjusted_sports_ratings(a).at(j).overall;
        return 0;
    }
    if (id == "yeetzhee") {
        unsigned n, m, k;
        cin >> n >> m >> k;
        vector<unsigned> a(k);
        for (auto &x : a)
            cin >> x;
        cout << target_dice_group_rerolls(m, a);
        return 0;
    }
    if (id == "red_tape_committee") {
        unsigned n, k;
        cin >> n >> k;
        vector<long double> a(n);
        for (auto &x : a)
            cin >> x;
        cout << even_committee_tie(a, k).probability;
        return 0;
    }
    unsigned t;
    cin >> t;
    for (unsigned h = 1; h <= t; ++h) {
        cout << "Case #" << h << ": ";
        if (id == "juice") {
            unsigned n;
            cin >> n;
            vector<array<uint32_t, 3>> a(n);
            for (auto &v : a)
                cin >> v[0] >> v[1] >> v[2];
            cout << three_ingredient_approval(10000, a).accepted;
        } else if (id == "dancing_with_the_googlers") {
            unsigned n, s, p;
            cin >> n >> s >> p;
            vector<unsigned> a(n);
            for (auto &x : a)
                cin >> x;
            cout << *surprising_jury_totals(a, s, p);
        } else if (id == "manage_your_energy") {
            unsigned e, r, n;
            cin >> e >> r >> n;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << renewable_activity_energy(e, r, a).value;
        } else if (id == "mushroom_monster") {
            unsigned n;
            cin >> n;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            auto z = periodic_stock_consumption_bounds(a);
            cout << z.free_use << ' ' << z.constant_use;
        } else if (id == "rounding_error") {
            unsigned n, l;
            cin >> n >> l;
            vector<uint32_t> a(l);
            for (auto &x : a)
                cin >> x;
            cout << rounded_survey_shares(n, a).published_sum;
        } else if (id == "graceful_chainsaw_jugglers") {
            unsigned r, b;
            cin >> r >> b;
            cout << DistinctTwoResourceBundles(r, b).max_groups(r, b);
        } else if (id == "3d_printing") {
            vector<vector<uint32_t>> a(3, vector<uint32_t>(4));
            for (auto &v : a)
                for (auto &x : v)
                    cin >> x;
            auto z = common_ink_quota(a, 1000000);
            if (z) {
                assert(z->size() == 4 && accumulate(z->begin(), z->end(), uint64_t(0)) == 1000000);
                for (auto const &v : a)
                    for (unsigned i = 0; i < 4; ++i)
                        assert((*z)[i] <= v[i]);
            }
            cout << bool(z);
        } else if (id == "product_triplets") {
            unsigned n;
            cin >> n;
            vector<uint32_t> a(n);
            for (auto &x : a)
                cin >> x;
            cout << multiplicative_index_triples(a);
        } else
            return 1;
        cout << '\n';
    }
}

#include "daily/algorithm/IncreasingTwoPileOrders.hpp"
#include "daily/algorithm/BisectedRectanglePerimeters.hpp"
#include "daily/algorithm/BulkDeadlineSeedPlanting.hpp"
#include "daily/algorithm/CyclicDialConsensus.hpp"
#include "daily/algorithm/TwoClosestRafflePicks.hpp"
#include "daily/algorithm/WarehouseStallSelection.hpp"
#include "daily/algorithm/RecurringToyPlaytime.hpp"
#include "daily/algorithm/UnderstudyRolePairing.hpp"
#include "daily/algorithm/BestEventSeasonRankings.hpp"
#include "daily/algorithm/StrictBallotLeadFraction.hpp"
#include <iostream>
#include <iomanip>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    cout << setprecision(18);
    if (id == "edgy_baking") {
        unsigned n;
        long double cap;
        cin >> n >> cap;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << *bisected_rectangle_perimeters(a, cap);
        return 0;
    }
    if (id == "understudies") {
        unsigned n;
        cin >> n;
        vector<long double> a(2 * n);
        for (auto &x : a)
            cin >> x;
        cout << understudy_role_pairing(a).probability;
        return 0;
    }
    if (id == "closest_pick") {
        unsigned n, k;
        cin >> n >> k;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << static_cast<long double>(two_closest_raffle_picks(k, a).covered) / k;
        return 0;
    }
    if (id == "vote") {
        unsigned a, b;
        cin >> a >> b;
        auto [p, q] = strict_ballot_lead_fraction(a, b);
        cout << static_cast<long double>(p) / q;
        return 0;
    }
    unsigned t;
    cin >> t;
    for (unsigned i = 1; i <= t; ++i) {
        cout << "Case #" << i << ":";
        if (id == "incremental_house_of_pancakes") {
            uint64_t l, r;
            cin >> l >> r;
            auto z = increasing_two_pile_orders(l, r);
            cout << ' ' << z.orders << ' ' << z.left << ' ' << z.right;
        } else if (id == "story_of_seasons") {
            unsigned d, n, x;
            cin >> d >> n >> x;
            vector<SeasonalSeedStock> a(n);
            for (auto &s : a)
                cin >> s.quantity >> s.growth >> s.value;
            cout << ' ' << bulk_deadline_seed_planting(d, x, a).revenue;
        } else if (id == "combination_lock") {
            unsigned n, m;
            cin >> n >> m;
            vector<uint32_t> a(n);
            for (auto &x : a) {
                cin >> x;
                --x;
            }
            cout << ' ' << cyclic_dial_consensus(m, a).steps;
        } else if (id == "food_stalls") {
            unsigned k, n;
            cin >> k >> n;
            vector<pair<int32_t, uint32_t>> s(n);
            for (auto &v : s)
                cin >> v.first;
            for (auto &v : s)
                cin >> v.second;
            cout << ' ' << warehouse_stall_selection(s, k)->total_cost;
        } else if (id == "toys") {
            unsigned n;
            cin >> n;
            vector<pair<uint32_t, uint32_t>> a(n);
            for (auto &[x, y] : a)
                cin >> x >> y;
            auto z = recurring_toy_playtime(a);
            cout << ' ' << (z.duration ? to_string(*z.duration) : "INDEFINITELY") << ' ' << z.removed;
        } else if (id == "granks") {
            unsigned p, n, m;
            cin >> p;
            vector<uint32_t> points(p);
            for (auto &x : points)
                cin >> x;
            cin >> n;
            vector<SeasonRankingEvent> ev(n);
            for (auto &e : ev) {
                cin >> e.weight;
                e.finishers.resize(p);
                for (auto &x : e.finishers)
                    cin >> x;
            }
            cin >> m;
            for (auto const &row : best_event_season_rankings(points, ev, m))
                cout << '\n' << row.rank << ": " << row.name;
        } else
            return 1;
        cout << '\n';
    }
}

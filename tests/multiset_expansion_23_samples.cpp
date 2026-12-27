#include "daily/algorithm/SingleMaltedFlavorPreferences.hpp"
#include "daily/algorithm/OrderedLotTypeMatching.hpp"
#include "daily/algorithm/SwissBracketPrizeRanks.hpp"
#include "daily/algorithm/ShynessThresholdInvitations.hpp"
#include "daily/algorithm/ParallelTargetMixture.hpp"
#include "daily/algorithm/ForbiddenDrinkPreferences.hpp"
#include "daily/algorithm/DualShiftQuorumCount.hpp"
#include "daily/algorithm/SharedXorCostBudget.hpp"
#include "daily/algorithm/HouseStoneScore.hpp"
#include <iostream>
#include <cmath>
#include <iomanip>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string name = argv[1];
    cout << setprecision(18);
    if (name.starts_with("kiddie_pool_")) {
        auto scaled = []() {
            long double x;
            cin >> x;
            return static_cast<unsigned>(llround(x * 10000));
        };
        unsigned n;
        cin >> n;
        auto vol = scaled(), target = scaled();
        vector<MixtureSource> a(n);
        for (auto &p : a) {
            p.rate = scaled();
            p.temperature = scaled();
        }
        auto z = parallel_target_mixture(a, vol, target);
        if (z)
            cout << *z;
        else
            cout << "IMPOSSIBLE";
        return 0;
    }
    unsigned tc;
    cin >> tc;
    for (unsigned c = 1; c <= tc; ++c) {
        cout << "Case #" << c << ": ";
        if (name == "milkshakes") {
            unsigned n, m;
            cin >> n >> m;
            vector<FlavorPreferences> a(m);
            for (auto &p : a) {
                unsigned t;
                cin >> t;
                while (t--) {
                    unsigned id, b;
                    cin >> id >> b;
                    if (b)
                        p.malted = id - 1;
                    else
                        p.normal.push_back(id - 1);
                }
            }
            auto z = minimum_malted_flavors(n, a);
            if (!z)
                cout << "IMPOSSIBLE";
            else
                for (auto x : *z)
                    cout << x << ' ';
        } else if (name == "box_factory") {
            unsigned n, m;
            cin >> n >> m;
            vector<TypedShipmentLot> a(n), b(m);
            for (auto &x : a)
                cin >> x.count >> x.type;
            for (auto &x : b)
                cin >> x.count >> x.type;
            cout << ordered_lot_type_matches(a, b);
        } else if (name == "many_prizes") {
            unsigned r;
            uint64_t p;
            cin >> r >> p;
            auto [a, b] = swiss_bracket_prize_ranks(r, p);
            cout << a << ' ' << b;
        } else if (name == "standing_ovation") {
            unsigned n;
            string s;
            cin >> n >> s;
            vector<uint64_t> v;
            for (auto x : s)
                v.push_back(x - '0');
            cout << shyness_threshold_invitations(v);
        } else if (name == "milk_tea") {
            unsigned n, m, p;
            cin >> n >> m >> p;
            vector<string> w(n), f(m);
            for (auto &x : w)
                cin >> x;
            for (auto &x : f)
                cin >> x;
            cout << forbidden_drink_preferences(p, w, f)->complaints;
        } else if (name == "shifts") {
            unsigned n;
            uint64_t h;
            cin >> n >> h;
            vector<pair<uint32_t, uint32_t>> a(n);
            for (auto &v : a)
                cin >> v.first;
            for (auto &v : a)
                cin >> v.second;
            cout << dual_shift_quorum_count(a, h, h);
        } else if (name == "the_equation") {
            unsigned n;
            uint64_t m;
            cin >> n >> m;
            vector<uint64_t> a(n);
            for (auto &x : a)
                cin >> x;
            auto z = shared_xor_cost_budget(a, m);
            if (z)
                cout << *z;
            else
                cout << -1;
        } else if (name == "curling") {
            unsigned s, h;
            cin >> s >> h;
            auto stones = []() {
                unsigned n;
                cin >> n;
                vector<pair<int32_t, int32_t>> p(n);
                for (auto &[x, y] : p)
                    cin >> x >> y;
                return p;
            };
            auto a = stones(), b = stones();
            auto q = house_stone_score(h, s, a, b);
            cout << q[0] << ' ' << q[1];
        } else
            return 2;
        cout << '\n';
    }
}

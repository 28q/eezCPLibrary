#include "daily/algorithm/ThreeColorPairDistance.hpp"
#include "daily/algorithm/ThirdColorBallConversions.hpp"
#include "daily/algorithm/MaximumDivisibilityAntichainMembers.hpp"
#include "daily/algorithm/ModularDraftEqualityGame.hpp"
#include "daily/algorithm/DivisibleIncrementPair.hpp"
#include "daily/algorithm/ReciprocalTripleExtrema.hpp"
#include "daily/algorithm/ThreePairProductBound.hpp"
#include "daily/algorithm/EditableEndpointQuorum.hpp"
#include "daily/algorithm/CompulsoryCardFlipDraft.hpp"
#include "daily/algorithm/MovableBallotLeadTraces.hpp"
#include "daily/algorithm/FourBalancedNamedTeams.hpp"
#include "daily/algorithm/DiminishingAttractionHarvest.hpp"
#include <iostream>
#include <iomanip>
using namespace std;
using namespace eez::daily;
int main(int argc, char **argv) {
    if (argc != 2)
        return 1;
    string id = argv[1];
    cout << setprecision(18);
    if (id == "arc121_b") {
        unsigned n;
        cin >> n;
        vector<pair<unsigned, int64_t>> p(2 * n);
        for (auto &[c, v] : p) {
            char ch;
            cin >> v >> ch;
            c = ch == 'R' ? 0 : ch == 'G' ? 1 : 2;
        }
        cout << three_color_pair_distance(p);
    } else if (id == "arc128_b") {
        unsigned n;
        cin >> n;
        while (n--) {
            array<uint32_t, 3> a;
            cin >> a[0] >> a[1] >> a[2];
            optional<uint32_t> best;
            for (auto z : third_color_ball_conversions(a))
                if (z && (!best || *z < *best))
                    best = z;
            cout << (best ? int64_t(*best) : -1) << '\n';
        }
    } else if (id == "arc141_d") {
        unsigned n, m;
        cin >> n >> m;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        for (bool x : maximum_divisibility_antichain_members(m, a))
            cout << (x ? "Yes" : "No") << '\n';
    } else if (id == "arc148_d") {
        unsigned n, m;
        cin >> n >> m;
        vector<uint32_t> a(2 * n);
        for (auto &x : a)
            cin >> x;
        cout << (modular_draft_second_equal(m, a) ? "Bob" : "Alice");
    } else if (id == "arc150_b") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned a, b;
            cin >> a >> b;
            cout << divisible_increment_pair(a, b).total << '\n';
        }
    } else if (id == "arc158_b_low" || id == "arc158_b_high") {
        unsigned n;
        cin >> n;
        vector<int32_t> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = *reciprocal_triple_extrema(a);
        auto v = id == "arc158_b_low" ? z.first : z.second;
        cout << static_cast<long double>(v.numerator) / v.denominator;
    } else if (id == "arc160_b") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            cout << three_pair_product_bound(n) << '\n';
        }
    } else if (id == "arc163_b") {
        unsigned n, m;
        int32_t l, r;
        cin >> n >> m >> l >> r;
        vector<int32_t> a(n - 2);
        for (auto &x : a)
            cin >> x;
        cout << editable_endpoint_quorum(l, r, a, m)->cost;
    } else if (id == "arc164_c") {
        unsigned n;
        cin >> n;
        vector<pair<int32_t, int32_t>> a(n);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << compulsory_card_flip_draft(a);
    } else if (id == "arc172_c") {
        unsigned n;
        string s;
        cin >> n >> s;
        cout << movable_ballot_lead_traces(string_view(s).substr(1), s[0]);
    } else if (id == "arc214_c") {
        unsigned n;
        cin >> n;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << four_balanced_named_teams(a);
    } else if (id == "abc216_e") {
        unsigned n;
        uint64_t k;
        cin >> n >> k;
        vector<uint32_t> a(n);
        for (auto &x : a)
            cin >> x;
        cout << diminishing_attraction_harvest(a, k).reward;
    } else
        return 1;
}

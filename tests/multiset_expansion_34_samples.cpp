#include "daily/algorithm/PartnerMicLineReplay.hpp"
#include "daily/algorithm/GeneratedDurationContestScore.hpp"
#include "daily/algorithm/CashLimitedWholeShareTrading.hpp"
#include "daily/algorithm/BatchedFifoStackTranscript.hpp"
#include "daily/algorithm/HomogeneousDistrictBooths.hpp"
#include "daily/algorithm/UncountedBallotMajority.hpp"
#include "daily/algorithm/DyadicSheetAssemblySeams.hpp"
#include "daily/algorithm/WeightPricedBuyerLots.hpp"
#include "daily/algorithm/PairedRackLiftingThreshold.hpp"
#include "daily/algorithm/CallerStepCircleElimination.hpp"
#include "daily/algorithm/StationCapacityReportCheck.hpp"
#include "daily/algorithm/GracePeriodMachineReuse.hpp"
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
    if (id == "ka_congaline") {
        unsigned n, m;
        cin >> n >> m;
        vector<string> names(2 * n);
        for (auto &s : names)
            cin >> s;
        string c;
        cin >> c;
        auto z = partner_mic_line_replay(n, c);
        for (auto i : z.first)
            cout << names[i] << " ";
        for (auto i : z.second)
            cout << names[i] << " ";
        return 0;
    }
    if (id == "ka_pikemaneasy") {
        U n, t;
        unsigned a, b, c, x;
        cin >> n >> t >> a >> b >> c >> x;
        auto z = generated_duration_contest_score(n, t, a, b, c, x);
        cout << z.first << " " << z.second;
        return 0;
    }
    if (id == "ka_stockbroker") {
        unsigned n;
        cin >> n;
        vector<W> a(n);
        for (auto &x : a)
            cin >> x;
        cout << cash_limited_whole_share_trading(a, 100, 100000);
        return 0;
    }
    if (id == "ka_restaurant") {
        unsigned n;
        while (cin >> n && n) {
            vector<pair<bool, U>> q;
            for (unsigned i = 0; i < n; ++i) {
                string t;
                U k;
                cin >> t >> k;
                q.emplace_back(t == "DROP", k);
            }
            auto z = batched_fifo_stack_transcript(q);
            for (auto [i, a, k] : z.value()) {
                (void)i;
                cout << (a == 0 ? "DROP 2 " : a == 1 ? "MOVE 2->1 " : "TAKE 1 ") << k << " ";
            }
        }
        return 0;
    }
    if (id == "ka_ballotboxes") {
        int n, b;
        while (cin >> n >> b && n != -1) {
            vector<W> a(n);
            for (auto &x : a)
                cin >> x;
            cout << *homogeneous_district_booths(a, b) << " ";
        }
        return 0;
    }
    if (id == "ka_election") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n, a, b, p;
            cin >> n >> a >> b >> p;
            auto z = uncounted_ballot_majority(n, a, b, p);
            cout << (z[2]    ? "GET A CRATE OF CHAMPAGNE FROM THE BASEMENT!"
                     : !z[0] ? "RECOUNT!"
                             : "PATIENCE, EVERYONE!")
                 << " ";
        }
        return 0;
    }
    if (id == "ka_a1paper") {
        unsigned n;
        cin >> n;
        vector<U> a(n - 1);
        vector<long double> s(n - 1);
        for (unsigned i = 0; i < n - 1; ++i) {
            cin >> a[i];
            s[i] = pow(2.L, -0.75L - i * 0.5L);
        }
        auto z = dyadic_sheet_assembly_seams(a, s);
        cout << (z ? z->first : -1);
        return 0;
    }
    if (id == "ka_fishmongers") {
        unsigned n, m;
        cin >> n >> m;
        vector<W> w(n);
        for (auto &x : w)
            cin >> x;
        vector<pair<W, W>> p(m);
        for (auto &[a, b] : p)
            cin >> a >> b;
        cout << weight_priced_buyer_lots(w, p).first;
        return 0;
    }
    if (id == "ka_freeweights") {
        unsigned n;
        cin >> n;
        vector<vector<W>> r(2, vector<W>(n));
        for (auto &v : r)
            for (auto &x : v)
                cin >> x;
        cout << paired_rack_lifting_threshold(r);
        return 0;
    }
    if (id == "ka_musicalchairs") {
        unsigned n;
        cin >> n;
        vector<U> a(n);
        for (auto &x : a)
            cin >> x;
        cout << 1 + caller_step_circle_elimination(a).back();
        return 0;
    }
    if (id == "ka_trainpassengers") {
        unsigned c, n;
        cin >> c >> n;
        vector<array<U, 3>> a(n);
        for (auto &v : a)
            for (auto &x : v)
                cin >> x;
        cout << (station_capacity_report_check(c, a) ? "impossible" : "possible");
        return 0;
    }
    if (id == "ka_workstations") {
        unsigned n, g;
        cin >> n >> g;
        vector<pair<W, W>> v(n);
        for (auto &[a, d] : v)
            cin >> a >> d;
        cout << grace_period_machine_reuse(v, g);
        return 0;
    }
    return 2;
}

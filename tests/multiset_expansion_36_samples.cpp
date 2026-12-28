#include "daily/algorithm/DoubleIntervalConsensusSplit.hpp"
#include "daily/algorithm/DistinctApprovalBallotEligibility.hpp"
#include "daily/algorithm/MissingMarkedUpPriceRank.hpp"
#include "daily/algorithm/LossyTwoAccountMaxFloor.hpp"
#include "daily/algorithm/MinimumColorContactRing.hpp"
#include "daily/algorithm/ExpeditedCyclicServiceQueue.hpp"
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
    if (id == "agc040_b") {
        unsigned n;
        cin >> n;
        vector<pair<int32_t, int32_t>> a(n);
        for (auto &[l, r] : a)
            cin >> l >> r;
        cout << double_interval_consensus_split(a);
        return 0;
    }
    if (id == "agc041_b") {
        unsigned n, m, v, p;
        cin >> n >> m >> v >> p;
        vector<W> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = distinct_approval_ballot_eligibility(a, m, v, p);
        cout << count(z.begin(), z.end(), true);
        return 0;
    }
    if (id == "arc118_a") {
        unsigned t;
        U k;
        cin >> t >> k;
        cout << missing_marked_up_price_rank(100, t, k);
        return 0;
    }
    if (id == "arc144_b") {
        unsigned n, a, b;
        cin >> n >> a >> b;
        vector<W> x(n);
        for (auto &v : x)
            cin >> v;
        cout << lossy_two_account_max_floor(x, a, b);
        return 0;
    }
    if (id == "agc059_b") {
        int t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<int> a(n);
            for (auto &v : a)
                cin >> v;
            auto z = minimum_color_contact_ring(a);
            set<pair<int, int>> s;
            for (unsigned i = 0; i < n; ++i) {
                auto u = z.second.at(i), v = z.second.at((i + 1) % n);
                if (u != v)
                    s.insert(minmax(u, v));
            }
            sort(a.begin(), a.end());
            sort(z.second.begin(), z.second.end());
            if (z.second != a || z.first != s.size())
                return 3;
            cout << s.size() << " ";
        }
        return 0;
    }
    if (id == "uva12207") {
        U n;
        unsigned c, i = 0;
        while (cin >> n >> c && n) {
            vector<U> q(c);
            for (auto &x : q) {
                char b;
                cin >> b;
                if (b == 'E')
                    cin >> x;
            }
            cout << "Case " << ++i << ": ";
            for (auto x : expedited_cyclic_service_queue(n, q))
                cout << x << " ";
        }
        return 0;
    }
    return 2;
}

#include "daily/algorithm/TwoThresholdColorSwapCount.hpp"
#include "daily/algorithm/ThreeQuotaRewardAssignment.hpp"
#include "daily/algorithm/ExhaustiveWishDistribution.hpp"
#include "daily/algorithm/ModularPairSumBottleneck.hpp"
#include "daily/algorithm/TricolorMinSpanAllocations.hpp"
#include "daily/algorithm/TwinDivisionAuthorKits.hpp"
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
    if (id == "agc012_d") {
        int n;
        U x, y;
        cin >> n >> x >> y;
        vector<pair<int, W>> a(n);
        for (auto &[c, w] : a)
            cin >> c >> w;
        cout << two_threshold_color_swap_count(a, x, y);
        return 0;
    }
    if (id == "agc018_c") {
        unsigned x, y, z;
        cin >> x >> y >> z;
        vector<array<int32_t, 3>> a(x + y + z);
        for (auto &r : a)
            cin >> r[0] >> r[1] >> r[2];
        cout << three_quota_reward_assignment(a, x, y);
        return 0;
    }
    if (id == "agc027_a") {
        unsigned n;
        U x;
        cin >> n >> x;
        vector<U> a(n);
        for (auto &v : a)
            cin >> v;
        cout << exhaustive_wish_distribution(a, x)->first;
        return 0;
    }
    if (id == "agc032_e") {
        unsigned n, m;
        cin >> n >> m;
        vector<W> a(2 * n);
        for (auto &v : a)
            cin >> v;
        cout << modular_pair_sum_bottleneck(a, m).first;
        return 0;
    }
    if (id == "agc037_b") {
        unsigned n;
        string s;
        cin >> n >> s;
        cout << tricolor_min_span_allocations(s).second;
        return 0;
    }
    if (id == "arc201_a") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<array<W, 3>> a(n);
            for (auto &r : a)
                cin >> r[0] >> r[1] >> r[2];
            cout << twin_division_author_kits(a) << " ";
        }
        return 0;
    }
    return 2;
}

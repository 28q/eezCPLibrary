#include "daily/algorithm/DistinctAxisItemTriples.hpp"
#include "daily/algorithm/DominatedSkillRoster.hpp"
#include "daily/algorithm/SalaryBandMedianBudget.hpp"
#include "daily/algorithm/TerrainLevelRelocationCost.hpp"
#include "daily/algorithm/NonnegativeRatingProjectSelection.hpp"
#include "daily/algorithm/LeftmostEqualMergeNormalForm.hpp"
#include "daily/algorithm/TernaryContestPairScore.hpp"
#include "daily/algorithm/ThreeLabelTimedPlaylists.hpp"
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
    if (id == "CF1598D") {
        int t;
        cin >> t;
        while (t--) {
            unsigned n;
            cin >> n;
            vector<pair<int, int>> a(n);
            for (auto &[x, y] : a)
                cin >> x >> y;
            cout << distinct_axis_item_triples(a) << " ";
        }
        return 0;
    }
    if (id == "CF1210B") {
        unsigned n;
        cin >> n;
        vector<pair<U, W>> a(n);
        for (auto &v : a)
            cin >> v.first;
        for (auto &v : a)
            cin >> v.second;
        cout << dominated_skill_roster(a).first;
        return 0;
    }
    if (id == "CF1251D") {
        unsigned t;
        cin >> t;
        while (t--) {
            unsigned n;
            U b;
            cin >> n >> b;
            vector<pair<W, W>> a(n);
            for (auto &[l, r] : a)
                cin >> l >> r;
            cout << *salary_band_median_budget(a, b) << " ";
        }
        return 0;
    }
    if (id == "CF1355E") {
        unsigned n, x, y, z;
        cin >> n >> x >> y >> z;
        vector<W> a(n);
        for (auto &v : a)
            cin >> v;
        cout << terrain_level_relocation_cost(a, x, y, z).first;
        return 0;
    }
    if (id == "CF1203F2") {
        unsigned n, b;
        cin >> n >> b;
        vector<pair<W, int32_t>> a(n);
        for (auto &[x, y] : a)
            cin >> x >> y;
        cout << nonnegative_rating_project_selection(a, b);
        return 0;
    }
    if (id == "CF962D") {
        unsigned n;
        cin >> n;
        vector<U> a(n);
        for (auto &x : a)
            cin >> x;
        auto z = leftmost_equal_merge_normal_form(a);
        cout << z.size() << " ";
        for (auto [i, x] : z) {
            (void)i;
            cout << x << " ";
        }
        return 0;
    }
    if (id == "CF1401B") {
        unsigned t;
        cin >> t;
        while (t--) {
            array<W, 3> a, b;
            for (auto &x : a)
                cin >> x;
            for (auto &x : b)
                cin >> x;
            cout << ternary_contest_pair_score(a, b) << " ";
        }
        return 0;
    }
    if (id == "CF1185G1") {
        unsigned n, t;
        cin >> n >> t;
        vector<pair<W, unsigned>> a(n);
        for (auto &[v, g] : a) {
            cin >> v >> g;
            --g;
        }
        cout << three_label_timed_playlists(a, t);
        return 0;
    }
    return 2;
}

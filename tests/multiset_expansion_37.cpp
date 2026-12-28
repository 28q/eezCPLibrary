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
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(412390);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int it = 0; it < 550; ++it) {
            vector<pair<int, int>> a;
            for (int i = 0; i < 5; ++i)
                for (int j = 0; j < 4; ++j)
                    if (R(3) == 0)
                        a.emplace_back(i, j);
            unsigned k = 0;
            for (unsigned i = 0; i < a.size(); ++i)
                for (unsigned j = 0; j < i; ++j)
                    for (unsigned l = 0; l < j; ++l) {
                        set<int> x{a[i].first, a[j].first, a[l].first},
                            y{a[i].second, a[j].second, a[l].second};
                        k += x.size() == 3 || y.size() == 3;
                    }
            ck(distinct_axis_item_triples(a) == k);
        }
    }
    {

        for (int it = 0; it < 600; ++it) {
            unsigned n = R(10), unionmask = 0;
            vector<pair<U, W>> a(n);
            for (auto &[x, w] : a)
                x = R(16), w = R(5);
            U best = 0;
            for (unsigned s = 0; s < (1u << n); ++s) {
                bool ok = true;
                U sum = 0;
                for (unsigned i = 0; i < n; ++i)
                    if (s >> i & 1) {
                        sum += a[i].second;
                        bool h = false;
                        for (unsigned j = 0; j < n; ++j)
                            if (i != j && (s >> j & 1) && !(a[i].first & ~a[j].first))
                                h = true;
                        ok &= h;
                    }
                if (ok) {
                    best = max(best, sum);
                    unionmask |= s;
                }
            }
            auto z = dominated_skill_roster(a);
            unsigned mask = 0;
            for (auto i : z.second)
                mask |= 1u << i;
            ck(mask == unionmask && z.first == best);
        }
    }
    {

        for (int it = 0; it < 550; ++it) {
            unsigned n = 1 + 2 * R(4), b = R(30);
            vector<pair<W, W>> a(n);
            for (auto &[l, r] : a)
                l = R(6), r = l + R(3);
            vector<W> v(n);
            int best = -1;
            auto go = [&](auto &&self, unsigned i, unsigned s) -> void {
                if (s > b)
                    return;
                if (i == n) {
                    auto w = v;
                    sort(w.begin(), w.end());
                    best = max(best, int(w[n / 2]));
                    return;
                }
                for (v[i] = a[i].first; v[i] <= a[i].second; ++v[i])
                    self(self, i + 1, s + v[i]);
            };
            go(go, 0, 0);
            auto z = salary_band_median_budget(a, b);
            ck(bool(z) == (best >= 0) && (!z || int(*z) == best));
        }
    }
    {

        for (int it = 0; it < 600; ++it) {
            vector<W> a(1 + R(7));
            for (auto &v : a)
                v = R(11);
            unsigned x = R(8), y = R(8), z = R(8);
            pair<U, W> ans{UINT64_MAX, 0};
            for (W h = *min_element(a.begin(), a.end()); h <= *max_element(a.begin(), a.end()); ++h) {
                unsigned u = 0, v = 0;
                for (auto w : a) {
                    if (w > h)
                        u += w - h;
                    else
                        v += h - w;
                }
                for (unsigned g = 0; g <= min(u, v); ++g)
                    ans = min(ans, pair<U, W>{(u - g) * y + (v - g) * x + g * z, h});
            }
            ck(terrain_level_relocation_cost(a, x, y, z) == ans);
        }
    }
    {

        for (int it = 0; it < 430; ++it) {
            unsigned n = R(9), b = R(9), best = 0;
            vector<pair<W, int32_t>> a(n);
            for (auto &[x, y] : a)
                x = R(10), y = int(R(10)) - 6;
            vector<int> d(1u << n, -1);
            d[0] = b;
            for (unsigned s = 0; s < d.size(); ++s)
                if (d[s] >= 0) {
                    best = max(best, unsigned(popcount(s)));
                    for (unsigned i = 0; i < n; ++i)
                        if (!(s >> i & 1) && int(a[i].first) <= d[s] && d[s] + a[i].second >= 0)
                            d[s | 1u << i] = d[s] + a[i].second;
                }
            ck(nonnegative_rating_project_selection(a, b) == best);
        }
    }
    {

        for (int it = 0; it < 650; ++it) {
            vector<U> a(R(16));
            vector<pair<size_t, U>> z;
            for (auto &v : a) {
                v = 1 + R(6);
                z.emplace_back(z.size(), v);
            }
            while (true) {
                U best = UINT64_MAX;
                size_t l = 0, r = 0;
                for (size_t i = 0; i < z.size(); ++i)
                    for (size_t j = i + 1; j < z.size(); ++j)
                        if (z[i].second == z[j].second && z[i].second < best) {
                            best = z[i].second;
                            l = i;
                            r = j;
                        }
                if (best == UINT64_MAX)
                    break;
                z[r].second *= 2;
                z.erase(z.begin() + l);
            }
            ck(leftmost_equal_merge_normal_form(a) == z);
        }
    }
    {

        for (int it = 0; it < 550; ++it) {
            unsigned n = R(9);
            array<W, 3> a{}, b{};
            vector<int> x(n), y(n);
            for (unsigned i = 0; i < n; ++i) {
                ++a[x[i] = R(3)];
                ++b[y[i] = R(3)];
            }
            sort(y.begin(), y.end());
            int best = -999;
            do {
                int s = 0;
                for (unsigned i = 0; i < n; ++i)
                    s += (x[i] > y[i] ? 1 : x[i] < y[i] ? -1 : 0) * x[i] * y[i];
                best = max(best, s);
            } while (next_permutation(y.begin(), y.end()));
            ck(ternary_contest_pair_score(a, b) == best);
        }
    }
    {

        for (int it = 0; it < 350; ++it) {
            unsigned n = R(9), t = R(17), m = 1 + R(89);
            vector<pair<W, unsigned>> a(n);
            for (auto &[v, g] : a)
                v = 1 + R(6), g = R(3);
            unsigned k = 0;
            auto go = [&](auto &&self, unsigned used, unsigned time, unsigned last) -> void {
                if (time == t) {
                    ++k;
                    return;
                }
                for (unsigned i = 0; i < n; ++i)
                    if (!(used >> i & 1) && last != a[i].second && time + a[i].first <= t)
                        self(self, used | 1u << i, time + a[i].first, a[i].second);
            };
            go(go, 0, 0, 3);
            ck(three_label_timed_playlists(a, t, m) == k % m);
        }
    }
    cout << checks << " independent checks passed\n";
}

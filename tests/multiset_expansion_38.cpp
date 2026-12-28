#include "daily/algorithm/PricedDistinctRaises.hpp"
#include "daily/algorithm/ThreeCoinContingencyWallet.hpp"
#include "daily/algorithm/AlternatingMixClosestTemperature.hpp"
#include "daily/algorithm/TricolorProductPairPacking.hpp"
#include "daily/algorithm/SchoolTeamSizeScoreProfile.hpp"
#include "daily/algorithm/DoublingRosterTotalPlan.hpp"
#include "daily/algorithm/SelfFundedGroupPairing.hpp"
#include "daily/algorithm/PaidPrefixPermutationInventory.hpp"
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
static mt19937 gen(412391);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int it = 0; it < 380; ++it) {
            unsigned n = R(8);
            vector<pair<W, W>> a(n);
            for (auto &[v, c] : a)
                v = R(6), c = R(9);
            vector<unsigned> o(n);
            iota(o.begin(), o.end(), 0);
            U best = UINT64_MAX;
            do {
                U t = 0, c = 0;
                for (auto i : o) {
                    t = max<U>(t, a[i].first);
                    c += a[i].second * (t - a[i].first);
                    ++t;
                }
                best = min(best, c);
            } while (next_permutation(o.begin(), o.end()));
            auto z = priced_distinct_raises(a);
            set<U> s(z.second.begin(), z.second.end());
            U c = 0;
            for (unsigned i = 0; i < n; ++i) {
                ck(z.second[i] >= a[i].first);
                c += (z.second[i] - a[i].first) * a[i].second;
            }
            ck(z.first == best && s.size() == n && c == best);
        }
    }
    {

        for (int it = 0; it < 380; ++it) {
            vector<W> a(R(8));
            for (auto &x : a)
                x = R(15);
            unsigned best = 99;
            auto good = [&](unsigned x, unsigned y, unsigned z) {
                unsigned m = 1;
                for (unsigned i = 0; i < x; ++i)
                    m |= m << 1;
                for (unsigned i = 0; i < y; ++i)
                    m |= m << 2;
                for (unsigned i = 0; i < z; ++i)
                    m |= m << 3;
                return all_of(a.begin(), a.end(), [&](auto v) { return m >> v & 1; });
            };
            for (unsigned n = 0; n < 18 && best == 99; ++n)
                for (unsigned x = 0; x <= n; ++x)
                    for (unsigned y = 0; y <= n - x; ++y)
                        if (good(x, y, n - x - y))
                            best = n;
            auto [x, y, z] = three_coin_contingency_wallet(a);
            ck(x + y + z == best && good(x, y, z));
        }
    }
    {

        for (unsigned c = 0; c < 15; ++c)
            for (unsigned h = c + 1; h < 30; ++h)
                for (unsigned t = c; t <= h; ++t) {
                    U nbest = 1, ebest = h - t;
                    for (unsigned n = 2; n <= 150; ++n) {
                        U total = (n + 1) / 2 * h + n / 2 * c;
                        U e = total > n * t ? total - n * t : n * t - total;
                        if (e * nbest < ebest * n) {
                            ebest = e;
                            nbest = n;
                        }
                    }
                    ck(alternating_mix_closest_temperature(h, c, t) == nbest);
                }
    }
    {

        for (int t = 0; t < 400; ++t) {
            array<vector<W>, 3> a;
            unsigned n = R(11);
            vector<pair<unsigned, unsigned>> p;
            for (unsigned i = 0; i < n; ++i) {
                unsigned c = R(3), v = R(12);
                a[c].push_back(v);
                p.emplace_back(c, v);
            }
            vector<int> d(1u << n);
            for (unsigned s = 1; s < d.size(); ++s) {
                unsigned i = countr_zero(s), rem = s ^ (1u << i);
                d[s] = d[rem];
                for (unsigned j = i + 1; j < n; ++j)
                    if ((rem >> j & 1) && p[i].first != p[j].first)
                        d[s] = max(d[s], int(p[i].second * p[j].second) + d[rem ^ (1u << j)]);
            }
            ck(tricolor_product_pair_packing(a) == U(d.back()));
        }
    }
    {

        for (int it = 0; it < 300; ++it) {
            unsigned n = R(11);
            vector<pair<int, W>> a(n);
            for (auto &[s, v] : a)
                s = R(4), v = R(10);
            auto z = school_team_size_score_profile(a);
            for (unsigned k = 1; k <= n; ++k) {
                U best = 0;
                for (unsigned mask = 0; mask < (1u << n); ++mask) {
                    array<unsigned, 4> cnt{};
                    U s = 0;
                    for (unsigned i = 0; i < n; ++i)
                        if (mask >> i & 1)
                            ++cnt[a[i].first], s += a[i].second;
                    if (all_of(cnt.begin(), cnt.end(), [&](auto v) { return v % k == 0; }))
                        best = max(best, s);
                }
                ck(z[k - 1] == best);
            }
        }
    }
    {

        vector<int> d(181, 999);
        set<pair<unsigned, unsigned>> q{{1, 1}};
        for (int step = 0; step <= 9; ++step) {
            set<pair<unsigned, unsigned>> nexts;
            for (auto [v, s] : q) {
                d[s] = min(d[s], step);
                for (unsigned x = v; x <= 2 * v && s + x <= 180; ++x)
                    nexts.emplace(x, s + x);
            }
            q.swap(nexts);
        }
        for (unsigned n = 1; n <= 180; ++n) {
            auto v = doubling_roster_total_plan(n);
            ck(v.front() == 1 && accumulate(v.begin(), v.end(), 0u) == n && int(v.size()) == d[n] + 1);
            for (size_t i = 1; i < v.size(); ++i)
                ck(v[i - 1] <= v[i] && v[i] <= 2 * v[i - 1]);
        }
    }
    {

        for (int it = 0; it < 350; ++it) {
            unsigned n = R(9);
            vector<pair<W, W>> a(n);
            for (auto &[x, y] : a)
                x = R(10), y = R(10);
            vector<int> d(1u << n);
            for (unsigned s = 1; s < d.size(); ++s) {
                for (unsigned sub = s; sub; sub = (sub - 1) & s) {
                    int bal = 0;
                    for (unsigned i = 0; i < n; ++i)
                        if (sub >> i & 1)
                            bal += int(a[i].second) - a[i].first;
                    d[s] = max(d[s], d[s ^ sub] + int(popcount(sub) >= 2 && bal >= 0));
                }
            }
            auto z = self_funded_group_pairing(a);
            ck(z.size() == unsigned(d.back()));
            set<size_t> ids;
            for (auto [i, j] : z)
                ck(ids.insert(i).second && ids.insert(j).second &&
                   a[i].second + a[j].second >= a[i].first + a[j].first);
        }
    }
    {

        for (int it = 0; it < 500; ++it) {
            vector<W> a(R(11));
            for (auto &v : a)
                v = 1 + R(13);
            unsigned x = R(6), y = R(6);
            pair<U, W> best{UINT64_MAX, 0};
            for (unsigned m = 1; m <= 15; ++m) {
                multiset<W> s(a.begin(), a.end());
                U c = 0;
                for (unsigned v = 1; v <= m; ++v) {
                    auto i = s.find(v);
                    if (i == s.end())
                        c += y;
                    else
                        s.erase(i);
                }
                best = min(best, pair<U, W>{c + s.size() * x, m});
            }
            ck(paid_prefix_permutation_inventory(a, x, y) == best);
        }
    }
    cout << checks << " independent checks passed\n";
}

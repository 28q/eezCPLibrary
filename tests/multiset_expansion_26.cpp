#include "daily/algorithm/LongestLegMajorityRemoval.hpp"
#include "daily/algorithm/FancyDenominationPayment.hpp"
#include "daily/algorithm/MexRemovalCostPath.hpp"
#include "daily/algorithm/SynchronizedHalfPeriod.hpp"
#include "daily/algorithm/PrebidAlternatingDraft.hpp"
#include "daily/algorithm/UniversalTriangleCopies.hpp"
#include "daily/algorithm/BagSeparationThreshold.hpp"
#include "daily/algorithm/MaximumLargerNumeratorRemainder.hpp"
#include "daily/algorithm/TwoAndThreePointLine.hpp"
#include "daily/algorithm/BugBudgetLineAllocation.hpp"
#include "daily/algorithm/BalancedPlaylistQuota.hpp"
#include "daily/algorithm/CompatiblePortPurchases.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <bit>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    mt19937 g(667731);
    size_t tests = 0;
    auto ck = [&](bool ok) {
        assert(ok);
        ++tests;
    };
    for (unsigned it = 0; it < 900; ++it) {
        unsigned n = g() % 11;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[l, c] : a) {
            l = g() % 8;
            c = g() % 11;
        }
        optional<pair<U, unsigned>> opt;
        for (unsigned m = 1; m < (1U << n); ++m) {
            unsigned l = 0, num = 0;
            U cost = 0;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    l = max(l, a[i].first);
                else
                    cost += a[i].second;
            for (unsigned i = 0; i < n; ++i)
                num += (m >> i & 1) && a[i].first == l;
            if (2 * num > unsigned(popcount(m))) {
                auto z = pair{cost, l};
                if (!opt || z < *opt)
                    opt = z;
            }
        }
        ck(longest_leg_majority_removal(a) == opt);
    }
    for (unsigned m = 0; m <= 30; ++m)
        for (unsigned k = 1; k <= 11; ++k)
            for (unsigned a = 0; a <= 12; ++a)
                for (unsigned b = 0; b <= 6; ++b) {
                    unsigned best = m;
                    for (unsigned x = 0; x <= m; ++x)
                        for (unsigned y = 0; y * k <= m - x; ++y)
                            if (x + y * k == m)
                                best = min(best, (x > a ? x - a : 0) + (y > b ? y - b : 0));
                    auto z = fancy_denomination_payment(m, k, a, b);
                    ck(z.extra == best && z.ones + k * z.large == m &&
                       (z.ones > a ? z.ones - a : 0) + (z.large > b ? z.large - b : 0) == best);
                }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = g() % 11;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = g() % 8;
        auto mex = [&](unsigned m) {
            unsigned s = 0;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    s |= 1U << a[i];
            return static_cast<unsigned>(countr_one(s));
        };
        vector<U> d(1U << n);
        for (unsigned m = 1; m < d.size(); ++m) {
            d[m] = UINT64_MAX;
            for (unsigned j = 0; j < n; ++j)
                if (m >> j & 1) {
                    auto rest = m ^ (1U << j);
                    d[m] = min(d[m], d[rest] + mex(rest));
                }
        }
        auto z = mex_removal_cost_path(a);
        ck(z.cost == d.back());
        unsigned mask = (1U << n) - 1;
        U cost = 0;
        for (auto x : z.exhausted)
            for (unsigned i = 0; i < n; ++i)
                if ((mask >> i & 1) && a[i] == x) {
                    mask ^= 1U << i;
                    cost += mex(mask);
                }
        ck(mex(mask) == 0 && cost == z.cost);
    }
    for (unsigned it = 0; it < 1500; ++it) {
        unsigned n = 1 + g() % 10, k = 1 + g() % 10;
        vector<U> a(n);
        for (auto &x : a)
            x = g() % 40;
        U t = *max_element(a.begin(), a.end());
        optional<pair<U, U>> w;
        for (U v = t; v < t + 2 * k; ++v) {
            bool ok = all_of(a.begin(), a.end(), [&](auto x) { return ((v - x) / k) % 2 == 0; });
            if (ok) {
                if (!w)
                    w = pair{v, v};
                else
                    w->second = v;
            } else if (w)
                break;
        }
        ck(synchronized_half_period(a, k) == w);
    }
    for (unsigned it = 0; it < 330; ++it) {
        unsigned n = g() % 7, b = g() % 5;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = g() % 8;
        auto solve = [&](const auto &v) {
            vector<int> d(1U << n);
            for (unsigned m = 1; m < d.size(); ++m) {
                d[m] = INT32_MIN;
                for (unsigned i = 0; i < n; ++i)
                    if (m >> i & 1)
                        d[m] = max(d[m], int(v[i]) - d[m ^ (1U << i)]);
            }
            return d.back();
        };
        int best = 100;
        auto v = a;
        auto rec = [&](auto &&f, unsigned i, unsigned rem) -> void {
            if (i == n) {
                best = min(best, solve(v));
                return;
            }
            for (unsigned use = 0; use <= rem; ++use) {
                v[i] = a[i] + use;
                f(f, i + 1, rem - use);
            }
            v[i] = a[i];
        };
        rec(rec, 0, b);
        auto z = prebid_alternating_draft(a, b);
        ck(z.gap == unsigned(best) && accumulate(z.added.begin(), z.added.end(), 0U) <= b);
        for (unsigned i = 0; i < n; ++i)
            a[i] += z.added[i];
        ck(solve(a) == best);
    }
    for (unsigned it = 0; it < 750; ++it) {
        unsigned n = g() % 9;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = 1 + g() % 16;
        auto ok = [&](unsigned m, const auto &v) {
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    for (unsigned j = 0; j < i; ++j)
                        if (m >> j & 1)
                            for (unsigned k = 0; k < j; ++k)
                                if (m >> k & 1)
                                    if (v[i] >= v[j] + v[k] || v[j] >= v[i] + v[k] || v[k] >= v[i] + v[j])
                                        return false;
            return true;
        };
        unsigned best = n;
        for (unsigned m = 0; m < (1U << n); ++m)
            if (ok(m, a))
                best = min(best, n - unsigned(popcount(m)));
        auto z = universal_triangle_copies(a);
        ck(best == z.size());
        for (auto [d, s] : z) {
            ck(d != s && d < n && s < n);
            a[d] = a[s];
        }
        ck(ok((1U << n) - 1, a));
    }
    for (unsigned it = 0; it < 780; ++it) {
        vector<int32_t> a(g() % 12), b(g() % 12);
        for (auto &x : a)
            x = int(g() % 30) - 15;
        for (auto &x : b)
            x = int(g() % 30) - 15;
        auto calc = [&](int t) {
            U c = 0;
            for (auto x : a)
                if (x < t)
                    c += t - x;
            for (auto x : b)
                if (x > t)
                    c += x - t;
            return c;
        };
        U best = UINT64_MAX;
        for (int t = -20; t <= 20; ++t)
            best = min(best, calc(t));
        auto z = bag_separation_threshold(a, b);
        ck(z.first == best && calc(z.second) == best);
    }
    for (unsigned it = 0; it < 1000; ++it) {
        vector<unsigned> a(g() % 18);
        for (auto &x : a)
            x = 1 + g() % 80;
        unsigned best = 0;
        for (auto x : a)
            for (auto y : a)
                if (x >= y)
                    best = max(best, x % y);
        auto z = maximum_larger_numerator_remainder(a);
        ck(z ? z->remainder == best && z->numerator >= z->denominator &&
                   z->numerator % z->denominator == best &&
                   find(a.begin(), a.end(), z->numerator) != a.end() &&
                   find(a.begin(), a.end(), z->denominator) != a.end()
             : a.empty());
    }
    for (unsigned it = 0; it < 950; ++it) {
        vector<unsigned> a(g() % 13), b(g() % 13);
        for (auto &x : a)
            x = g() % 15;
        for (auto &x : b)
            x = g() % 15;
        auto score = [&](auto &v, unsigned d) {
            int s = 0;
            for (auto x : v)
                s += 2 + (x > d);
            return s;
        };
        pair<int, int> best{-999, -999};
        for (unsigned t = 0; t <= 15; ++t)
            best = max(best, pair{score(a, t) - score(b, t), score(a, t)});
        auto z = two_and_three_point_line(a, b);
        ck(z.first == score(a, z.threshold) && z.second == score(b, z.threshold) &&
           int(z.first - z.second) == best.first && int(z.first) == best.second);
    }
    for (unsigned it = 0; it < 780; ++it) {
        unsigned n = g() % 7, l = g() % 8, b = g() % 14, m = 1 + g() % 40;
        vector<unsigned> cost(n);
        for (auto &c : cost)
            c = g() % 6;
        U cnt = 0;
        auto f = [&](auto &&rec, unsigned i, unsigned left, unsigned used) -> void {
            if (i == n) {
                cnt += left == 0 && used <= b;
                return;
            }
            for (unsigned j = 0; j <= left; ++j)
                rec(rec, i + 1, left - j, used + j * cost[i]);
        };
        f(f, 0, l, 0);
        ck(bug_budget_line_allocation(cost, l, b, m) == cnt % m);
    }
    for (unsigned it = 0; it < 450; ++it) {
        unsigned n = g() % 7, m = 1 + g() % 4;
        vector<int32_t> a(n);
        for (auto &v : a)
            v = int(g() % (m + 2));
        vector<unsigned> cnt(m + 1);
        pair<int, int> best{-1, -99};
        auto f = [&](auto &&rec, unsigned i, int edits) -> void {
            if (i == n) {
                unsigned q = *min_element(cnt.begin() + 1, cnt.end());
                best = max(best, pair{int(q), -edits});
                return;
            }
            for (auto v : {a[i]}) {
                bool active = v > 0 && static_cast<unsigned>(v) <= m;
                if (active)
                    ++cnt[v];
                rec(rec, i + 1, edits);
                if (active)
                    --cnt[v];
            }
            for (unsigned j = 1; j <= m; ++j)
                if (int(j) != a[i]) {
                    ++cnt[j];
                    rec(rec, i + 1, edits + 1);
                    --cnt[j];
                }
        };
        f(f, 0, 0);
        auto z = balanced_playlist_quota(a, m);
        ck(z.minimum == unsigned(best.first) && int(z.edits.size()) == -best.second);
        for (auto [i, v] : z.edits)
            a.at(i) = v;
        for (auto x : a)
            if (x > 0 && static_cast<unsigned>(x) <= m)
                ++cnt[x];
        ck(*min_element(cnt.begin() + 1, cnt.end()) == z.minimum);
    }
    for (unsigned it = 0; it < 850; ++it) {
        unsigned m = 1 + g() % 4, n = g() % 10, u = g() % 4;
        vector<size_t> d(m);
        for (auto &x : d)
            x = g() % 4;
        vector<pair<unsigned, uint32_t>> a(n);
        for (auto &[t, c] : a) {
            t = g() % m;
            c = g() % 20;
        }
        pair<int, int> best{-1, -999};
        for (unsigned mask = 0; mask < (1U << n); ++mask) {
            vector<unsigned> s(m);
            unsigned cost = 0;
            for (unsigned j = 0; j < n; ++j)
                if (mask >> j & 1) {
                    ++s[a[j].first];
                    cost += a[j].second;
                }
            size_t extra = 0;
            for (unsigned j = 0; j < m; ++j)
                if (s[j] > d[j])
                    extra += s[j] - d[j];
            if (extra <= u)
                best = max(best, pair{popcount(mask), -int(cost)});
        }
        auto z = compatible_port_purchases(a, d, u);
        ck(z.devices.size() == unsigned(best.first) && int(z.cost) == -best.second);
        set<size_t> used;
        U actual = 0;
        for (auto [i, shared] : z.devices) {
            ck(used.insert(i).second && i < n);
            if (shared) {
                ck(u > 0);
                --u;
            } else {
                ck(d[a[i].first] > 0);
                --d[a[i].first];
            }
            actual += a[i].second;
        }
        ck(actual == z.cost);
    }
    cout << tests << " independent checks passed\n";
}

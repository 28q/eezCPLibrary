#include "daily/algorithm/TwoRecipientMaximaGap.hpp"
#include "daily/algorithm/ProportionalCupAllocation.hpp"
#include "daily/algorithm/NeighborPrizeExpectation.hpp"
#include "daily/algorithm/SeparatedCurrencyPairPurchase.hpp"
#include "daily/algorithm/CompleteTaskBonusBudget.hpp"
#include "daily/algorithm/OptionalPairDistanceSum.hpp"
#include "daily/algorithm/TwoMinimumCapacityGroups.hpp"
#include "daily/algorithm/ToleranceBarrelStaves.hpp"
#include "daily/algorithm/ReplicableExtractionPattern.hpp"
#include "daily/algorithm/RemoveOrTrainAverage.hpp"
#include "daily/algorithm/DistinctPileDecrementGame.hpp"
#include "daily/algorithm/DailySweetPenaltyCurve.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <bit>
#include <cmath>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t tests = 0;
    auto ck = [&](bool x) {
        assert(x);
        ++tests;
    };
    mt19937 rng(25984);
    for (unsigned it = 0; it < 980; ++it) {
        unsigned n = rng() % 10;
        vector<pair<int32_t, int32_t>> a(n);
        for (auto &[x, y] : a) {
            x = int(rng() % 31) - 15;
            y = int(rng() % 31) - 15;
        }
        auto cost = [&](auto f) {
            int x = -101, y = -101;
            for (unsigned i = 0; i < n; ++i)
                if (f(i))
                    y = max(y, a[i].second);
                else
                    x = max(x, a[i].first);
            return x == -101 || y == -101 ? 101U : unsigned(abs(x - y));
        };
        unsigned best = 101;
        for (unsigned m = 0; m < (1U << n); ++m)
            best = min(best, cost([&](auto i) { return m >> i & 1U; }));
        auto z = two_recipient_maxima_gap(a);
        if (z) {
            ck(z->gap == best && z->second.size() == n);
            ck(cost([&](auto i) { return z->second[i]; }) == best);
        } else
            ck(n < 2);
    }
    for (unsigned it = 0; it < 260; ++it) {
        unsigned n = 1 + rng() % 7, stock = rng() % 90;
        vector<uint32_t> r(n), c(n);
        for (auto &x : r)
            x = 1 + rng() % 10;
        for (auto &x : c)
            x = rng() % 19;
        vector<size_t> p(n);
        iota(p.begin(), p.end(), 0UL);
        auto s = accumulate(r.begin(), r.end(), U{});
        auto val = [&](auto const &ids) {
            long double m = static_cast<long double>(stock) / s;
            for (unsigned j = 0; j < n; ++j)
                m = min(m, static_cast<long double>(c[ids[j]]) / r[j]);
            return m;
        };
        long double best = -1;
        do {
            best = max(best, val(p));
        } while (next_permutation(p.begin(), p.end()));
        auto z = proportional_cup_allocation(r, c, stock);
        ck(set<size_t>(z.cup.begin(), z.cup.end()).size() == n && val(z.cup) == best);
        ck(abs(static_cast<long double>(z.numerator) / z.denominator - best) < 1e-13L);
    }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = rng() % 7, k = 1 + rng() % 7;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[l, h] : a) {
            l = 1 + rng() % 9;
            h = l + rng() % 4;
        }
        vector<unsigned> v(n);
        U count = 0, all = 0;
        auto f = [&](auto &&rec, unsigned i) -> void {
            if (i == n) {
                ++all;
                for (unsigned j = 0; j < n; ++j)
                    count += v[j] % k == 0 || v[(j + 1) % n] % k == 0;
                return;
            }
            for (v[i] = a[i].first; v[i] <= a[i].second; ++v[i])
                rec(rec, i + 1);
        };
        f(f, 0);
        ck(abs(neighbor_prize_expectation(a, k) - static_cast<long double>(count) / all) < 1e-12L);
    }
    for (unsigned it = 0; it < 1250; ++it) {
        unsigned c = 1 + rng() % 5, n = rng() % 16;
        vector<uint32_t> b(c);
        for (auto &v : b)
            v = rng() % 21;
        vector<CurrencyItem> a(n);
        for (auto &p : a) {
            p.currency = rng() % c;
            p.price = rng() % 22;
            p.value = rng() % 40;
        }
        auto fits = [&](unsigned i, unsigned j) {
            vector<unsigned> spent(c);
            spent[a[i].currency] += a[i].price;
            spent[a[j].currency] += a[j].price;
            for (unsigned k = 0; k < c; ++k)
                if (spent[k] > b[k])
                    return false;
            return i != j;
        };
        optional<U> opt;
        for (unsigned i = 0; i < n; ++i)
            for (unsigned j = 0; j < i; ++j)
                if (fits(i, j)) {
                    auto v = U(a[i].value) + a[j].value;
                    if (!opt || *opt < v)
                        opt = v;
                }
        auto z = separated_currency_pair_purchase(a, b);
        ck(z ? opt && z->value == opt && fits(z->first, z->second) &&
                   z->value == U(a[z->first].value) + a[z->second].value
             : !opt);
    }
    for (unsigned it = 0; it < 460; ++it) {
        unsigned n = rng() % 4, k = 1 + rng() % 4, b = rng() % 37, bonus = rng() % 5;
        vector<uint32_t> t(k);
        for (auto &x : t)
            x = 1 + rng() % 8;
        unsigned best = 0;
        for (unsigned m = 0; m < (1U << (n * k)); ++m) {
            unsigned time = 0, pts = 0;
            for (unsigned i = 0; i < n; ++i) {
                unsigned s = 0;
                for (unsigned j = 0; j < k; ++j)
                    if (m >> (i * k + j) & 1U) {
                        time += t[j];
                        ++s;
                    }
                pts += s + (s == k ? bonus : 0);
            }
            if (time <= b)
                best = max(best, pts);
        }
        ck(complete_task_bonus_budget(n, t, b, bonus) == best);
    }
    for (unsigned it = 0; it < 440; ++it) {
        unsigned n = rng() % 10, k = rng() % (n + 2);
        vector<int32_t> a(n);
        for (auto &x : a)
            x = int(rng() % 31) - 15;
        auto f = [&](auto &&rec, unsigned m) -> unsigned {
            if (!m)
                return 0;
            unsigned j = countr_zero(m);
            m ^= 1U << j;
            unsigned opt = 999;
            for (unsigned i = j + 1; i < n; ++i)
                if (m >> i & 1)
                    opt = min(opt, unsigned(abs(a[i] - a[j])) + rec(rec, m ^ (1U << i)));
            return opt;
        };
        optional<U> best;
        if (k <= n && (n - k) % 2 == 0)
            for (unsigned m = 0; m < (1U << n); ++m)
                if (unsigned(popcount(m)) == n - k) {
                    auto s = f(f, m);
                    if (!best || *best > s)
                        best = s;
                }
        ck(optional_pair_distance_sum(a, k) == best);
    }
    for (unsigned it = 0; it < 620; ++it) {
        unsigned n = rng() % 8, x = rng() % 25, y = rng() % 25;
        vector<uint32_t> a(n);
        for (auto &v : a)
            v = 1 + rng() % 14;
        auto valid = [&](unsigned m, unsigned goal) {
            if (!m)
                return false;
            unsigned low = 99;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    low = min(low, a[i]);
            return low * unsigned(popcount(m)) >= goal;
        };
        bool ok = false;
        for (unsigned m = 0; m < (1U << n); ++m)
            if (valid(m, x)) {
                unsigned rest = ((1U << n) - 1) ^ m;
                for (auto z = rest; z; z = (z - 1) & rest)
                    if (valid(z, y))
                        ok = true;
            }
        auto p = two_minimum_capacity_groups(a, x, y);
        ck(bool(p) == ok);
        if (p) {
            array<unsigned, 2> mask{};
            for (unsigned k = 0; k < 2; ++k)
                for (auto i : (*p)[k]) {
                    ck(i < n);
                    mask[k] |= 1U << i;
                }
            ck(!(mask[0] & mask[1]) && valid(mask[0], x) && valid(mask[1], y));
        }
    }
    for (unsigned it = 0; it < 500; ++it) {
        unsigned g = 1 + rng() % 3, k = 1 + rng() % 3, n = g * k, t = rng() % 8;
        vector<uint32_t> a(n);
        for (auto &v : a)
            v = rng() % 16;
        unsigned cap = *min_element(a.begin(), a.end()) + t;
        vector<unsigned> sz(g), low(g, 99);
        optional<U> best;
        auto f = [&](auto &&rec, unsigned i) -> void {
            if (i == n) {
                if (*max_element(low.begin(), low.end()) <= cap) {
                    U v = accumulate(low.begin(), low.end(), U{});
                    if (!best || *best < v)
                        best = v;
                }
                return;
            }
            for (unsigned j = 0; j < g; ++j)
                if (sz[j] < k) {
                    bool blank = sz[j] == 0;
                    auto old = low[j];
                    low[j] = min(low[j], a[i]);
                    ++sz[j];
                    rec(rec, i + 1);
                    --sz[j];
                    low[j] = old;
                    if (blank)
                        break;
                }
        };
        f(f, 0);
        ck(tolerance_barrel_staves(a, k, t) == best);
    }
    for (unsigned it = 0; it < 670; ++it) {
        unsigned n = rng() % 15, k = 1 + rng() % 7;
        vector<int32_t> a(n);
        array<unsigned, 4> f{};
        for (auto &x : a) {
            x = rng() % 4;
            ++f[x];
        }
        unsigned best = 0;
        for (unsigned i = 0; i <= k; ++i)
            for (unsigned j = 0; j <= k - i; ++j)
                for (unsigned h = 0; h <= k - i - j; ++h) {
                    array<unsigned, 4> used{i, j, h, k - i - j - h};
                    unsigned v = n;
                    for (unsigned t = 0; t < 4; ++t)
                        if (used[t])
                            v = min(v, f[t] / used[t]);
                    best = max(best, v);
                }
        auto z = replicable_extraction_pattern(a, k);
        ck(z ? best == z->copies && z->items.size() == k : best == 0);
        if (z) {
            array<size_t, 4> taken{};
            for (auto x : z->items)
                taken.at(x) += z->copies;
            for (size_t t = 0; t < 4; ++t)
                ck(taken[t] <= f[t]);
        }
    }
    for (unsigned it = 0; it < 580; ++it) {
        unsigned n = 1 + rng() % 7, m = rng() % 8, k = rng() % 5;
        vector<uint32_t> a(n);
        for (auto &v : a)
            v = rng() % 15;
        U num = 0, den = 1;
        for (unsigned mask = 1; mask < (1U << n); ++mask) {
            unsigned count = popcount(mask), remove = n - count;
            if (remove > m)
                continue;
            U v = 0;
            for (unsigned i = 0; i < n; ++i)
                if (mask >> i & 1)
                    v += a[i];
            for (unsigned extra = 0; extra <= k * count && extra + remove <= m; ++extra)
                if ((v + extra) * den > num * count) {
                    num = v + extra;
                    den = count;
                }
        }
        auto p = remove_or_train_average(a, k, m);
        ck(p.numerator * den == num * p.denominator);
    }
    map<vector<U>, bool> memo;
    auto win = [&](auto &&rec, vector<U> v) -> bool {
        sort(v.begin(), v.end());
        if (auto it = memo.find(v); it != memo.end())
            return it->second;
        bool ok = false;
        for (unsigned j = 0; j < v.size(); ++j)
            if (v[j]) {
                auto s = v;
                --s[j];
                set<U> set(s.begin(), s.end());
                if (set.size() == v.size() && !rec(rec, s)) {
                    ok = true;
                    break;
                }
            }
        return memo[v] = ok;
    };
    for (unsigned it = 0; it < 3000; ++it) {
        vector<U> a(rng() % 8);
        for (auto &v : a)
            v = rng() % 10;
        ck(distinct_pile_decrement_first_wins(a) == win(win, a));
    }
    for (unsigned it = 0; it < 280; ++it) {
        unsigned n = rng() % 8, m = 1 + rng() % 5;
        vector<uint32_t> a(n);
        for (auto &v : a)
            v = rng() % 15;
        vector<unsigned> p(n);
        iota(p.begin(), p.end(), 0U);
        vector<U> best(n + 1, UINT64_MAX);
        do {
            U sum = 0;
            best[0] = 0;
            for (unsigned i = 0; i < n; ++i) {
                sum += U(1 + i / m) * a[p[i]];
                best[i + 1] = min(best[i + 1], sum);
            }
        } while (next_permutation(p.begin(), p.end()));
        ck(daily_sweet_penalty_curve(a, m) == best);
    }
    cout << tests << " independent checks passed\n";
}

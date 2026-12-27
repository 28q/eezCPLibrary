#include "daily/algorithm/GluedBoxInsphere.hpp"
#include "daily/algorithm/QuantityDependentBasket.hpp"
#include "daily/algorithm/WholePizzaTasteAllocation.hpp"
#include "daily/algorithm/WidthTwoMeanRedistribution.hpp"
#include "daily/algorithm/TwoDayConsecutiveStudy.hpp"
#include "daily/algorithm/SharedChargerSurvival.hpp"
#include "daily/algorithm/OneStepOccupiedHouses.hpp"
#include "daily/algorithm/NestedQuotaGroups.hpp"
#include "daily/algorithm/IndependentRangeTriangles.hpp"
#include "daily/algorithm/ValueMidpointRetainedSums.hpp"
#include "daily/algorithm/RepeatedFrequencyReplacement.hpp"
#include "daily/algorithm/PivotAndOrTripleSum.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <set>
#include <random>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    mt19937 rng(410532);
    size_t tests = 0;
    auto ck = [&](bool b) {
        assert(b);
        ++tests;
    };
    for (unsigned it = 0; it < 700; ++it) {
        unsigned n = rng() % 8;
        vector<array<uint32_t, 3>> a(n);
        for (auto &b : a)
            for (auto &x : b)
                x = 1 + rng() % 7;
        auto val = [&](size_t i, size_t j) {
            if (i == j)
                return U(*min_element(a[i].begin(), a[i].end()));
            U out = 0;
            for (unsigned x = 0; x < 3; ++x)
                for (unsigned y = 0; y < 3; ++y)
                    for (unsigned rev = 0; rev < 2; ++rev) {
                        auto A = a[i], B = a[j];
                        if (A[(x + 1) % 3] == B[(y + 1 + rev) % 3] && A[(x + 2) % 3] == B[(y + 2 - rev) % 3])
                            out = max(out, U(min({A[(x + 1) % 3], A[(x + 2) % 3], A[x] + B[y]})));
                    }
            return out;
        };
        U opt = 0;
        for (size_t i = 0; i < n; ++i)
            for (size_t j = i; j < n; ++j)
                opt = max(opt, val(i, j));
        auto z = glued_box_insphere(a);
        ck(bool(z) == bool(n));
        if (z) {
            ck(z->diameter == opt && z->boxes.size() >= 1 && z->boxes.size() <= 2 &&
               val(z->boxes[0], z->boxes.back()) == opt);
        }
    }
    for (unsigned it = 0; it < 900; ++it) {
        unsigned n = rng() % 10, b = rng() % 100;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = rng() % 20;
            y = rng() % 8;
        }
        unsigned k = 0;
        U cost = 0;
        for (unsigned m = 0; m < (1U << n); ++m) {
            unsigned t = popcount(m);
            U s = 0;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1U)
                    s += a[i].first + t * a[i].second;
            if (s <= b && (t > k || (t == k && s < cost))) {
                k = t;
                cost = s;
            }
        }
        auto z = quantity_dependent_basket(a, b);
        ck(z.items.size() == k && z.cost == cost);
        U sum = 0;
        set<size_t> seen;
        for (auto i : z.items) {
            ck(i < n && seen.insert(i).second);
            sum += a[i].first + k * a[i].second;
        }
        ck(sum == cost);
    }
    for (unsigned it = 0; it < 900; ++it) {
        unsigned n = rng() % 6, s = 1 + rng() % 6, m = 0;
        vector<PizzaTasteDemand> a(n);
        for (auto &p : a) {
            p.servings = rng() % 5;
            p.first = rng() % 9;
            p.second = rng() % 9;
            m += p.servings;
        }
        auto boxes = [&](unsigned x) { return (x + s - 1) / s; };
        U best = 0;
        auto f = [&](auto &&rec, unsigned i, unsigned x, U value) -> void {
            if (i == n) {
                if (boxes(x) + boxes(m - x) == boxes(m))
                    best = max(best, value);
                return;
            }
            auto d = a[i];
            for (unsigned t = 0; t <= d.servings; ++t)
                rec(rec, i + 1, x + t, value + t * d.first + (d.servings - t) * d.second);
        };
        f(f, 0, 0, 0);
        auto z = whole_pizza_tastes(s, a);
        ck(z.value == best && z.first_boxes + z.second_boxes == boxes(m) && z.first_slices.size() == n);
        U sum = 0;
        unsigned x = 0;
        for (unsigned i = 0; i < n; ++i) {
            auto t = z.first_slices[i];
            ck(t <= a[i].servings);
            x += t;
            sum += t * a[i].first + (a[i].servings - t) * a[i].second;
        }
        ck(sum == best && x <= s * z.first_boxes && m - x <= s * z.second_boxes);
    }
    for (unsigned a = 0; a <= 9; ++a)
        for (unsigned b = 0; b <= 9; ++b)
            for (unsigned c = 0; c <= 9; ++c) {
                vector<int32_t> v(a, -2);
                v.insert(v.end(), b, -1);
                v.insert(v.end(), c, 0);
                unsigned n = a + b + c, opt = n;
                for (unsigned x = 0; x <= n; ++x)
                    for (unsigned y = 0; y <= n - x; ++y) {
                        unsigned z = n - x - y;
                        if (y + 2 * z != b + 2 * c)
                            continue;
                        if ((!a && x) || (!c && z) || (!a && !b && y) || (!b && !c && y))
                            continue;
                        opt = min(opt, min(a, x) + min(b, y) + min(c, z));
                    }
                auto z = width_two_mean_redistribution(v);
                ck(z.shared == opt && z.values.size() == n);
                ck(accumulate(v.begin(), v.end(), 0LL) == accumulate(z.values.begin(), z.values.end(), 0LL));
            }
    for (unsigned a = 0; a <= 14; ++a)
        for (unsigned b = 0; b <= 14; ++b) {
            vector<vector<int>> d(a + 1, vector<int>(b + 1, -100));
            d[0][0] = 0;
            for (unsigned i = 1; i <= max(a, b); ++i) {
                auto e = d;
                for (unsigned j = 0; j <= a; ++j)
                    for (unsigned k = 0; k <= b; ++k) {
                        if (j + i <= a)
                            e[j + i][k] = max(e[j + i][k], d[j][k] + 1);
                        if (k + i <= b)
                            e[j][k + i] = max(e[j][k + i], d[j][k] + 1);
                    }
                d = std::move(e);
            }
            int opt = 0;
            for (auto &row : d)
                opt = max(opt, *max_element(row.begin(), row.end()));
            auto z = two_day_consecutive_study(a, b);
            set<unsigned> si(z.first.begin(), z.first.end());
            si.insert(z.second.begin(), z.second.end());
            ck(si.size() == size_t(opt) && si.size() == z.first.size() + z.second.size());
            ck(accumulate(z.first.begin(), z.first.end(), 0U) <= a &&
               accumulate(z.second.begin(), z.second.end(), 0U) <= b);
        }
    for (unsigned it = 0; it < 900; ++it) {
        unsigned n = 1 + rng() % 4, t = rng() % 6;
        vector<pair<U, uint32_t>> d(n);
        vector<long long> a(n);
        for (unsigned i = 0; i < n; ++i) {
            d[i] = {rng() % 8, rng() % 4};
            a[i] = d[i].first;
        }
        optional<U> opt;
        for (unsigned p = 0; p <= 3 * t; ++p) {
            auto f = [&](auto &&rec, vector<long long> v, unsigned left) -> bool {
                if (!left)
                    return true;
                for (unsigned i = 0; i < n; ++i) {
                    auto w = v;
                    for (unsigned j = 0; j < n; ++j)
                        w[j] -= d[j].second;
                    w[i] += p;
                    if (*min_element(w.begin(), w.end()) >= 0 && rec(rec, w, left - 1))
                        return true;
                }
                return false;
            };
            if (f(f, a, t)) {
                opt = p;
                break;
            }
        }
        ck(shared_charger_survival(d, t) == opt);
    }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = rng() % 8;
        vector<int32_t> a(n);
        for (auto &x : a)
            x = int(rng() % 7) - 3;
        size_t lo = n, hi = 0;
        auto f = [&](auto &&rec, unsigned i, set<int> used) -> void {
            if (i == n) {
                lo = min(lo, used.size());
                hi = max(hi, used.size());
                return;
            }
            for (int d = -1; d <= 1; ++d) {
                auto s = used;
                s.insert(a[i] + d);
                rec(rec, i + 1, s);
            }
        };
        f(f, 0, {});
        ck(one_step_occupied_houses(a) == pair{lo, hi});
    }
    for (unsigned it = 0; it < 500; ++it) {
        unsigned n = rng() % 8, k = 1 + rng() % 4;
        vector<unsigned> a(n), cap(k);
        for (auto &x : a)
            x = 1 + rng() % k;
        for (auto &x : cap)
            x = rng() % 5;
        vector<vector<unsigned>> used;
        size_t best = n + 1;
        auto f = [&](auto &&rec, unsigned i) -> void {
            if (i == n) {
                best = min(best, used.size());
                return;
            }
            for (size_t j = 0; j <= used.size(); ++j) {
                bool fresh = j == used.size();
                if (fresh)
                    used.emplace_back();
                used[j].push_back(a[i]);
                bool valid = true;
                for (unsigned t = 1; t <= k; ++t)
                    if (static_cast<unsigned>(count_if(used[j].begin(), used[j].end(),
                                                       [&](auto x) { return x >= t; })) > cap[t - 1])
                        valid = false;
                if (valid)
                    rec(rec, i + 1);
                used[j].pop_back();
                if (fresh) {
                    used.pop_back();
                    break;
                }
            }
        };
        f(f, 0);
        auto z = nested_quota_groups(a, cap);
        ck(z ? z->size() == best : best == n + 1);
    }
    for (unsigned it = 0; it < 1700; ++it) {
        array<pair<int, int>, 3> r;
        for (auto &[l, h] : r) {
            l = 1 + rng() % 9;
            h = l + rng() % 5;
        }
        U opt = 0;
        for (int x = r[0].first; x <= r[0].second; ++x)
            for (int y = r[1].first; y <= r[1].second; ++y)
                for (int z = r[2].first; z <= r[2].second; ++z)
                    opt += x + y > z && y + z > x && x + z > y;
        ck(independent_range_triangles(r) == opt);
    }
    for (unsigned it = 0; it < 1000; ++it) {
        vector<int32_t> a(rng() % 15);
        for (auto &x : a)
            x = int(rng() % 45) - 22;
        set<int64_t> sums;
        auto rec = [&](auto &&f, vector<int32_t> v) -> void {
            if (v.empty())
                return;
            sums.insert(accumulate(v.begin(), v.end(), int64_t{0}));
            auto [l, h] = minmax_element(v.begin(), v.end());
            if (*l == *h)
                return;
            vector<int32_t> lo, hi;
            for (auto x : v)
                (2 * int64_t(x) <= int64_t(*l) + *h ? lo : hi).push_back(x);
            f(f, lo);
            f(f, hi);
        };
        rec(rec, a);
        ck(value_midpoint_retained_sums(a) == vector<int64_t>(sums.begin(), sums.end()));
    }
    for (unsigned it = 0; it < 850; ++it) {
        vector<int64_t> a(rng() % 17);
        for (auto &x : a)
            x = int(rng() % 12) - 7;
        RepeatedFrequencyReplacement z(a);
        for (unsigned t = 0; t <= 15; ++t) {
            for (size_t i = 0; i < a.size(); ++i)
                ck(z.at(i, t) == a[i]);
            auto v = a;
            for (auto &x : v)
                x = count(a.begin(), a.end(), x);
            a = std::move(v);
        }
        for (size_t i = 0; i < a.size(); ++i)
            ck(z.at(i, UINT64_MAX) == a[i]);
    }
    for (unsigned it = 0; it < 900; ++it) {
        vector<U> a(rng() % 10);
        for (auto &x : a)
            x = U(rng()) << 32 | rng();
        uint32_t mod = rng() | 1U;
        U val = 0;
        for (U x : a)
            for (U y : a)
                for (U z : a)
                    val = (val + ((x & y) % mod) * ((x | z) % mod)) % mod;
        ck(pivot_and_or_triple_sum(a, mod) == val);
        ck(pivot_and_or_triple_sum(a, 1) == 0);
    }
    cout << tests << " independent checks passed\n";
}

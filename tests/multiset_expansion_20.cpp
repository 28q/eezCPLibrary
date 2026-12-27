#include "daily/algorithm/StageQuotaAdmissions.hpp"
#include "daily/algorithm/TwoColorJewelDescent.hpp"
#include "daily/algorithm/LeadTrumpTrickWinner.hpp"
#include "daily/algorithm/StrictFeatureDominance.hpp"
#include "daily/algorithm/FlexibleDayFarePasses.hpp"
#include "daily/algorithm/CappedMenuPairTotal.hpp"
#include "daily/algorithm/TwoTasteMealStopping.hpp"
#include "daily/algorithm/UniversalExpenseCeiling.hpp"
#include "daily/algorithm/BottleneckTimesSumSelection.hpp"
#include "daily/algorithm/QuadraticVendorBudget.hpp"
#include "daily/algorithm/AnchoredSubsetGcdCeilings.hpp"
#include "daily/algorithm/BestAverageCardinalityWindow.hpp"
#include "daily/algorithm/ExactTwoBundleFactory.hpp"
#include "daily/algorithm/IncrementBudgetSubsetAnd.hpp"
#include "daily/algorithm/PairAdditionDigitSumTotal.hpp"
#include <cassert>
#include <bit>
#include <iostream>
#include <numeric>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t tests = 0;
    auto ck = [&](bool v) {
        assert(v);
        ++tests;
    };
    mt19937 g(927010);
    for (unsigned it = 0; it < 620; ++it) {
        unsigned n = g() % 12, h = g() % 6;
        vector<AdmissionRound> r(h);
        for (auto &v : r) {
            v.seats = g() % 6;
            v.scores.resize(n);
            for (auto &x : v.scores)
                x = int(g() % 9) - 4;
        }
        auto z = stage_quota_admissions(n, r);
        vector<optional<size_t>> st(n);
        for (unsigned j = 0; j < h; ++j) {
            vector<size_t> v;
            for (unsigned rep = 0; rep < r[j].seats; ++rep) {
                optional<unsigned> best;
                for (unsigned i = 0; i < n; ++i)
                    if (!st[i] && (!best || r[j].scores[i] > r[j].scores[*best]))
                        best = i;
                if (!best)
                    break;
                st[*best] = j;
                v.push_back(*best);
            }
            ck(z.by_stage[j] == v);
        }
        ck(z.stage == st);
    }
    for (unsigned n = 1; n <= 8; ++n) {
        for (unsigned x = 0; x <= 4; ++x) {
            for (unsigned y = 0; y <= 4; ++y) {
                auto z = two_color_jewel_descent(n, x, y);
                for (unsigned blue = 0; blue < 2; ++blue) {
                    vector<U> R(n), B(n);
                    (blue ? B : R)[n - 1] = 1;
                    for (unsigned i = n; i-- > 1;) {
                        R[i - 1] += R[i];
                        B[i] += R[i] * x;
                        R[i - 1] += B[i];
                        B[i - 1] += y * B[i];
                    }
                    ck(B[0] == (blue ? z.blue : z.red));
                }
            }
        }
    }
    for (unsigned it = 0; it < 1100; ++it) {
        unsigned n = g() % 12;
        vector<pair<uint32_t, int32_t>> a(n);
        for (auto &[s, v] : a) {
            s = g() % 5;
            v = int(g() % 11) - 5;
        }
        optional<uint32_t> tr;
        if (g() % 2)
            tr = g() % 5;
        auto z = lead_trump_trick_winner(a, tr);
        if (n) {
            unsigned suit = a[0].first;
            if (tr && any_of(a.begin(), a.end(), [&](auto p) { return p.first == *tr; }))
                suit = *tr;
            unsigned best = n;
            for (unsigned i = 0; i < n; ++i)
                if (a[i].first == suit && (best == n || a[best].second < a[i].second))
                    best = i;
            ck(z == best);
        } else
            ck(!z);
    }
    for (unsigned it = 0; it < 550; ++it) {
        unsigned n = g() % 9;
        vector<FeaturePricedProduct> p(n);
        vector<unsigned> mask(n);
        for (unsigned i = 0; i < n; ++i) {
            p[i].price = g() % 7;
            unsigned h = g() % 8;
            while (h--) {
                unsigned f = g() % 6;
                p[i].features.push_back(f);
                mask[i] |= 1u << f;
            }
        }
        auto dominates = [&](unsigned i, unsigned j) {
            return p[j].price <= p[i].price && (mask[j] & mask[i]) == mask[i] &&
                   (p[j].price < p[i].price || mask[j] != mask[i]);
        };
        bool any = false;
        for (unsigned i = 0; i < n; ++i)
            for (unsigned j = 0; j < n; ++j)
                any |= dominates(i, j);
        auto z = strict_feature_dominance(p);
        ck(bool(z) == any && (!z || (z->first < n && z->second < n && dominates(z->first, z->second))));
    }
    for (unsigned it = 0; it < 320; ++it) {
        unsigned n = g() % 10, d = 1 + g() % 6, price = g() % 25;
        vector<uint32_t> v(n);
        for (auto &x : v)
            x = g() % 16;
        pair<U, unsigned> best{UINT64_MAX, 0};
        for (unsigned m = 0; m < (1u << n); ++m) {
            unsigned cards = (unsigned(popcount(m)) + d - 1) / d;
            U cost = cards * price;
            for (unsigned j = 0; j < n; ++j)
                if (!(m >> j & 1))
                    cost += v[j];
            best = min(best, {cost, cards});
        }
        auto z = flexible_day_fare_passes(v, d, price);
        U w = accumulate(v.begin(), v.end(), U(0)) + z.booklets * price;
        set<size_t> seen;
        for (auto j : z.covered) {
            ck(j < n && seen.insert(j).second);
            w -= v[j];
        }
        ck(z.covered.size() <= d * z.booklets && w == best.first && z.cost == best.first &&
           z.booklets == best.second);
    }
    for (unsigned it = 0; it < 1200; ++it) {
        unsigned n = g() % 12, m = g() % 12, cap = g() % 23;
        vector<uint32_t> a(n), b(m);
        for (auto &x : a)
            x = g() % 20;
        for (auto &x : b)
            x = g() % 20;
        U ans = 0;
        for (auto x : a)
            for (auto y : b)
                ans += min(x + y, cap);
        ck(capped_menu_pair_total(a, b, cap) == ans);
    }
    for (unsigned it = 0; it < 330; ++it) {
        unsigned n = g() % 8, x = g() % 19, y = g() % 19;
        vector<TwoTasteDish> a(n);
        for (auto &[s, t] : a) {
            s = g() % 9;
            t = g() % 9;
        }
        vector<unsigned> ord(n);
        iota(ord.begin(), ord.end(), 0u);
        unsigned mn = n, mx = 0;
        do {
            unsigned c = 0, A = 0, B = 0;
            for (auto i : ord) {
                A += a[i].first;
                B += a[i].second;
                ++c;
                if (A > x || B > y)
                    break;
            }
            mn = min(mn, c);
            mx = max(mx, c);
        } while (next_permutation(ord.begin(), ord.end()));
        ck(minimum_two_taste_meals(a, x, y) == mn && maximum_two_taste_meals(a, x, y) == mx);
    }
    for (unsigned it = 0; it < 1400; ++it) {
        unsigned n = g() % 11, b = g() % 81;
        vector<U> a(n);
        for (auto &x : a)
            x = g() % 19;
        optional<U> best;
        for (unsigned k = 1; k <= 20; ++k) {
            U sum = 0;
            for (auto x : a)
                sum += min<U>(x, k);
            if (sum > b) {
                best = k - 1;
                break;
            }
        }
        ck(universal_expense_ceiling(a, b) == best);
    }
    for (unsigned it = 0; it < 600; ++it) {
        unsigned n = g() % 11, k = g() % (n + 2);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = g() % 20;
            y = g() % 20;
        }
        auto val = [&](unsigned m) {
            U sum = 0, hi = 0;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1) {
                    sum += a[i].second;
                    hi = max<U>(hi, a[i].first);
                }
            return hi * sum;
        };
        U best = UINT64_MAX;
        for (unsigned m = 0; m < (1u << n); ++m)
            if (unsigned(popcount(m)) == k)
                best = min(best, val(m));
        auto z = bottleneck_times_sum_selection(a, k);
        ck(bool(z) == (k <= n));
        if (z) {
            unsigned m = 0;
            for (auto i : z->items) {
                ck(i < n && !(m >> i & 1));
                m |= 1u << i;
            }
            ck(z->items.size() == k && val(m) == best && z->value == best);
        }
    }
    for (unsigned it = 0; it < 650; ++it) {
        unsigned n = g() % 7, b = g() % 75;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = 1 + g() % 15;
        vector<int> f(b + 1, -999);
        f[0] = 0;
        for (auto p : a) {
            auto v = f;
            for (unsigned stock = 0; stock <= b; ++stock) {
                for (unsigned k = 1; p * k * k <= stock; ++k)
                    v[stock] = max(v[stock], f[stock - p * k * k] + int(k));
            }
            f = v;
        }
        auto z = quadratic_vendor_budget(a, b);
        U cost = 0, qty = 0;
        for (unsigned i = 0; i < n; ++i) {
            cost += a[i] * z.counts[i] * z.counts[i];
            qty += z.counts[i];
        }
        ck(z.units == unsigned(*max_element(f.begin(), f.end())) && qty == z.units && cost == z.cost &&
           cost <= b);
    }
    for (unsigned it = 0; it < 570; ++it) {
        unsigned n = 1 + g() % 9, k = 1 + g() % n;
        vector<uint32_t> a(n), best(n);
        for (auto &x : a)
            x = 1 + g() % 31;
        for (unsigned mask = 0; mask < (1u << n); ++mask)
            if (unsigned(popcount(mask)) == k) {
                unsigned d = 0;
                for (unsigned j = 0; j < n; ++j)
                    if (mask >> j & 1)
                        d = gcd(d, a[j]);
                for (unsigned j = 0; j < n; ++j)
                    if (mask >> j & 1)
                        best[j] = max(best[j], d);
            }
        ck(anchored_subset_gcd_ceilings(a, k) == best);
    }
    for (unsigned it = 0; it < 510; ++it) {
        unsigned n = 1 + g() % 12, l = 1 + g() % n, r = l + g() % (n - l + 1);
        vector<int64_t> a(n);
        for (auto &x : a)
            x = int(g() % 11) - 5;
        int64_t num = -100, den = 1;
        U ways = 0;
        for (unsigned m = 1; m < (1u << n); ++m) {
            int q = popcount(m);
            if (unsigned(q) < l || unsigned(q) > r)
                continue;
            int64_t s = 0;
            for (unsigned j = 0; j < n; ++j)
                if (m >> j & 1)
                    s += a[j];
            if (s * den > num * q) {
                num = s;
                den = q;
                ways = 1;
            } else
                ways += s * den == num * q;
        }
        auto z = best_average_cardinality_window(a, l, r);
        ck(z.numerator * den == num * int64_t(z.denominator) &&
           gcd(z.numerator, int64_t(z.denominator)) == 1 && ways == z.ways);
    }
    for (unsigned it = 0; it < 2300; ++it) {
        unsigned n = g() % 90, x = g() % 20, a = 1 + g() % 16, b = 1 + g() % 16, y = g() % 32, z = g() % 32;
        vector<unsigned> d(n + 1);
        for (unsigned j = 1; j <= n; ++j) {
            d[j] = d[j - 1] + x;
            if (j >= a)
                d[j] = min(d[j], d[j - a] + y);
            if (j >= b)
                d[j] = min(d[j], d[j - b] + z);
        }
        auto p = exact_two_bundle_factory(n, x, a, y, b, z);
        ck(p.singles + p.bundles_a * a + p.bundles_b * b == n && p.cost == d[n] &&
           p.cost == p.singles * x + p.bundles_a * y + p.bundles_b * z);
    }
    for (unsigned it = 0; it < 210; ++it) {
        unsigned n = 1 + g() % 6, k = 1 + g() % n, b = g() % 8;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = g() % 13;
        unsigned best = 0;
        auto v = a;
        auto go = [&](auto &&self, unsigned h, unsigned left) -> void {
            if (h == n) {
                for (unsigned m = 0; m < (1u << n); ++m)
                    if (unsigned(popcount(m)) == k) {
                        unsigned x = ~0u;
                        for (unsigned i = 0; i < n; ++i)
                            if (m >> i & 1)
                                x &= v[i];
                        best = max(best, x);
                    }
                return;
            }
            for (unsigned add = 0; add <= left; ++add) {
                v[h] = a[h] + add;
                self(self, h + 1, left - add);
            }
        };
        go(go, 0, b);
        auto z = increment_budget_subset_and(a, k, b);
        U value = UINT64_MAX, used = 0;
        unsigned mask = 0;
        for (auto [i, add] : z.chosen) {
            ck(i < n && !(mask >> i & 1));
            mask |= 1u << i;
            used += add;
            value &= a[i] + add;
        }
        ck(z.value == best && value == best && used <= b && z.chosen.size() == k);
    }
    for (unsigned it = 0; it < 860; ++it) {
        unsigned n = g() % 23, base = 2 + g() % 35;
        vector<U> a(n);
        for (auto &x : a)
            x = it % 8 ? U(g()) % 150 : 1000000000000000ULL - g() % 30;
        U ans = 0;
        for (U x : a)
            for (U y : a) {
                U z = x + y;
                while (z) {
                    ans += z % base;
                    z /= base;
                }
            }
        ck(pair_addition_digit_sum_total(a, base) == ans);
    }
    {
        vector<uint32_t> a{UINT32_MAX};
        auto z = increment_budget_subset_and(a, 1, UINT32_MAX);
        ck(z.value == U(UINT32_MAX) * 2);
        ck(quadratic_vendor_budget(vector<uint32_t>{1}, 1000000000000000000ULL).units == 1000000000ULL);
        ck(universal_expense_ceiling({UINT64_MAX, UINT64_MAX}, UINT64_MAX) == UINT64_MAX / 2);
    }
    cout << tests << " independent and boundary checks passed\n";
}

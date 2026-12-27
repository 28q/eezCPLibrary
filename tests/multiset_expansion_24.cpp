#include "daily/algorithm/QuotientPairRemovalScore.hpp"
#include "daily/algorithm/NearestDivisibilityChain.hpp"
#include "daily/algorithm/EqualTableDrawSchedule.hpp"
#include "daily/algorithm/ReversibleTwoIngredientKits.hpp"
#include "daily/algorithm/PairedBundleQuotients.hpp"
#include "daily/algorithm/ParallelShelfSearch.hpp"
#include "daily/algorithm/EqualQuotientRemainderPairs.hpp"
#include "daily/algorithm/AggregateScorelineAllocation.hpp"
#include "daily/algorithm/TwoDominoLabelShelves.hpp"
#include "daily/algorithm/PrescribedMexXorBag.hpp"
#include "daily/algorithm/OneSharedGiftShop.hpp"
#include "daily/algorithm/HomogeneousUnitThresholds.hpp"
#include "daily/algorithm/FactorialInventoryPayment.hpp"
#include "daily/algorithm/OneItemPerBoxRelocation.hpp"
#include "daily/algorithm/PairSumResidueTotal.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <set>
#include <bit>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t tests = 0;
    auto ck = [&](bool b) {
        assert(b);
        ++tests;
    };
    mt19937 g(500250);
    for (unsigned z = 0; z < 580; ++z) {
        unsigned n = g() % 10, k = g() % (n / 2 + 1);
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = 1 + g() % 10;
        auto solve = [&](auto &&f, unsigned mask, unsigned rem) -> U {
            if (!rem) {
                U s = 0;
                for (unsigned i = 0; i < n; ++i)
                    if (mask >> i & 1)
                        s += a[i];
                return s;
            }
            U ans = UINT64_MAX;
            for (unsigned i = 0; i < n; ++i)
                if (mask >> i & 1)
                    for (unsigned j = i + 1; j < n; ++j)
                        if (mask >> j & 1)
                            ans = min(ans, min(a[i] / a[j], a[j] / a[i]) +
                                               f(f, mask ^ (1U << i) ^ (1U << j), rem - 1));
            return ans;
        };
        auto p = quotient_pair_removal_score(a, k);
        ck(p.score == solve(solve, (1U << n) - 1, k) && p.pairs.size() == k);
        set<size_t> used;
        U actual = 0;
        for (auto [i, j] : p.pairs) {
            ck(i < n && j < n && used.insert(i).second && used.insert(j).second);
            actual += a[i] / a[j];
        }
        for (unsigned i = 0; i < n; ++i)
            if (!used.count(i))
                actual += a[i];
        ck(actual == p.score);
    }
    for (int a = 1; a <= 10; ++a)
        for (int b = 1; b <= 10; ++b)
            for (int c = 1; c <= 10; ++c) {
                unsigned best = 100;
                for (int x = 1; x <= 30; ++x)
                    for (int y = 1; y <= 30; ++y)
                        if (y % x == 0)
                            for (int h = 1; h <= 30; ++h)
                                if (h % y == 0)
                                    best = min(best, unsigned(abs(x - a) + abs(y - b) + abs(h - c)));
                auto p = nearest_divisibility_chain(a, b, c);
                auto [x, y, h] = p.values;
                ck(best == p.changes && y % x == 0 && h % y == 0 &&
                   unsigned(abs(int(x) - a) + abs(int(y) - b) + abs(int(h) - c)) == best);
            }
    for (unsigned n = 1; n <= 5; ++n) {
        EqualTableDrawSchedule e(n);
        vector<pair<unsigned, unsigned>> matches;
        for (unsigned i = 0; i < n; ++i)
            for (unsigned j = i + 1; j < n; ++j)
                matches.emplace_back(i, j);
        vector<unsigned> score(n);
        unsigned best = 100;
        auto f = [&](auto &&rec, size_t i, unsigned d) -> void {
            if (i == matches.size()) {
                if (*min_element(score.begin(), score.end()) == *max_element(score.begin(), score.end()))
                    best = min(best, d);
                return;
            }
            auto [x, y] = matches[i];
            for (unsigned t = 0; t < 3; ++t) {
                unsigned a = t == 0 ? 3 : t == 1 ? 1 : 0, b = t == 2 ? 3 : t == 1 ? 1 : 0;
                score[x] += a;
                score[y] += b;
                rec(rec, i + 1, d + (t == 1));
                score[x] -= a;
                score[y] -= b;
            }
        };
        f(f, 0, 0);
        ck(e.draws() == best);
        unsigned d = 0;
        for (auto [x, y] : matches) {
            int t = e.result(x, y);
            ck(t == -e.result(y, x));
            score[x] += t > 0 ? 3 : t == 0 ? 1 : 0;
            score[y] += t < 0 ? 3 : t == 0 ? 1 : 0;
            d += t == 0;
        }
        ck(d == best && *min_element(score.begin(), score.end()) == *max_element(score.begin(), score.end()));
    }
    for (unsigned r = 0; r <= 15; ++r)
        for (unsigned b = 0; b <= 15; ++b)
            for (unsigned a = 0; a <= 5; ++a)
                for (unsigned c = 0; c <= 5; ++c)
                    if (a + c) {
                        unsigned best = 0;
                        for (unsigned i = 0; i <= r + b; ++i)
                            for (unsigned j = 0; j <= r + b - i; ++j)
                                if (a * i + c * j <= r && c * i + a * j <= b)
                                    best = max(best, i + j);
                        auto z = reversible_two_ingredient_kits(r, b, a, c);
                        ck(z.first + z.second == best && a * z.first + c * z.second <= r &&
                           c * z.first + a * z.second <= b);
                    }
    for (unsigned it = 0; it < 820; ++it) {
        unsigned n = 2 * (g() % 6), k = 1 + g() % 12;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = g() % 32;
        auto f = [&](auto &&rec, unsigned m) -> U {
            if (!m)
                return 0;
            unsigned i = countr_zero(m);
            m ^= 1U << i;
            U v = 0;
            for (unsigned j = i + 1; j < n; ++j)
                if (m >> j & 1)
                    v = max(v, (a[i] + a[j]) / k + rec(rec, m ^ (1U << j)));
            return v;
        };
        auto z = paired_bundle_quotients(a, k);
        ck(z.total == f(f, (1U << n) - 1));
        set<size_t> seen;
        U v = 0;
        for (auto [i, j] : z.pairs) {
            ck(i < n && j < n && seen.insert(i).second && seen.insert(j).second);
            v += (a[i] + a[j]) / k;
        }
        ck(seen.size() == n && v == z.total);
    }
    for (unsigned it = 0; it < 270; ++it) {
        unsigned n = g() % 7, m = 1 + g() % 3;
        vector<uint32_t> w(n), s(m);
        for (auto &x : w)
            x = g() % 10;
        for (auto &x : s)
            x = 1 + g() % 5;
        vector<size_t> p(n);
        iota(p.begin(), p.end(), 0UL);
        U best = UINT64_MAX;
        do {
            vector<unsigned> used(m);
            auto f = [&](auto &&rec, size_t i, U cost) -> void {
                if (cost >= best)
                    return;
                if (i == n) {
                    best = cost;
                    return;
                }
                for (unsigned j = 0; j < m; ++j) {
                    ++used[j];
                    rec(rec, i + 1, cost + U(used[j]) * s[j] * w[p[i]]);
                    --used[j];
                }
            };
            f(f, 0, 0);
        } while (next_permutation(p.begin(), p.end()));
        auto z = parallel_shelf_search(w, s);
        set<size_t> ids;
        U cost = 0;
        for (unsigned j = 0; j < m; ++j)
            for (size_t k = 0; k < z[j].size(); ++k) {
                auto i = z[j][k];
                ck(i < n && ids.insert(i).second);
                cost += U(k + 1) * s[j] * w[i];
            }
        ck(ids.size() == n && best == cost);
    }
    for (unsigned x = 0; x <= 84; ++x)
        for (unsigned y = 0; y <= 70; ++y) {
            U val = 0;
            for (unsigned a = 1; a <= x; ++a)
                for (unsigned b = 1; b <= y; ++b)
                    val += a / b == a % b;
            ck(equal_quotient_remainder_pairs(x, y) == val);
        }
    for (unsigned n = 1; n <= 5; ++n)
        for (unsigned a = 0; a <= 8; ++a)
            for (unsigned b = 0; b <= 8; ++b) {
                vector<vector<unsigned>> d(a + 1, vector<unsigned>(b + 1, 99));
                d[0][0] = 0;
                for (unsigned i = 0; i < n; ++i) {
                    vector<vector<unsigned>> e(a + 1, vector<unsigned>(b + 1, 99));
                    for (unsigned x = 0; x <= a; ++x)
                        for (unsigned y = 0; y <= b; ++y)
                            for (unsigned u = 0; u <= x; ++u)
                                for (unsigned v = 0; v <= y; ++v)
                                    e[x][y] = min(e[x][y], d[x - u][y - v] + (u == v));
                    d = std::move(e);
                }
                auto p = aggregate_scoreline_allocation(n, a, b);
                U r = 0, s = 0, t = 0;
                for (auto [x, y] : p.matches) {
                    r += x;
                    s += y;
                    t += x == y;
                }
                ck(t == p.draws && p.draws == d[a][b] && r == a && s == b && p.matches.size() == n);
            }
    for (unsigned it = 0; it < 930; ++it) {
        unsigned n = g() % 9;
        vector<pair<int64_t, int64_t>> a(n);
        for (auto &[x, y] : a) {
            x = g() % 12;
            y = g() % 12;
        }
        auto ok = [&](auto mask) {
            array<set<int64_t>, 2> seen;
            for (size_t i = 0; i < n; ++i) {
                auto &s = seen[(mask >> i) & 1];
                if (!s.insert(a[i].first).second || !s.insert(a[i].second).second)
                    return false;
            }
            return true;
        };
        bool can = false;
        for (unsigned m = 0; m < (1U << n); ++m)
            can |= ok(m);
        auto z = two_domino_label_shelves(a);
        ck(bool(z) == can);
        if (z) {
            unsigned m = 0;
            for (unsigned i = 0; i < n; ++i) {
                ck((*z)[i] < 2);
                m |= (*z)[i] << i;
            }
            ck(ok(m));
        }
    }
    for (unsigned a = 0; a <= 8; ++a)
        for (unsigned b = 0; b < 16; ++b) {
            auto p = prescribed_mex_xor_bag(a, b);
            unsigned x = 0;
            for (unsigned i = 0; i < a; ++i)
                x ^= i;
            unsigned want = x ^ b, best = 3;
            for (unsigned u = 0; u < 32; ++u)
                if (u != a) {
                    if (u == want)
                        best = min(best, 1U);
                    for (unsigned v = 0; v < 32; ++v)
                        if (v != a && (u ^ v) == want)
                            best = min(best, 2U);
                }
            if (!want)
                best = 0;
            U got = x;
            for (auto y : p.extra) {
                ck(y != a);
                got ^= y;
            }
            ck(p.prefix_size == a && got == b && p.extra.size() == best);
        }
    for (unsigned it = 0; it < 700; ++it) {
        unsigned m = 1 + g() % 4, n = 2 + g() % 4;
        vector<vector<int32_t>> a(m, vector<int32_t>(n));
        for (auto &v : a)
            for (auto &x : v)
                x = int(g() % 21) - 10;
        int best = -100;
        auto f = [&](auto &&rec, unsigned i, unsigned used, int low) -> void {
            if (i == n) {
                if (popcount(used) < int(n))
                    best = max(best, low);
                return;
            }
            for (unsigned j = 0; j < m; ++j)
                rec(rec, i + 1, used | (1U << j), min(low, a[j][i]));
        };
        f(f, 0, 0, 100);
        auto r = one_shared_gift_shop(a);
        set<size_t> shops;
        int lo = 100;
        for (unsigned j = 0; j < n; ++j) {
            shops.insert(r.shop.at(j));
            lo = min(lo, a.at(r.shop[j])[j]);
        }
        ck(shops.size() < n && best == lo && r.threshold == best);
    }
    for (unsigned it = 0; it < 450; ++it) {
        unsigned n = g() % 8, cap = g() % 31;
        vector<pair<unsigned, U>> a(n);
        for (auto &[p, v] : a) {
            p = 1 + g() % 11;
            v = g() % 21;
        }
        HomogeneousUnitThresholds s(cap, a);
        for (unsigned q = 0; q < 85; ++q) {
            optional<unsigned> opt;
            for (auto [p, v] : a)
                for (unsigned k = 1; k * p <= cap; ++k)
                    if (v * k > q && (!opt || k * p < *opt))
                        opt = k * p;
            ck(s.above(q) == opt);
        }
    }
    for (unsigned it = 0; it < 1600; ++it) {
        vector<uint32_t> a(g() % 21);
        for (auto &x : a)
            x = g() % 12;
        unsigned t = g() % 13;
        auto fact = [](unsigned n) {
            U x = 1;
            while (n)
                x *= n--;
            return x;
        };
        U v = 0;
        for (auto x : a)
            v += fact(x);
        ck(factorial_inventory_payment(a, t) == (v % fact(t) == 0));
    }
    for (unsigned it = 0; it < 490; ++it) {
        unsigned n = g() % 8;
        vector<pair<size_t, uint32_t>> a(n);
        for (auto &[b, c] : a) {
            b = g() % n;
            c = g() % 12;
        }
        vector<unsigned> d(n);
        iota(d.begin(), d.end(), 0);
        U best = UINT64_MAX;
        do {
            U v = 0;
            for (unsigned i = 0; i < n; ++i)
                if (d[i] != a[i].first)
                    v += a[i].second;
            best = min(best, v);
        } while (next_permutation(d.begin(), d.end()));
        auto z = one_item_per_box_relocation(a);
        U sum = 0;
        for (auto [i, b] : z.moves) {
            ck(i < n && b < n);
            sum += a[i].second;
            a[i].first = b;
        }
        set<size_t> boxes;
        for (auto [b, c] : a) {
            (void)c;
            boxes.insert(b);
        }
        ck(boxes.size() == n && sum == best && z.cost == best);
    }
    for (unsigned it = 0; it < 1150; ++it) {
        vector<U> a(g() % 32);
        for (auto &x : a)
            x = (U(g()) << 32) | g();
        unsigned m = 1 + g() % 53;
        U s = 0;
        for (size_t i = 0; i < a.size(); ++i)
            for (size_t j = 0; j < i; ++j)
                s += (a[i] % m + a[j] % m) % m;
        ck(pair_sum_residue_total(a, m) == s);
    }
    cout << tests << " independent checks passed\n";
}

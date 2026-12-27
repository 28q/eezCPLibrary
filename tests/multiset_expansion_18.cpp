#include "daily/algorithm/IncreasingTwoPileOrders.hpp"
#include "daily/algorithm/BisectedRectanglePerimeters.hpp"
#include "daily/algorithm/BulkDeadlineSeedPlanting.hpp"
#include "daily/algorithm/CyclicDialConsensus.hpp"
#include "daily/algorithm/TwoClosestRafflePicks.hpp"
#include "daily/algorithm/WarehouseStallSelection.hpp"
#include "daily/algorithm/RecurringToyPlaytime.hpp"
#include "daily/algorithm/UnderstudyRolePairing.hpp"
#include "daily/algorithm/BestEventSeasonRankings.hpp"
#include "daily/algorithm/StrictBallotLeadFraction.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <random>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t calls = 0;
    auto ck = [&](bool p) {
        assert(p);
        ++calls;
    };
    mt19937 g(692813);
    for (unsigned l = 0; l < 140; ++l) {
        for (unsigned r = 0; r < 140; ++r) {
            unsigned a = l, b = r, i = 1;
            while (max(a, b) >= i) {
                (a >= b ? a : b) -= i;
                ++i;
            }
            auto z = increasing_two_pile_orders(l, r);
            ck(z.left == a && z.right == b && z.orders == i - 1);
        }
    }
    for (auto p : vector<pair<U, U>>{{1000000000000000000ULL, 1000000000000000000ULL},
                                     {0, 1000000000000000000ULL},
                                     {1, 1},
                                     {201, 201}}) {
        auto z = increasing_two_pile_orders(p.first, p.second);
        ck(z.orders * (z.orders + 1) / 2 + z.left + z.right == p.first + p.second &&
           max(z.left, z.right) <= z.orders);
    }
    for (int it = 0; it < 420; ++it) {
        unsigned n = g() % 9;
        vector<pair<uint32_t, uint32_t>> a(n);
        unsigned base = 0;
        for (auto &[x, y] : a) {
            x = 1 + g() % 10;
            y = 1 + g() % 10;
            base += 2 * (x + y);
        }
        long double cap = base + int(g() % 110) - 4.L;
        optional<long double> best;
        for (unsigned m = 0; m < (1u << n); ++m) {
            long double lo = base, hi = base;
            for (unsigned j = 0; j < n; ++j)
                if (m >> j & 1) {
                    auto [x, y] = a[j];
                    lo += 2 * min(x, y);
                    hi += 2 * sqrt(static_cast<long double>(x * x + y * y));
                }
            if (lo <= cap)
                best = max(best.value_or(0), min(hi, cap));
        }
        if (cap < 0) {
            cap = 0;
            best = 0;
        }
        auto z = bisected_rectangle_perimeters(a, cap);
        ck(bool(z) == bool(best) && (!z || abs(*z - *best) < 1e-12L));
    }
    for (int it = 0; it < 570; ++it) {
        unsigned n = g() % 5, d = 1 + g() % 6, slots = g() % 3;
        vector<SeasonalSeedStock> a(n);
        vector<pair<unsigned, unsigned>> single;
        for (auto &s : a) {
            s = {static_cast<unsigned>(g() % 3), static_cast<unsigned>(g() % (d + 3)),
                 static_cast<unsigned>(g() % 9)};
            for (unsigned j = 0; j < s.quantity; ++j)
                single.emplace_back(d - min(d, s.growth), s.value);
        }
        U best = 0;
        for (unsigned m = 0; m < (1u << single.size()); ++m) {
            vector<unsigned> ddl;
            U value = 0;
            for (unsigned j = 0; j < single.size(); ++j)
                if (m >> j & 1) {
                    ddl.push_back(single[j].first);
                    value += single[j].second;
                }
            sort(ddl.begin(), ddl.end());
            bool ok = true;
            for (unsigned j = 0; j < ddl.size(); ++j)
                ok &= (j + 1) <= slots * ddl[j];
            if (ok)
                best = max(best, value);
        }
        auto z = bulk_deadline_seed_planting(d, slots, a);
        ck(z.revenue == best && z.planted.size() == n);
        U val = 0;
        for (unsigned i = 0; i < n; ++i) {
            ck(z.planted[i] <= a[i].quantity);
            val += U(z.planted[i]) * a[i].value;
        }
        ck(val == best);
        for (unsigned day = 0; day <= d; ++day) {
            unsigned need = 0;
            for (unsigned i = 0; i < n; ++i)
                if (d - min(d, a[i].growth) <= day)
                    need += z.planted[i];
            ck(need <= slots * day);
        }
    }
    for (unsigned m = 1; m <= 17; ++m) {
        for (unsigned it = 0; it < 150; ++it) {
            unsigned n = g() % 20;
            vector<uint32_t> a(n);
            for (auto &x : a)
                x = g() % m;
            auto cost = [&](unsigned p) {
                U v = 0;
                for (auto x : a) {
                    unsigned diff = x > p ? x - p : p - x;
                    v += min(diff, m - diff);
                }
                return v;
            };
            U best = cost(0);
            for (unsigned p = 1; p < m; ++p)
                best = min(best, cost(p));
            auto z = cyclic_dial_consensus(m, a);
            ck(z.position < m && cost(z.position) == best && z.steps == best);
        }
    }
    for (unsigned k = 1; k <= 9; ++k) {
        for (unsigned m = 0; m < (1u << k); ++m) {
            vector<uint32_t> a;
            for (unsigned j = 0; j < k; ++j)
                if (m >> j & 1)
                    a.push_back(j + 1);
            auto dist = [](unsigned x, unsigned y) { return x > y ? x - y : y - x; };
            auto wins = [&](unsigned x, unsigned y) {
                unsigned cnt = 0;
                for (unsigned j = 1; j <= k; ++j) {
                    unsigned d = k + 1;
                    for (auto s : a)
                        d = min(d, dist(j, s));
                    cnt += min(dist(x, j), dist(y, j)) < d;
                }
                return cnt;
            };
            unsigned best = 0;
            for (unsigned x = 1; x <= k; ++x) {
                for (unsigned y = x; y <= k; ++y)
                    best = max(best, wins(x, y));
            }
            auto z = two_closest_raffle_picks(k, a);
            ck(z.covered == best && z.first && z.second && z.first <= k && z.second <= k &&
               wins(z.first, z.second) == best);
        }
    }
    for (unsigned it = 0; it < 750; ++it) {
        unsigned n = g() % 10, k = g() % (n + 2);
        vector<pair<int32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = int(g() % 15) - 7;
            y = g() % 16;
        }
        vector<int64_t> best(n, INT64_MAX);
        for (unsigned f = 0; f < n; ++f) {
            for (unsigned m = 0; m < (1u << n); ++m)
                if (!(m >> f & 1) && unsigned(popcount(m)) == k) {
                    int64_t v = a[f].second;
                    for (unsigned j = 0; j < n; ++j)
                        if (m >> j & 1)
                            v += a[j].second + abs(a[f].first - a[j].first);
                    best[f] = min(best[f], v);
                }
        }
        auto z = warehouse_stall_selection(a, k);
        ck(bool(z) == (k < n) &&
           (!z || (z->warehouse < n && z->total_cost == *min_element(best.begin(), best.end()) &&
                   best[z->warehouse] == z->total_cost)));
    }
    for (unsigned it = 0; it < 1100; ++it) {
        unsigned n = 1 + g() % 9;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = 1 + g() % 9;
            y = g() % 29;
        }
        pair<U, int> best{0, -int(n)};
        for (unsigned m = 1; m < (1u << n); ++m) {
            vector<int> next(n);
            U t = 0;
            bool fail = false;
            for (unsigned pass = 0; pass < 2 && !fail; ++pass) {
                for (unsigned j = 0; j < n; ++j)
                    if (m >> j & 1) {
                        if (t < unsigned(next[j])) {
                            fail = true;
                            break;
                        }
                        t += a[j].first;
                        next[j] = int(t + a[j].second);
                    }
            }
            best = max(best, {fail ? t : UINT64_MAX, popcount(m) - int(n)});
        }
        auto z = recurring_toy_playtime(a);
        ck(z.duration.value_or(UINT64_MAX) == best.first && int(z.removed) == -best.second);
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned n = 2 * (g() % 6);
        vector<long double> a(n);
        for (auto &v : a)
            v = (g() % 11) / 10.L;
        auto search = [&](auto &&self, unsigned m) -> long double {
            if (!m)
                return 1;
            unsigned i = countr_zero(m);
            m ^= 1u << i;
            long double best = 0;
            for (unsigned j = i + 1; j < n; ++j)
                if (m >> j & 1)
                    best = max(best, (1 - a[i] * a[j]) * self(self, m ^ (1u << j)));
            return best;
        };
        auto z = understudy_role_pairing(a);
        unsigned seen = 0;
        long double w = 1;
        for (auto [i, j] : z.pairs) {
            ck(i < n && j < n && i != j && !(seen >> i & 1) && !(seen >> j & 1));
            seen |= (1u << i) | (1u << j);
            w *= 1 - a[i] * a[j];
        }
        ck(seen + 1 == (1u << n) && abs(z.probability - w) < 1e-14L &&
           abs(w - search(search, seen)) < 1e-14L);
    }
    for (unsigned it = 0; it < 310; ++it) {
        unsigned A = 1 + g() % 6, places = 1 + g() % A, events = g() % 7, m = g() % 7;
        vector<uint32_t> p(places);
        for (auto &x : p)
            x = g() % 10;
        vector<SeasonRankingEvent> e(events);
        map<string, vector<U>> vals;
        for (auto &q : e) {
            q.weight = g() % 8;
            vector<unsigned> perm(A);
            iota(perm.begin(), perm.end(), 0u);
            shuffle(perm.begin(), perm.end(), g);
            for (unsigned j = 0; j < places; ++j) {
                auto name = string(1, char('A' + perm[j]));
                q.finishers.push_back(name);
                vals[name].push_back(q.weight * p[j]);
            }
        }
        map<string, U> score;
        for (auto const &[s, v] : vals) {
            U hi = 0;
            for (unsigned mask = 0; mask < (1u << v.size()); ++mask)
                if (unsigned(popcount(mask)) <= m) {
                    U w = 0;
                    for (unsigned j = 0; j < v.size(); ++j)
                        if (mask >> j & 1)
                            w += v[j];
                    hi = max(hi, w);
                }
            score[s] = hi;
        }
        auto out = best_event_season_rankings(p, e, m);
        ck(out.size() == vals.size());
        for (size_t i = 0; i < out.size(); ++i) {
            auto const &row = out[i];
            size_t higher = 0;
            for (auto const &[s, v] : score) {
                (void)s;
                higher += v > row.score;
            }
            ck(score.at(row.name) == row.score && row.rank == higher + 1 &&
               (!i || out[i - 1].score > row.score ||
                (out[i - 1].score == row.score && out[i - 1].name < row.name)));
        }
    }
    for (unsigned n = 0; n <= 15; ++n) {
        vector<unsigned> good(n + 1), all(n + 1);
        for (unsigned m = 0; m < (1u << n); ++m) {
            int lead = 0;
            bool ok = true;
            for (unsigned j = 0; j < n; ++j) {
                lead += (m >> j & 1) ? 1 : -1;
                ok &= lead > 0;
            }
            ++all[popcount(m)];
            good[popcount(m)] += ok;
        }
        for (unsigned a = 0; a <= n; ++a) {
            auto [p, q] = strict_ballot_lead_fraction(a, n - a);
            ck(gcd(p, q) == 1 && p * all[a] == q * good[a]);
        }
    }
    cout << calls << " independent and boundary checks passed\n";
}

#include "daily/algorithm/EarliestExchangePurchases.hpp"
#include "daily/algorithm/TwoSwapBagBalance.hpp"
#include "daily/algorithm/TwoPackChargeLifetime.hpp"
#include "daily/algorithm/PreparationAndPrebuiltOffers.hpp"
#include "daily/algorithm/TwoSessionAttendanceSplit.hpp"
#include "daily/algorithm/BalancedFinalistWinDepth.hpp"
#include "daily/algorithm/ParityTargetRemovalGame.hpp"
#include "daily/algorithm/PrefixHullPurchaseCost.hpp"
#include "daily/algorithm/PatientServiceQueueOrder.hpp"
#include "daily/algorithm/EqualNeighborCountSpectrum.hpp"
#include "daily/algorithm/AbsentBidderAuction.hpp"
#include "daily/algorithm/OrderedFractionalCupFill.hpp"
#include <bit>
#include <cassert>
#include <climits>
#include <iostream>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
static U checks;
static void ck(bool b) {
    ++checks;
    assert(b);
}
static mt19937 gen(748590);
static unsigned pick(unsigned n) { return gen() % n; }
int main() {
    for (unsigned it = 0; it < 250; ++it) {
        unsigned c = 1 + pick(3), d = 1 + pick(6), n = 1 + pick(8), k = 1 + pick(n), budget = pick(110);
        vector<vector<uint32_t>> r(c, vector<uint32_t>(d));
        for (auto &row : r)
            for (auto &x : row)
                x = pick(12);
        vector<pair<size_t, uint32_t>> a(n);
        for (auto &[cc, v] : a) {
            cc = pick(c);
            v = pick(14);
        }
        unsigned day = d;
        U best = UINT64_MAX;
        for (unsigned t = 0; t < d && day == d; ++t) {
            for (unsigned m = 0; m < (1u << n); ++m)
                if (unsigned(popcount(m)) == k) {
                    U cost = 0;
                    for (unsigned i = 0; i < n; ++i)
                        if (m >> i & 1) {
                            U p = UINT64_MAX;
                            for (unsigned j = 0; j <= t; ++j)
                                p = min(p, U(a[i].second) * r[a[i].first][j]);
                            cost += p;
                        }
                    if (cost <= budget) {
                        day = t;
                        best = min(best, cost);
                    }
                }
        }
        auto z = earliest_exchange_purchases(r, a, k, budget);
        ck(bool(z) == (day < d));
        if (z) {
            ck(z->day == day && z->cost == best);
            set<size_t> s;
            U actual = 0;
            for (auto [i, j] : z->purchases) {
                ck(i < n && j <= day && s.insert(i).second);
                actual += U(a[i].second) * r[a[i].first][j];
            }
            ck(s.size() == k && actual == best);
        }
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned n = pick(7), m = pick(7);
        vector<int32_t> a(n), b(m);
        for (auto &x : a)
            x = int(pick(18)) - 8;
        for (auto &x : b)
            x = int(pick(18)) - 8;
        auto score = [&]() {
            return abs(accumulate(a.begin(), a.end(), int64_t{}) - accumulate(b.begin(), b.end(), int64_t{}));
        };
        auto best = score();
        for (unsigned i = 0; i < n; ++i)
            for (unsigned j = 0; j < m; ++j) {
                swap(a[i], b[j]);
                best = min(best, score());
                for (unsigned h = 0; h < n; ++h)
                    for (unsigned l = 0; l < m; ++l) {
                        swap(a[h], b[l]);
                        best = min(best, score());
                        swap(a[h], b[l]);
                    }
                swap(a[i], b[j]);
            }
        auto z = two_swap_bag_balance(a, b);
        ck(z.gap == best && z.swaps.size() <= 2);
        for (auto [i, j] : z.swaps)
            swap(a.at(i), b.at(j));
        ck(score() == best);
    }
    vector<vector<int>> lifetime(101, vector<int>(101, -1));
    auto charge = [&](auto &&self, unsigned a, unsigned b) -> int {
        if (!a || !b)
            return 0;
        int &out = lifetime[a][b];
        if (out >= 0)
            return out;
        out = 0;
        if (a >= 2)
            out = max(out, 1 + self(self, a - 2, b + 1));
        if (b >= 2)
            out = max(out, 1 + self(self, a + 1, b - 2));
        return out;
    };
    for (unsigned a = 0; a <= 35; ++a)
        for (unsigned b = 0; b <= 35; ++b)
            ck(two_pack_charge_lifetime(a, b) == unsigned(charge(charge, a, b)));
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = pick(20), u = pick(15), p = pick(20);
        vector<pair<uint32_t, uint32_t>> a(pick(10)), b(pick(10));
        for (auto &[x, y] : a) {
            x = pick(20);
            y = pick(18);
        }
        for (auto &[x, y] : b) {
            x = pick(20);
            y = pick(30);
        }
        auto z = preparation_and_prebuilt_offers(n, u, a, b, p);
        auto initial = a.size(), second = b.size();
        a.emplace_back(0, u);
        b.emplace_back(0, 0);
        U best = UINT64_MAX;
        for (auto x : a)
            for (auto y : b)
                if (x.first + y.first <= p)
                    best = min(best, U(n - min(n, y.second)) * x.second);
        auto x = a[z.speed.value_or(initial)], y = b[z.stock.value_or(second)];
        ck(x.first + y.first <= p && U(n - min(n, y.second)) * x.second == best && z.time == best);
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned d = pick(6), n = pick(8), k = pick(n + 1);
        vector<vector<uint8_t>> a(n, vector<uint8_t>(d));
        for (auto &row : a)
            for (auto &x : row)
                x = pick(2);
        bool best = false;
        for (unsigned i = 0; i < d; ++i)
            for (unsigned j = 0; j < d; ++j)
                if (i != j)
                    for (unsigned m = 0; m < (1u << n); ++m)
                        if (unsigned(popcount(m)) == k) {
                            bool ok = true;
                            for (unsigned y = 0; y < n; ++y)
                                ok = ok && a[y][(m >> y & 1) ? i : j];
                            best |= ok;
                        }
        auto z = two_session_attendance_split(a, d, k);
        ck(best == bool(z));
        if (z) {
            ck(z->first != z->second && z->assigned.size() == n &&
               size_t(count(z->assigned.begin(), z->assigned.end(), z->first)) == k);
            for (unsigned i = 0; i < n; ++i)
                ck((z->assigned[i] == z->first || z->assigned[i] == z->second) && a[i][z->assigned[i]]);
        }
    }
    vector<set<unsigned>> wins(61);
    wins[1].insert(0);
    for (unsigned n = 1; n < wins.size(); ++n) {
        for (unsigned i = 1; i < n; ++i)
            for (auto a : wins[i])
                for (auto b : wins[n - i])
                    if (a <= b + 1 && b <= a + 1) {
                        wins[n].insert(a + 1);
                        wins[n].insert(b + 1);
                    }
        ck(balanced_finalist_win_depth(n) == *wins[n].rbegin());
    }
    for (unsigned n = 0; n <= 19; ++n)
        for (unsigned k = 0; k <= n; ++k) {
            vector<vector<int>> memo(n + 1, vector<int>(n + 1, -1));
            auto game = [&](auto &&self, unsigned o, unsigned e) -> bool {
                if (o + e == k)
                    return o % 2;
                int &v = memo[o][e];
                if (v >= 0)
                    return v != 0;
                bool first = (n - o - e) % 2 == 0;
                bool z = !first;
                if (o) {
                    auto y = self(self, o - 1, e);
                    z = first ? z || y : z && y;
                }
                if (e) {
                    auto y = self(self, o, e - 1);
                    z = first ? z || y : z && y;
                }
                v = z;
                return z;
            };
            for (unsigned o = 0; o <= n; ++o)
                ck(parity_target_removal_game(o, n - o, k) == game(game, o, n - o));
        }
    for (unsigned it = 0; it < 300; ++it) {
        unsigned n = 1 + pick(9);
        vector<HullPurchaseOffer> a(n);
        for (auto &[l, r, p] : a) {
            l = int(pick(8)) - 4;
            r = l + pick(6);
            p = pick(10);
        }
        auto z = prefix_hull_purchase_cost(a);
        int L = INT_MAX, R = INT_MIN;
        for (unsigned t = 0; t < n; ++t) {
            L = min(L, a[t].left);
            R = max(R, a[t].right);
            unsigned best = UINT_MAX;
            for (unsigned mask = 1; mask < 1u << (t + 1); ++mask) {
                int l = INT_MAX, r = INT_MIN;
                unsigned c = 0;
                for (unsigned i = 0; i <= t; ++i)
                    if (mask >> i & 1) {
                        l = min(l, a[i].left);
                        r = max(r, a[i].right);
                        c += a[i].price;
                    }
                if (l == L && r == R)
                    best = min(best, c);
            }
            auto [cost, i, j] = z[t];
            ck(cost == best && i <= t && j <= t && min(a[i].left, a[j].left) == L &&
               max(a[i].right, a[j].right) == R && a[i].price + (i != j ? a[j].price : 0) == cost);
        }
    }
    for (unsigned it = 0; it < 175; ++it) {
        unsigned n = pick(8);
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = pick(16);
        vector<size_t> p(n);
        iota(p.begin(), p.end(), 0u);
        auto score = [&](const auto &q) {
            unsigned wait = 0, good = 0;
            for (auto i : q) {
                good += a[i] >= wait;
                wait += a[i];
            }
            return good;
        };
        unsigned best = 0;
        do {
            best = max(best, score(p));
        } while (next_permutation(p.begin(), p.end()));
        auto z = patient_service_queue_order(a);
        ck(z.satisfied == best && score(z.order) == best &&
           set<size_t>(z.order.begin(), z.order.end()).size() == n);
    }
    for (unsigned it = 0; it < 220; ++it) {
        unsigned c = 1 + pick(6), n = pick(9);
        vector<uint32_t> counts(c);
        vector<unsigned> a(n);
        for (auto &x : a) {
            x = pick(c);
            ++counts[x];
        }
        sort(a.begin(), a.end());
        set<U> values;
        do {
            U x = 0;
            for (unsigned i = 1; i < n; ++i)
                x += a[i] == a[i - 1];
            values.insert(x);
        } while (next_permutation(a.begin(), a.end()));
        auto [lo, hi] = equal_neighbor_count_spectrum(counts);
        ck(*values.begin() == lo && *values.rbegin() == hi && hi - lo + 1 == values.size());
    }
    for (unsigned it = 0; it < 200; ++it) {
        unsigned n = pick(21);
        vector<pair<uint32_t, U>> a(n);
        U price = 0;
        for (auto &x : a) {
            price += 1 + pick(8);
            x = {pick(7), price};
        }
        AbsentBidderAuction q(a);
        for (unsigned m = 0; m < 128; ++m) {
            vector<uint32_t> absent;
            for (unsigned i = 0; i < 7; ++i)
                if (m >> i & 1)
                    absent.push_back(i);
            optional<pair<uint32_t, U>> winner;
            for (auto x : a)
                if (!(m >> x.first & 1) && (!winner || winner->first != x.first))
                    winner = x;
            ck(q.query(absent) == winner);
        }
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned n = pick(6), q = 1 + pick(5), p = pick(q + 1), w = pick(26);
        vector<uint32_t> a(n), fill(n);
        for (auto &x : a)
            x = pick(6);
        auto valid = [&](const auto &v) {
            U sum = 0;
            for (unsigned i = 0; i < n; ++i) {
                sum += v[i];
                if (v[i] > a[i] || q * v[i] < p * a[i])
                    return false;
                for (unsigned j = 0; j < n; ++j)
                    if (a[i] > a[j] && v[i] < v[j])
                        return false;
            }
            return sum == w;
        };
        auto dfs = [&](auto &&self, unsigned i) -> bool {
            if (i == n)
                return valid(fill);
            for (unsigned x = 0; x <= a[i]; ++x) {
                fill[i] = x;
                if (self(self, i + 1))
                    return true;
            }
            return false;
        };
        bool ok = dfs(dfs, 0);
        auto z = ordered_fractional_cup_fill(a, w, p, q);
        ck(bool(z) == ok);
        if (z)
            ck(valid(*z));
    }
    cout << checks << " independent checks passed\n";
}

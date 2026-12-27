#include "daily/algorithm/SingleMaltedFlavorPreferences.hpp"
#include "daily/algorithm/OrderedLotTypeMatching.hpp"
#include "daily/algorithm/SwissBracketPrizeRanks.hpp"
#include "daily/algorithm/ShynessThresholdInvitations.hpp"
#include "daily/algorithm/ParallelTargetMixture.hpp"
#include "daily/algorithm/ForbiddenDrinkPreferences.hpp"
#include "daily/algorithm/DualShiftQuorumCount.hpp"
#include "daily/algorithm/SharedXorCostBudget.hpp"
#include "daily/algorithm/HouseStoneScore.hpp"
#include <cassert>
#include <cmath>
#include <bit>
#include <iostream>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    mt19937 g(3229691);
    size_t tests = 0;
    auto ck = [&](bool b) {
        assert(b);
        ++tests;
    };
    auto near = [](long double a, long double b) { return abs(a - b) < 1e-10L * (1 + abs(b)); };
    for (unsigned it = 0; it < 700; ++it) {
        unsigned n = g() % 8, m = g() % 13;
        vector<FlavorPreferences> a(m);
        for (auto &p : a) {
            for (unsigned i = 0; i < n; ++i)
                if (g() % 4 == 0)
                    p.normal.push_back(i);
            if (n && g() % 2)
                p.malted = g() % n;
        }
        unsigned best = n + 1, w = 0;
        for (unsigned b = 0; b < (1U << n); ++b) {
            bool ok = true;
            for (const auto &p : a) {
                bool hit = p.malted && (b >> *p.malted & 1);
                for (auto i : p.normal)
                    hit |= !(b >> i & 1U);
                ok &= hit;
            }
            if (ok && static_cast<unsigned>(popcount(b)) < best) {
                best = popcount(b);
                w = b;
            }
        }
        auto z = minimum_malted_flavors(n, a);
        ck(bool(z) == (best <= n));
        if (z)
            for (unsigned i = 0; i < n; ++i)
                ck((*z)[i] == bool(w >> i & 1U));
    }
    for (unsigned it = 0; it < 1200; ++it) {
        auto make = [&]() {
            vector<TypedShipmentLot> x(g() % 7);
            for (auto &p : x) {
                p.count = g() % 5;
                p.type = int(g() % 4) - 1;
            }
            return x;
        };
        auto a = make(), b = make();
        vector<int> A, B;
        for (auto [c, t] : a)
            A.insert(A.end(), c, t);
        for (auto [c, t] : b)
            B.insert(B.end(), c, t);
        vector<unsigned> last(B.size() + 1);
        for (int x : A) {
            auto v = last;
            for (size_t j = 1; j <= B.size(); ++j)
                v[j] = max({last[j], v[j - 1], last[j - 1] + (x == B[j - 1])});
            last = std::move(v);
        }
        ck(ordered_lot_type_matches(a, b) == last.back());
    }
    for (unsigned r = 0; r <= 3; ++r) {
        unsigned n = 1U << r;
        vector<unsigned> perm(n), lo(n, n), hi(n);
        iota(perm.begin(), perm.end(), 0U);
        do {
            vector<vector<unsigned>> group{perm};
            for (unsigned t = 0; t < r; ++t) {
                vector<vector<unsigned>> next;
                for (auto &v : group) {
                    vector<unsigned> wins, loss;
                    for (size_t i = 0; i < v.size(); i += 2) {
                        wins.push_back(min(v[i], v[i + 1]));
                        loss.push_back(max(v[i], v[i + 1]));
                    }
                    next.push_back(wins);
                    next.push_back(loss);
                }
                group = std::move(next);
            }
            for (unsigned i = 0; i < n; ++i) {
                unsigned team = group[i][0];
                lo[team] = min(lo[team], i);
                hi[team] = max(hi[team], i);
            }
        } while (next_permutation(perm.begin(), perm.end()));
        for (unsigned p = 1; p <= n; ++p) {
            unsigned x = 0, y = 0;
            for (unsigned i = 0; i < n; ++i) {
                if (hi[i] < p)
                    x = i;
                if (lo[i] < p)
                    y = i;
            }
            ck(swiss_bracket_prize_ranks(r, p) == pair<U, U>{x, y});
        }
    }
    for (unsigned it = 0; it < 750; ++it) {
        unsigned n = g() % 15;
        vector<U> a(n);
        for (auto &x : a)
            x = g() % 4;
        unsigned h = 0;
        for (;; ++h) {
            U up = h;
            vector<bool> on(n);
            for (unsigned t = 0; t < n; ++t)
                for (unsigned j = 0; j < n; ++j)
                    if (!on[j] && up >= j) {
                        up += a[j];
                        on[j] = true;
                    }
            bool ok = true;
            for (unsigned j = 0; j < n; ++j)
                if (a[j] && !on[j])
                    ok = false;
            if (ok)
                break;
        }
        ck(shyness_threshold_invitations(a) == h);
    }
    for (unsigned it = 0; it < 800; ++it) {
        unsigned n = g() % 7, target = g() % 10, volume = 1 + g() % 11;
        vector<MixtureSource> a(n);
        for (auto &p : a) {
            p.rate = g() % 6;
            p.temperature = g() % 10;
        }
        long double opt = 0;
        for (unsigned m = 0; m < (1U << n); ++m) {
            long long q = 0, h = 0;
            for (unsigned j = 0; j < n; ++j)
                if (m >> j & 1) {
                    q += a[j].rate;
                    h += static_cast<long long>(a[j].rate) * (int(a[j].temperature) - int(target));
                }
            if (!h)
                opt = max(opt, static_cast<long double>(q));
            for (unsigned j = 0; j < n; ++j)
                if (!(m >> j & 1) && a[j].temperature != target) {
                    auto x =
                        -static_cast<long double>(h) / (static_cast<long double>(a[j].temperature) - target);
                    if (x >= 0 && x <= a[j].rate)
                        opt = max(opt, q + x);
                }
        }
        auto z = parallel_target_mixture(a, volume, target);
        ck(z ? opt > 0 && near(*z, volume / opt) : opt == 0);
    }
    for (unsigned it = 0; it < 850; ++it) {
        unsigned p = g() % 8;
        auto word = [&](unsigned m) {
            string s(p, '0');
            for (unsigned i = 0; i < p; ++i)
                s[p - 1 - i] = char('0' + (m >> i & 1U));
            return s;
        };
        vector<string> w(g() % 9), f(g() % 13);
        for (auto &s : w)
            s = word(g());
        for (auto &s : f)
            s = word(g());
        optional<pair<U, string>> opt;
        for (unsigned m = 0; m < (1U << p); ++m) {
            auto s = word(m);
            if (find(f.begin(), f.end(), s) != f.end())
                continue;
            U c = 0;
            for (const auto &t : w)
                for (unsigned j = 0; j < p; ++j)
                    c += s[j] != t[j];
            auto z = pair{c, s};
            if (!opt || z < *opt)
                opt = z;
        }
        auto z = forbidden_drink_preferences(p, w, f);
        ck(z ? opt && z->recipe == opt->second && z->complaints == opt->first : !opt);
    }
    for (unsigned it = 0; it < 700; ++it) {
        unsigned n = g() % 9, x = g() % 20, y = g() % 20;
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[u, v] : a) {
            u = g() % 7;
            v = g() % 7;
        }
        U opt = 0;
        auto f = [&](auto &&rec, unsigned i, unsigned v, unsigned w) -> void {
            if (i == n) {
                opt += v >= x && w >= y;
                return;
            }
            rec(rec, i + 1, v + a[i].first, w);
            rec(rec, i + 1, v, w + a[i].second);
            rec(rec, i + 1, v + a[i].first, w + a[i].second);
        };
        f(f, 0, 0, 0);
        ck(dual_shift_quorum_count(a, x, y) == opt);
    }
    for (unsigned it = 0; it < 1500; ++it) {
        unsigned n = 1 + g() % 10, b = g() % 110;
        vector<U> a(n);
        for (auto &x : a)
            x = g() % 64;
        optional<U> best;
        for (U k = 0; k < 256; ++k) {
            U c = 0;
            for (auto x : a)
                c += x ^ k;
            if (c <= b)
                best = k;
        }
        ck(shared_xor_cost_budget(a, b) == best);
    }
    ck(shared_xor_cost_budget(vector<U>{0}, UINT64_MAX) == UINT64_MAX);
    ck(shared_xor_cost_budget(vector<U>{UINT64_MAX, 0}, UINT64_MAX) == UINT64_MAX);
    ck(!shared_xor_cost_budget(vector<U>{UINT64_MAX, 0}, UINT64_MAX - 1));
    for (unsigned it = 0; it < 900; ++it) {
        unsigned h = g() % 7, s = g() % 4;
        using P = pair<int32_t, int32_t>;
        vector<P> a(g() % 10), b(g() % 10);
        for (auto v : {&a, &b})
            for (auto &[x, y] : *v) {
                x = int(g() % 17) - 8;
                y = int(g() % 17) - 8;
            }
        auto score = [&](const auto &own, const auto &other) {
            unsigned total = 0;
            for (auto [x, y] : own) {
                auto d = x * x + y * y;
                if (d > int((h + s) * (h + s)))
                    continue;
                bool ok = true;
                for (auto [u, v] : other)
                    if (u * u + v * v < d)
                        ok = false;
                total += ok;
            }
            return total;
        };
        ck(house_stone_score(h, s, a, b) == array<size_t, 2>{score(a, b), score(b, a)});
    }
    cout << tests << " independent checks passed\n";
}

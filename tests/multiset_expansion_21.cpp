#include "daily/algorithm/ThreeColorPairDistance.hpp"
#include "daily/algorithm/ThirdColorBallConversions.hpp"
#include "daily/algorithm/MaximumDivisibilityAntichainMembers.hpp"
#include "daily/algorithm/ModularDraftEqualityGame.hpp"
#include "daily/algorithm/DivisibleIncrementPair.hpp"
#include "daily/algorithm/ReciprocalTripleExtrema.hpp"
#include "daily/algorithm/ThreePairProductBound.hpp"
#include "daily/algorithm/EditableEndpointQuorum.hpp"
#include "daily/algorithm/CompulsoryCardFlipDraft.hpp"
#include "daily/algorithm/MovableBallotLeadTraces.hpp"
#include "daily/algorithm/FourBalancedNamedTeams.hpp"
#include "daily/algorithm/DiminishingAttractionHarvest.hpp"
#include <cassert>
#include <iostream>
#include <random>
#include <queue>
#include <set>
#include <bit>
#include <map>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t tests = 0;
    auto ck = [&](bool x) {
        assert(x);
        ++tests;
    };
    mt19937 g(290074);
    for (unsigned it = 0; it < 650; ++it) {
        unsigned n = 2 * (g() % 6);
        vector<pair<unsigned, int64_t>> a(n);
        for (auto &[c, x] : a) {
            c = g() % 3;
            x = int(g() % 31) - 15;
        }
        auto opt = [&](auto &&self, unsigned m) -> U {
            if (!m)
                return 0;
            unsigned i = countr_zero(m);
            m ^= 1u << i;
            U best = 999;
            for (unsigned j = i + 1; j < n; ++j)
                if (m >> j & 1)
                    best = min(best, (a[i].first == a[j].first ? 0 : U(abs(a[i].second - a[j].second))) +
                                         self(self, m ^ (1u << j)));
            return best;
        };
        ck(three_color_pair_distance(a) == opt(opt, (1u << n) - 1));
    }
    {
        vector<pair<unsigned, int64_t>> p{{0, INT64_MIN}, {1, INT64_MAX}};
        ck(three_color_pair_distance(p) == UINT64_MAX);
    }
    for (unsigned sum = 0; sum <= 14; ++sum) {
        for (unsigned x = 0; x <= sum; ++x) {
            for (unsigned y = 0; x + y <= sum; ++y) {
                array<unsigned, 3> a{x, y, sum - x - y};
                map<array<unsigned, 3>, unsigned> d;
                queue<array<unsigned, 3>> q;
                q.push(a);
                d[a] = 0;
                while (!q.empty()) {
                    auto s = q.front();
                    q.pop();
                    for (unsigned c = 0; c < 3; ++c) {
                        auto b = s;
                        auto i = (c + 1) % 3, j = (c + 2) % 3;
                        if (!b[i] || !b[j])
                            continue;
                        --b[i];
                        --b[j];
                        b[c] += 2;
                        if (d.emplace(b, d[s] + 1).second)
                            q.push(b);
                    }
                }
                auto z = third_color_ball_conversions(a);
                for (unsigned c = 0; c < 3; ++c) {
                    array<unsigned, 3> t{};
                    t[c] = sum;
                    ck(bool(z[c]) == d.contains(t) && (!z[c] || *z[c] == d.at(t)));
                }
            }
        }
    }
    for (unsigned m = 1; m <= 8; ++m) {
        for (unsigned it = 0; it < (m <= 4 ? 160u : 48u); ++it) {
            vector<uint32_t> a;
            for (unsigned j = 1; j <= 2 * m; ++j)
                if (g() % 5)
                    a.push_back(j);
            vector<bool> w(a.size());
            for (unsigned s = 0; s < (1u << a.size()); ++s)
                if (unsigned(popcount(s)) == m) {
                    bool ok = true;
                    for (unsigned i = 0; i < a.size() && ok; ++i)
                        if (s >> i & 1) {
                            for (unsigned j = 0; j < i; ++j)
                                if ((s >> j & 1) && a[i] % a[j] == 0)
                                    ok = false;
                        }
                    if (ok)
                        for (unsigned i = 0; i < a.size(); ++i)
                            if (s >> i & 1)
                                w[i] = true;
                }
            ck(maximum_divisibility_antichain_members(m, a) == w);
        }
    }
    for (unsigned m = 2; m <= 9; ++m) {
        for (unsigned it = 0; it < 440; ++it) {
            unsigned n = 2 * (g() % 5);
            vector<uint32_t> v(n);
            for (auto &x : v)
                x = g() % m;
            map<pair<unsigned, unsigned>, bool> memo;
            auto rec = [&](auto &&self, unsigned mask, unsigned d) -> bool {
                if (!mask)
                    return d == 0;
                auto key = pair{mask, d};
                if (memo.contains(key))
                    return memo[key];
                bool alice = popcount(mask) % 2 == 0;
                bool ans = alice;
                for (unsigned i = 0; i < n; ++i)
                    if (mask >> i & 1) {
                        auto child = self(self, mask ^ (1u << i), (d + (alice ? v[i] : m - v[i])) % m);
                        if (child != alice) {
                            ans = child;
                            break;
                        }
                    }
                return memo[key] = ans;
            };
            ck(modular_draft_second_equal(m, v) == rec(rec, (1u << n) - 1, 0));
        }
    }
    for (unsigned a = 1; a <= 100; ++a) {
        for (unsigned b = 1; b <= 100; ++b) {
            unsigned best = 200;
            for (unsigned x = 0; x <= b; ++x) {
                for (unsigned y = 0; y < min(best - x + 1, a + x); ++y)
                    if ((b + y) % (a + x) == 0)
                        best = min(best, x + y);
                if (x >= best)
                    break;
            }
            auto z = divisible_increment_pair(a, b);
            ck(z.total == best && z.first + z.second == best && (b + z.second) % (a + z.first) == 0);
        }
    }
    for (unsigned it = 0; it < 970; ++it) {
        unsigned n = 3 + g() % 11;
        vector<int32_t> a(n);
        for (auto &v : a) {
            v = 1 + g() % 50;
            if (g() % 2)
                v = -v;
        }
        int64_t ln = 1000, ld = 1, hn = -1000, hd = 1;
        for (unsigned i = 0; i < n; ++i) {
            for (unsigned j = 0; j < i; ++j) {
                for (unsigned k = 0; k < j; ++k) {
                    int64_t p = a[i] + a[j] + a[k], q = int64_t(a[i]) * a[j] * a[k];
                    if (q < 0) {
                        p = -p;
                        q = -q;
                    }
                    if (ln * q > ld * p) {
                        ln = p;
                        ld = q;
                    }
                    if (hn * q < hd * p) {
                        hn = p;
                        hd = q;
                    }
                }
            }
        }
        auto z = *reciprocal_triple_extrema(a);
        ck(z.first.numerator * ld == ln * z.first.denominator &&
           z.second.numerator * hd == hn * z.second.denominator);
        for (auto f : {z.first, z.second}) {
            auto [i, j, k] = f.indices;
            ck(i < n && j < n && k < n && i != j && j != k && i != k &&
               int64_t(a[i] + a[j] + a[k]) * f.denominator == f.numerator * int64_t(a[i]) * a[j] * a[k]);
        }
    }
    for (unsigned n = 0; n <= 60; ++n) {
        unsigned count = 0;
        for (unsigned a = 1; a <= n; ++a)
            for (unsigned b = 1; b <= n; ++b)
                for (unsigned c = 1; c <= n; ++c)
                    count += a * b <= n && b * c <= n && a * c <= n;
        for (auto mod : {1u, 7u, 998244353u, UINT32_MAX})
            ck(three_pair_product_bound(n, mod) == count % mod);
    }
    for (unsigned it = 0; it < 600; ++it) {
        unsigned n = g() % 9, m = g() % (n + 2);
        int l = int(g() % 10) - 4, r = int(g() % 10) - 4;
        vector<int32_t> a(n);
        for (auto &x : a)
            x = int(g() % 10) - 4;
        auto z = editable_endpoint_quorum(l, r, a, m);
        ck(bool(z) == (m <= n));
        if (!z)
            continue;
        int best = m ? 1000 : 0;
        for (int lo = -5; lo <= 6; ++lo) {
            for (int hi = lo; hi <= 6; ++hi) {
                vector<int> moves;
                for (auto x : a)
                    moves.push_back(max({0, lo - x, x - hi}));
                sort(moves.begin(), moves.end());
                best = min(best, abs(lo - l) + abs(hi - r) + accumulate(moves.begin(), moves.begin() + m, 0));
            }
        }
        unsigned ok = 0;
        for (auto x : a)
            ok += z->left <= x && x <= z->right;
        ck(z->cost == unsigned(best) && (!m || ok >= m));
    }
    for (unsigned it = 0; it < 330; ++it) {
        unsigned n = g() % 7;
        vector<pair<int32_t, int32_t>> a(n);
        for (auto &[x, y] : a) {
            x = int(g() % 13) - 6;
            y = int(g() % 13) - 6;
        }
        map<pair<unsigned, unsigned>, int> d;
        auto go = [&](auto &&self, unsigned remain, unsigned flipped) -> int {
            if (!remain)
                return 0;
            auto key = pair{remain, flipped & remain};
            if (d.contains(key))
                return d[key];
            int low = 999;
            for (unsigned i = 0; i < n; ++i)
                if (remain >> i & 1) {
                    int high = -999;
                    unsigned f = flipped ^ (1u << i);
                    for (unsigned j = 0; j < n; ++j)
                        if (remain >> j & 1)
                            high = max(high, (f >> j & 1 ? a[j].second : a[j].first) +
                                                 self(self, remain ^ (1u << j), f));
                    low = min(low, high);
                }
            return d[key] = low;
        };
        ck(compulsory_card_flip_draft(a) == go(go, (1u << n) - 1, 0));
    }
    for (unsigned n = 0; n <= 11; ++n) {
        for (unsigned m = 0; m < (1u << n); ++m) {
            string s(n, 'A');
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    s[i] = 'B';
            for (char v : {'A', 'B'}) {
                set<string> traces;
                for (unsigned q = 0; q <= n; ++q) {
                    auto w = s;
                    w.insert(q, 1, v);
                    int d = 0;
                    string t;
                    for (auto c : w) {
                        d += c == 'A' ? 1 : -1;
                        t += d > 0 ? 'A' : d < 0 ? 'B' : '=';
                    }
                    traces.insert(t);
                }
                ck(movable_ballot_lead_traces(s, v) == traces.size());
            }
        }
    }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = g() % 9;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = 1 + g() % 7;
        unsigned best = 0;
        for (unsigned s = 0; s < (1u << (2 * n)); ++s) {
            array<unsigned, 4> v{};
            for (unsigned j = 0; j < n; ++j)
                v[s >> (2 * j) & 3] += a[j];
            best += v[0] && v[2] && v[0] == v[1] && v[2] == v[3];
        }
        for (auto mod : {1u, 3u, 998244353u})
            ck(four_balanced_named_teams(a, mod) == best % mod);
    }
    for (unsigned it = 0; it < 1200; ++it) {
        unsigned n = g() % 11, k = g() % 58;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = g() % 16;
        auto w = a;
        U best = 0;
        for (unsigned q = 0; q < k && !w.empty(); ++q) {
            auto it = max_element(w.begin(), w.end());
            if (!*it)
                break;
            best += *it;
            --*it;
        }
        auto z = diminishing_attraction_harvest(a, k);
        U spent = 0, score = 0;
        for (unsigned i = 0; i < n; ++i) {
            ck(z.uses[i] <= a[i]);
            spent += z.uses[i];
            for (unsigned h = 0; h < z.uses[i]; ++h)
                score += a[i] - h;
        }
        ck(spent <= k && best == score && score == z.reward);
    }
    cout << tests << " independent and boundary checks passed\n";
}

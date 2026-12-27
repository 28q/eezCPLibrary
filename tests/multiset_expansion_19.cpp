#include "daily/algorithm/ThreeIngredientApproval.hpp"
#include "daily/algorithm/OpponentAdjustedSportsRatings.hpp"
#include "daily/algorithm/SurprisingJuryTotals.hpp"
#include "daily/algorithm/RenewableActivityEnergy.hpp"
#include "daily/algorithm/PeriodicStockConsumptionBounds.hpp"
#include "daily/algorithm/EvenCommitteeTie.hpp"
#include "daily/algorithm/RoundedSurveyShares.hpp"
#include "daily/algorithm/DistinctTwoResourceBundles.hpp"
#include "daily/algorithm/CommonInkQuota.hpp"
#include "daily/algorithm/MultiplicativeIndexTriples.hpp"
#include "daily/algorithm/TargetDiceGroupRerolls.hpp"
#include <cassert>
#include <bit>
#include <cmath>
#include <iostream>
#include <random>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
int main() {
    size_t tests = 0;
    auto ck = [&](bool v) {
        assert(v);
        ++tests;
    };
    mt19937 g(392114);
    for (unsigned it = 0; it < 550; ++it) {
        unsigned B = g() % 16, n = g() % 16;
        vector<array<uint32_t, 3>> a(n);
        for (auto &v : a)
            for (auto &x : v)
                x = g() % (B + 3);
        auto score = [&](array<uint32_t, 3> w) {
            unsigned q = 0;
            for (auto v : a)
                q += v[0] <= w[0] && v[1] <= w[1] && v[2] <= w[2];
            return q;
        };
        unsigned best = 0;
        for (unsigned x = 0; x <= B; ++x) {
            for (unsigned y = 0; y <= B - x; ++y)
                best = max(best, score({x, y, B - x - y}));
        }
        auto p = three_ingredient_approval(B, a);
        ck(p.accepted == best && p.accepted == score(p.amounts) &&
           p.amounts[0] + p.amounts[1] + p.amounts[2] == B);
    }
    for (unsigned it = 0; it < 220; ++it) {
        unsigned n = 3 + g() % 9;
        vector<string> t(n, string(n, '.'));
        for (unsigned i = 0; i < n; ++i) {
            for (unsigned j = 0; j < i; ++j)
                if (i - j == 1 || (i == n - 1 && !j) || g() % 2) {
                    bool win = g() % 2;
                    t[i][j] = win ? '1' : '0';
                    t[j][i] = win ? '0' : '1';
                }
        }
        auto wp = [&](unsigned i, unsigned drop) {
            unsigned w = 0, d = 0;
            for (unsigned j = 0; j < n; ++j)
                if (j != drop && t[i][j] != '.') {
                    ++d;
                    w += t[i][j] == '1';
                }
            return static_cast<long double>(w) / d;
        };
        auto ow = [&](unsigned i) {
            long double q = 0;
            unsigned d = 0;
            for (unsigned j = 0; j < n; ++j)
                if (t[i][j] != '.') {
                    ++d;
                    q += wp(j, i);
                }
            return q / d;
        };
        auto z = opponent_adjusted_sports_ratings(t);
        for (unsigned i = 0; i < n; ++i) {
            unsigned d = 0;
            long double oow = 0;
            for (unsigned j = 0; j < n; ++j)
                if (t[i][j] != '.') {
                    ++d;
                    oow += ow(j);
                }
            oow /= d;
            ck(abs(z[i].wins - wp(i, n)) < 1e-13L && abs(z[i].opponents - ow(i)) < 1e-13L &&
               abs(z[i].second_opponents - oow) < 1e-13L &&
               abs(z[i].overall - (wp(i, n) + 2 * ow(i) + oow) / 4) < 1e-13L);
        }
    }
    for (unsigned it = 0; it < 420; ++it) {
        unsigned n = g() % 8, s = g() % (n + 2), p = g() % 13;
        vector<unsigned> tot(n);
        for (auto &v : tot)
            v = g() % 31;
        vector<int> f(n + 1, -1000);
        f[0] = 0;
        for (auto v : tot) {
            auto next = vector<int>(n + 1, -1000);
            for (unsigned x = 0; x <= 10; ++x) {
                for (unsigned y = 0; y <= 10; ++y) {
                    if (x + y > v || v - x - y > 10)
                        continue;
                    unsigned z = v - x - y, hi = max({x, y, z}), lo = min({x, y, z});
                    if (hi - lo > 2)
                        continue;
                    unsigned d = hi - lo == 2;
                    for (unsigned j = 0; j + d <= n; ++j)
                        if (f[j] >= 0)
                            next[j + d] = max(next[j + d], f[j] + int(hi >= p));
                }
            }
            f = next;
        }
        auto z = surprising_jury_totals(tot, s, p);
        ck(bool(z) == (s <= n && f[s] >= 0) && (!z || *z == unsigned(f[s])));
    }
    for (unsigned it = 0; it < 800; ++it) {
        unsigned cap = g() % 12, r = g() % 15, n = g() % 14;
        vector<uint32_t> v(n);
        for (auto &x : v)
            x = g() % 15;
        vector<int> d(cap + 1, -1);
        d[cap] = 0;
        for (auto val : v) {
            vector<int> nd(cap + 1, -1);
            for (unsigned stock = 0; stock <= cap; ++stock)
                if (d[stock] >= 0) {
                    for (unsigned use = 0; use <= stock; ++use) {
                        unsigned e = min(cap, stock - use + r);
                        nd[e] = max(nd[e], int(use * val) + d[stock]);
                    }
                }
            d = nd;
        }
        auto z = renewable_activity_energy(cap, r, v);
        U gain = 0;
        unsigned stock = cap;
        for (unsigned i = 0; i < n; ++i) {
            ck(z.spent[i] <= stock);
            stock = min(cap, stock - z.spent[i] + r);
            gain += z.spent[i] * v[i];
        }
        ck(z.value == gain && gain == unsigned(*max_element(d.begin(), d.end())));
    }
    for (unsigned it = 0; it < 1600; ++it) {
        unsigned n = g() % 8;
        vector<uint32_t> a(n);
        for (auto &v : a)
            v = g() % 13;
        unsigned free = 0, best = 9999, rate = 0;
        for (unsigned i = 1; i < n; ++i) {
            for (unsigned c = 0;; ++c)
                if (c + a[i] >= a[i - 1]) {
                    free += c;
                    break;
                }
        }
        for (unsigned r = 0; r <= 14; ++r) {
            unsigned used = 0;
            bool ok = true;
            for (unsigned i = 1; i < n; ++i) {
                unsigned end = a[i - 1] - min(a[i - 1], r);
                ok &= end <= a[i];
                used += a[i - 1] - end;
            }
            if (ok && used < best) {
                best = used;
                rate = r;
            }
        }
        auto z = periodic_stock_consumption_bounds(a);
        ck(z.free_use == free && z.constant_use == best && z.interval_rate == rate);
    }
    for (unsigned it = 0; it < 360; ++it) {
        unsigned n = g() % 9, k = 2 * (g() % (n / 2 + 1));
        vector<long double> p(n);
        for (auto &v : p)
            v = (g() % 11) / 10.L;
        auto prob = [&](unsigned mask) {
            long double ans = 0;
            for (unsigned yes = mask;; yes = (yes - 1) & mask) {
                if (unsigned(popcount(yes)) == k / 2) {
                    long double w = 1;
                    for (unsigned j = 0; j < n; ++j)
                        if (mask >> j & 1)
                            w *= yes >> j & 1 ? p[j] : 1 - p[j];
                    ans += w;
                }
                if (!yes)
                    break;
            }
            return ans;
        };
        long double best = 0;
        for (unsigned mask = 0; mask < (1u << n); ++mask)
            if (unsigned(popcount(mask)) == k)
                best = max(best, prob(mask));
        auto z = even_committee_tie(p, k);
        unsigned mask = 0;
        for (auto j : z.members) {
            ck(j < n && !(mask >> j & 1));
            mask |= 1u << j;
        }
        ck(z.members.size() == k && abs(prob(mask) - best) < 1e-13L && abs(z.probability - best) < 1e-13L);
    }
    for (unsigned it = 0; it < 1100; ++it) {
        unsigned n = 1 + g() % 27, m = g() % 6, avail = n;
        vector<uint32_t> c(m);
        for (auto &v : c) {
            v = g() % (avail + 1);
            avail -= v;
        }
        auto round = [&](unsigned x) { return (200 * x + n) / (2 * n); };
        vector<int> d(avail + 1, -9999);
        d[0] = 0;
        auto add = [&](unsigned v) {
            auto next = d;
            for (unsigned j = 0; j <= avail; ++j) {
                next[j] = -9999;
                for (unsigned q = 0; q <= j; ++q)
                    next[j] = max(next[j], d[j - q] + int(round(v + q)));
            }
            d = next;
        };
        for (auto v : c)
            add(v);
        for (unsigned j = 0; j < avail; ++j)
            add(0);
        auto z = rounded_survey_shares(n, c);
        ck(z.published_sum == unsigned(d[avail]) && accumulate(z.counts.begin(), z.counts.end(), 0u) == n &&
           z.counts.size() >= c.size());
        unsigned score = 0;
        for (unsigned j = 0; j < z.counts.size(); ++j) {
            ck(j >= m || z.counts[j] >= c[j]);
            score += round(z.counts[j]);
        }
        ck(score == z.published_sum);
    }
    {
        unsigned R = 16, B = 13;
        vector<vector<int>> d(R + 1, vector<int>(B + 1, -999));
        d[0][0] = 0;
        for (unsigned x = 0; x <= R; ++x) {
            for (unsigned y = 0; y <= B; ++y)
                if (x || y) {
                    for (unsigned r = R + 1; r-- > x;) {
                        for (unsigned b = B + 1; b-- > y;)
                            d[r][b] = max(d[r][b], d[r - x][b - y] + 1);
                    }
                }
        }
        DistinctTwoResourceBundles z(R, B);
        for (unsigned r = 0; r <= R; ++r) {
            for (unsigned b = 0; b <= B; ++b)
                ck(z.max_groups(r, b) == unsigned(d[r][b]));
        }
    }
    for (unsigned it = 0; it < 510; ++it) {
        unsigned n = 1 + g() % 4, m = g() % 5, need = g() % 12;
        vector<vector<uint32_t>> a(n, vector<uint32_t>(m));
        for (auto &v : a)
            for (auto &x : v)
                x = g() % 7;
        auto go = [&](auto &&self, unsigned pos, unsigned left) -> bool {
            if (pos == m)
                return !left;
            for (unsigned q = 0; q <= left; ++q) {
                bool ok = true;
                for (auto const &v : a)
                    ok &= v[pos] >= q;
                if (ok && self(self, pos + 1, left - q))
                    return true;
            }
            return false;
        };
        auto z = common_ink_quota(a, need);
        ck(bool(z) == go(go, 0, need));
        if (z) {
            ck(z->size() == m && accumulate(z->begin(), z->end(), 0u) == need);
            for (auto const &v : a)
                for (unsigned j = 0; j < m; ++j)
                    ck((*z)[j] <= v[j]);
        }
    }
    for (unsigned it = 0; it < 1150; ++it) {
        unsigned n = g() % 19;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = (it % 10 == 0 ? UINT32_MAX : g() % 14);
        U best = 0;
        for (unsigned i = 0; i < n; ++i) {
            for (unsigned j = 0; j < i; ++j) {
                for (unsigned k = 0; k < j; ++k) {
                    U x = a[i], y = a[j], z = a[k];
                    best += x * y == z || x * z == y || z * y == x;
                }
            }
        }
        ck(multiplicative_index_triples(a) == best);
    }
    for (unsigned m = 1; m <= 4; ++m) {
        for (unsigned n = 1; n <= 7; ++n) {
            set<vector<unsigned>> parts;
            for (unsigned it = 0; it < 30; ++it) {
                vector<unsigned> z(m);
                for (unsigned i = 0; i < n; ++i)
                    ++z[g() % m];
                sort(z.begin(), z.end());
                parts.insert(z);
            }
            for (auto const &goal : parts) {
                map<vector<unsigned>, long double> memo;
                auto labelled = [&](auto &&self, vector<unsigned> a) -> long double {
                    if (accumulate(a.begin(), a.end(), 0u) == n) {
                        sort(a.begin(), a.end());
                        return a == goal ? 0 : INFINITY;
                    }
                    if (memo.contains(a))
                        return memo[a];
                    vector<long double> ch(m);
                    for (unsigned j = 0; j < m; ++j) {
                        ++a[j];
                        ch[j] = self(self, a);
                        --a[j];
                    }
                    long double v = INFINITY;
                    for (unsigned mask = 1; mask < (1u << m); ++mask) {
                        long double s = m;
                        for (unsigned j = 0; j < m; ++j)
                            if (mask >> j & 1)
                                s += ch[j];
                        v = min(v, s / popcount(mask));
                    }
                    memo[a] = v;
                    return v;
                };
                auto a = goal;
                a.erase(remove(a.begin(), a.end(), 0u), a.end());
                ck(abs(target_dice_group_rerolls(m, a) - labelled(labelled, vector<unsigned>(m))) < 1e-12L);
            }
        }
    }
    cout << tests << " independent and boundary checks passed\n";
}

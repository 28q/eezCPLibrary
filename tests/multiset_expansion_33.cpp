#include "daily/algorithm/GiftBoxOrUpgradeAllocation.hpp"
#include "daily/algorithm/SharedDiscountRetagProfit.hpp"
#include "daily/algorithm/BudgetPrefixRecordGifts.hpp"
#include "daily/algorithm/CommonAndPrivateRoundStock.hpp"
#include "daily/algorithm/BoostedExcludedMedianScore.hpp"
#include "daily/algorithm/MajorMinorStockQueue.hpp"
#include "daily/algorithm/RemovableCoverageProviders.hpp"
#include "daily/algorithm/AdaptiveWinnerStaysTournament.hpp"
#include "daily/algorithm/ReservedTeamPeerProbability.hpp"
#include "daily/algorithm/SeededTwoKindCloning.hpp"
#include "daily/algorithm/IncumbentStreakChampion.hpp"
#include "daily/algorithm/UnlabeledCircularGroupCounts.hpp"
#include <algorithm>
#include <array>
#include <bit>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <map>
#include <numeric>
#include <optional>
#include <queue>
#include <random>
#include <set>
#include <span>
#include <stdexcept>
#include <string>
#include <tuple>
#include <utility>
#include <vector>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
using W = uint32_t;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(412386);
static unsigned R(unsigned k) { return gen() % k; }
int main() {
    {

        for (int it = 0; it < 500; ++it) {
            unsigned n = R(7), m = R(5), b = R(17);
            vector<W> box(m);
            for (auto &x : box)
                x = R(5);
            vector<array<W, 3>> f(n);
            unsigned base = 0;
            for (auto &v : f) {
                v = {R(6), R(4), 0};
                v[2] = v[1] + R(6);
                base += v[1];
            }
            auto z = gift_box_or_upgrade_allocation(box, f, b);
            if (base > b) {
                ck(!z);
                continue;
            }
            unsigned best = 0;
            auto go = [&](auto &&self, unsigned i, unsigned mask, unsigned left, unsigned score) -> void {
                if (i == n) {
                    best = max(best, score);
                    return;
                }
                self(self, i + 1, mask, left, score);
                auto d = f[i][2] - f[i][1];
                if (d <= left)
                    self(self, i + 1, mask, left - d, score + 1);
                for (unsigned j = 0; j < m; ++j)
                    if (!(mask >> j & 1) && box[j] >= f[i][0])
                        self(self, i + 1, mask | (1u << j), left, score + 1);
            };
            go(go, 0, 0, b - base, 0);
            ck(z == best);
        }
    }
    {

        for (int it = 0; it < 700; ++it) {
            vector<W> p(R(15));
            for (auto &x : p)
                x = 1 + R(20);
            unsigned fee = R(20), div = 0;
            int64_t best = INT64_MIN;
            for (unsigned d = 2; d <= 24; ++d) {
                multiset<W> s(p.begin(), p.end());
                int64_t score = 0;
                for (auto x : p) {
                    auto k = (x + d - 1) / d;
                    score += k;
                    auto f = s.find(k);
                    if (f == s.end())
                        score -= fee;
                    else
                        s.erase(f);
                }
                if (score > best) {
                    best = score;
                    div = d;
                }
            }
            ck(shared_discount_retag_profit(p, fee) == make_pair(best, div));
        }
    }
    {

        for (int t = 0; t < 700; ++t) {
            vector<W> a(R(8));
            for (auto &x : a)
                x = R(7);
            unsigned b = R(8), best = 0;
            auto f = [&](auto &&self, unsigned i, unsigned rem, unsigned peak, unsigned s) -> void {
                if (i == a.size()) {
                    best = max(best, s);
                    return;
                }
                for (unsigned j = 0; j <= min(rem, a[i]); ++j)
                    self(self, i + 1, rem - j, max(peak, j), s + max(peak, j));
            };
            f(f, 0, b, 0, 0);
            ck(budget_prefix_record_gifts(a, b) == best);
        }
    }
    {

        for (int t = 0; t < 260; ++t) {
            unsigned n = 1 + R(6), pool = R(4);
            vector<W> a(n);
            for (auto &x : a)
                x = R(3);
            vector<unsigned> p(n);
            iota(p.begin(), p.end(), 0u);
            unsigned total = accumulate(a.begin(), a.end(), pool), cnt = 0;
            do {
                auto v = a;
                auto rec = [&](auto &&f, unsigned i, unsigned h) -> bool {
                    if (i == total)
                        return true;
                    auto j = p[i % n];
                    if (v[j]) {
                        --v[j];
                        bool win = f(f, i + 1, h);
                        ++v[j];
                        if (win)
                            return true;
                    }
                    return h && f(f, i + 1, h - 1);
                };
                cnt += rec(rec, 0, pool);
            } while (next_permutation(p.begin(), p.end()));
            unsigned m = 1 + R(160);
            ck(common_and_private_round_stock(pool, a, m) == cnt % m);
        }
    }
    {

        for (int t = 0; t < 450; ++t) {
            unsigned n = 2 + R(6), k = R(6);
            vector<W> a(n);
            vector<unsigned> f(n);
            for (auto &x : a)
                x = R(8);
            for (auto &x : f)
                x = R(2);
            auto b = a;
            U best = 0;
            auto rec = [&](auto &&go, unsigned i, unsigned left) -> void {
                if (i == n) {
                    for (unsigned j = 0; j < n; ++j) {
                        auto v = b;
                        v.erase(v.begin() + j);
                        sort(v.begin(), v.end());
                        best = max(best, U(b[j]) + v[(v.size() - 1) / 2]);
                    }
                    return;
                }
                for (unsigned z = 0; z <= (f[i] ? left : 0); ++z) {
                    b[i] = a[i] + z;
                    go(go, i + 1, left - z);
                }
                b[i] = a[i];
            };
            rec(rec, 0, k);
            ck(boosted_excluded_median_score(a, f, k) == best);
        }
    }
    {

        for (unsigned a = 0; a < 7; ++a)
            for (unsigned b = 0; b < 7; ++b)
                for (unsigned m = 0; m < 7; ++m)
                    for (unsigned s = 0; s < 7; ++s) {
                        auto rec = [&](auto &&f, unsigned x, unsigned y, unsigned h, unsigned l) -> bool {
                            if (!h && !l)
                                return true;
                            bool ok = false;
                            if (h) {
                                if (x > y)
                                    ok = f(f, x - 1, y, h - 1, l);
                                else if (y)
                                    ok = f(f, x, y - 1, h - 1, l);
                            }
                            if (l && !ok) {
                                if (x > y) {
                                    if (y)
                                        ok = f(f, x, y - 1, h, l - 1);
                                } else if (x)
                                    ok = f(f, x - 1, y, h, l - 1);
                            }
                            return ok;
                        };
                        ck(major_minor_stock_queue(a, b, m, s) == rec(rec, a, b, m, s));
                    }
    }
    {

        for (int t = 0; t < 750; ++t) {
            unsigned m = R(7), n = R(9);
            vector<unsigned> r(m);
            for (auto &x : r)
                x = R(4);
            vector<vector<size_t>> p(n);
            for (auto &v : p)
                for (unsigned k = m ? R(8) : 0; k; --k)
                    v.push_back(R(m));
            vector<size_t> ans;
            for (unsigned skip = 0; skip < n; ++skip) {
                bool ok = true;
                for (unsigned j = 0; j < m; ++j) {
                    unsigned h = 0;
                    for (unsigned i = 0; i < n; ++i)
                        if (i != skip)
                            h += find(p[i].begin(), p[i].end(), j) != p[i].end();
                    ok = ok && (h >= r[j]);
                }
                if (ok)
                    ans.push_back(skip);
            }
            ck(removable_coverage_providers(r, p) == ans);
        }
    }
    {

        for (int t = 0; t < 100; ++t) {
            unsigned n = 1 + R(5), goal = R(n);
            vector<vector<double>> p(n, vector<double>(n));
            for (unsigned i = 0; i < n; ++i)
                for (unsigned j = 0; j < i; ++j) {
                    p[i][j] = R(6) / 5.;
                    p[j][i] = 1 - p[i][j];
                }
            vector<unsigned> a(n);
            iota(a.begin(), a.end(), 0u);
            auto f = [&](auto &&self, unsigned who, vector<unsigned> pending) -> long double {
                if (pending.empty())
                    return who == goal;
                long double best = 0;
                for (unsigned j = 0; j < pending.size(); ++j) {
                    auto b = pending;
                    auto v = b[j];
                    b.erase(b.begin() + j);
                    best = max(best, p[who][v] * self(self, who, b) + p[v][who] * self(self, v, b));
                }
                return best;
            };
            long double best = 0;
            for (unsigned i = 0; i < n; ++i) {
                auto b = a;
                b.erase(b.begin() + i);
                best = max(best, f(f, i, b));
            }
            ck(fabs(adaptive_winner_stays_tournament(p, goal) - best) < 1e-12L);
        }
    }
    {

        for (int t = 0; t < 600; ++t) {
            unsigned m = 1 + R(4), h = R(m);
            vector<W> g(m);
            for (auto &x : g)
                x = R(4);
            ++g[h];
            unsigned pop = accumulate(g.begin(), g.end(), 0u), k = 1 + R(pop + 2);
            auto z = reserved_team_peer_probability(g, h, k);
            if (k > pop) {
                ck(!z);
                continue;
            }
            unsigned ways = 0, win = 0;
            for (unsigned mask = 0; mask < 1u << (pop - 1); ++mask)
                if (unsigned(popcount(mask)) == k - 1) {
                    ++ways;
                    win += (mask & ((1u << (g[h] - 1)) - 1)) != 0;
                }
            ck(z && fabs(*z - static_cast<long double>(win) / ways) < 1e-13L);
        }
    }
    {

        set<pair<unsigned, unsigned>> s{{1, 0}};
        for (unsigned i = 1; i <= 18; ++i)
            for (unsigned j = 0; j <= 20; ++j)
                if (s.count({i, j})) {
                    s.emplace(i + 1, j + 1);
                    if (j)
                        s.emplace(i, j + 2);
                }
        for (unsigned i = 0; i <= 18; ++i)
            for (unsigned j = 0; j <= 20; ++j) {
                auto z = seeded_two_kind_cloning(i, j);
                ck(bool(z) == bool(s.count({i, j})));
                if (z)
                    ck(z->first + 1 == i && z->first + 2 * z->second == j);
            }
    }
    {

        for (int t = 0; t < 900; ++t) {
            unsigned n = 2 + R(10), k = 1 + R(22);
            vector<int64_t> a(n);
            deque<unsigned> q;
            for (unsigned i = 0; i < n; ++i) {
                a[i] = R(7);
                q.push_back(i);
            }
            unsigned run = 0, last = n, round = 0;
            while (run < k) {
                auto x = q.front();
                q.pop_front();
                auto y = q.front();
                q.pop_front();
                if (a[y] > a[x])
                    swap(x, y);
                q.push_back(y);
                q.push_front(x);
                run = last == x ? run + 1 : 1;
                last = x;
                ++round;
            }
            auto z = incumbent_streak_champion(a, k);
            ck(z.first == last && z.second == round);
        }
    }
    {

        for (unsigned n = 0; n <= 8; ++n) {
            map<vector<unsigned>, U> h;
            vector<unsigned> p(n);
            iota(p.begin(), p.end(), 0u);
            do {
                vector<bool> seen(n);
                vector<unsigned> s;
                for (unsigned i = 0; i < n; ++i)
                    if (!seen[i]) {
                        unsigned k = 0, j = i;
                        do {
                            ++k;
                            seen[j] = 1;
                            j = p[j];
                        } while (j != i);
                        s.push_back(k);
                    }
                sort(s.begin(), s.end());
                ++h[s];
            } while (next_permutation(p.begin(), p.end()));
            for (const auto &[s, c] : h) {
                ck(unlabeled_circular_group_counts(s) == c);
                for (unsigned m = 1; m < 18; ++m)
                    ck(unlabeled_circular_group_counts(s, m) == c % m);
            }
        }
    }
    cout << checks << " independent checks passed\n";
}

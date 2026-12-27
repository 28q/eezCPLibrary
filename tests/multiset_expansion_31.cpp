#include "daily/algorithm/ReviewLimitedStorePrice.hpp"
#include "daily/algorithm/AdversarialFreeItemResale.hpp"
#include "daily/algorithm/GreedyJewelStallPrices.hpp"
#include "daily/algorithm/ReleasedTaskAttendance.hpp"
#include "daily/algorithm/BudgetRoundRobinPlacement.hpp"
#include "daily/algorithm/CaptainBoostedTeams.hpp"
#include "daily/algorithm/ThreePowerWeightDivisions.hpp"
#include "daily/algorithm/FirstExcessBanknoteAmount.hpp"
#include "daily/algorithm/SparseForbiddenCourseMenu.hpp"
#include "daily/algorithm/ThreeColorSquaredDispersion.hpp"
#include "daily/algorithm/StreamingCompleteKits.hpp"
#include "daily/algorithm/GeometricThematicContests.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <random>
#include <set>
using namespace std;
using namespace eez::daily;
using U = uint64_t;
static U checks;
static void ck(bool x) {
    ++checks;
    assert(x);
}
static mt19937 gen(3601315);
static unsigned R(unsigned m) { return gen() % m; }
int main() {
    for (unsigned it = 0; it < 300; ++it) {
        unsigned n = R(12), k = R(12);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = R(12);
            y = x + R(12);
        }
        U best = 0;
        for (unsigned p = 0; p <= 25; ++p) {
            unsigned c = 0, d = 0;
            for (auto [x, y] : a) {
                c += p <= y;
                d += p > x && p <= y;
            }
            if (d <= k)
                best = max(best, U(c) * p);
        }
        auto z = review_limited_store_price(a, k);
        unsigned c = 0, d = 0;
        for (auto [x, y] : a) {
            c += z.price <= y;
            d += z.price > x && z.price <= y;
        }
        ck(z.revenue == best && d <= k && c == z.customers && d == z.bad && U(z.price) * c == best);
    }
    for (unsigned it = 0; it < 230; ++it) {
        unsigned n = R(9), k = R(n + 2);
        vector<pair<uint32_t, uint32_t>> a(n);
        for (auto &[x, y] : a) {
            x = R(10);
            y = R(13);
        }
        int best = 0;
        for (unsigned m = 0; m < (1u << n); ++m) {
            int cost = 0, worst = 9999;
            for (unsigned i = 0; i < n; ++i)
                if (m >> i & 1)
                    cost += a[i].first;
            for (unsigned f = m;; f = (f - 1) & m) {
                if (unsigned(popcount(f)) == min(k, unsigned(popcount(m)))) {
                    int gain = -cost;
                    for (unsigned i = 0; i < n; ++i)
                        if ((m >> i & 1) && !(f >> i & 1))
                            gain += a[i].second;
                    worst = min(worst, gain);
                }
                if (!f)
                    break;
            }
            best = max(best, worst);
        }
        auto z = adversarial_free_item_resale(a, k);
        ck(z.profit == best);
        set<size_t> b(z.bought.begin(), z.bought.end()), f(z.free.begin(), z.free.end());
        int actual = 0;
        ck(f.size() == min<size_t>(b.size(), k));
        for (auto i : f)
            ck(b.count(i));
        for (auto i : b) {
            actual -= a[i].first;
            if (!f.count(i))
                actual += a[i].second;
        }
        ck(actual == best);
    }
    for (unsigned n = 0; n <= 32; ++n) {
        vector<set<unsigned>> dp(n + 1);
        dp[0].insert(0);
        for (unsigned x = 1; x <= n; ++x) {
            dp[x].insert(0);
            for (unsigned p = 1; p <= x; ++p)
                for (auto k : dp[x % p])
                    dp[x].insert(x / p + k);
        }
        for (unsigned k = 0; k <= n + 2; ++k) {
            auto z = greedy_jewel_stall_prices(n, k);
            ck(bool(z) == bool(dp[n].count(k)));
            if (z) {
                U rest = n, used = 0;
                for (auto x : *z) {
                    ck(x > 0);
                    used += rest / x;
                    rest %= x;
                }
                ck(used == k && z->size() <= 2);
            }
        }
    }
    for (unsigned it = 0; it < 250; ++it) {
        unsigned n = R(11), period = 1 + R(5), slots = R(4), l = R(5), t = R(8), goal = R(60);
        optional<unsigned> best;
        for (unsigned mask = 0; mask < (1u << n); ++mask) {
            unsigned released = 0, v = 0;
            for (unsigned d = 0; d < n; ++d) {
                released += d % period == 0;
                if (mask >> d & 1) {
                    unsigned done = min(released, slots);
                    released -= done;
                    v += l + done * t;
                }
            }
            if (v >= goal && (!best || unsigned(popcount(mask)) < *best))
                best = popcount(mask);
        }
        ck(released_task_attendance(n, goal, l, t, period, slots) == best);
    }
    for (unsigned it = 0; it < 320; ++it) {
        unsigned n = R(11), p = R(25);
        vector<uint32_t> c(n);
        for (auto &x : c)
            x = R(13);
        auto eval = [&](unsigned m) {
            unsigned cost = 0, rank = 1, w = popcount(m);
            for (unsigned i = 0; i < n; ++i) {
                bool beat = m >> i & 1;
                if (beat)
                    cost += c[i];
                rank += i + !beat > w;
            }
            return cost <= p ? rank : n + 2;
        };
        unsigned best = n + 2;
        for (unsigned m = 0; m < (1u << n); ++m)
            best = min(best, eval(m));
        auto z = budget_round_robin_placement(c, p);
        unsigned m = 0;
        for (auto i : z.victories) {
            ck(i < n && !(m >> i & 1));
            m |= 1u << i;
        }
        ck(z.rank == best && eval(m) == best);
    }
    for (unsigned it = 0; it < 140; ++it) {
        unsigned n = R(10), threshold = R(30);
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = R(13);
        vector<unsigned> d(1u << n);
        for (unsigned m = 1; m < d.size(); ++m)
            for (unsigned s = m; s; s = (s - 1) & m) {
                unsigned mx = 0;
                for (unsigned i = 0; i < n; ++i)
                    if (s >> i & 1)
                        mx = max(mx, a[i]);
                d[m] = max(d[m], d[m ^ s] + (mx * popcount(s) > threshold));
            }
        auto z = captain_boosted_teams(a, threshold);
        unsigned used = 0;
        ck(z.size() == d.back());
        for (auto &v : z) {
            ck(!v.empty() && U(a[v[0]]) * v.size() > threshold);
            for (auto i : v) {
                ck(i < n && !(used >> i & 1) && a[v[0]] >= a[i]);
                used |= 1u << i;
            }
        }
    }
    for (unsigned it = 0; it < 400; ++it) {
        unsigned n = R(16);
        vector<int32_t> a(n);
        for (auto &x : a)
            x = R(8);
        unsigned best = 999;
        for (int l = -1; l <= 8; ++l)
            for (int r = l; r <= 8; ++r) {
                array<unsigned, 3> count{};
                for (auto x : a)
                    ++count[(x > l) + (x > r)];
                unsigned add = 0;
                for (auto c : count) {
                    unsigned t = 1;
                    while (t < c)
                        t *= 2;
                    add += t - c;
                }
                best = min(best, add);
            }
        auto z = three_power_weight_divisions(a);
        ck(z.added == best && accumulate(z.initial.begin(), z.initial.end(), 0u) == n &&
           accumulate(z.padding.begin(), z.padding.end(), 0u) == best);
        for (unsigned j = 0; j < 3; ++j)
            ck(has_single_bit(z.initial[j] + z.padding[j]));
    }
    for (unsigned it = 0; it < 160; ++it) {
        unsigned n = 1 + R(5), k = R(15);
        vector<U> a(n, 1);
        for (unsigned i = 1; i < n; ++i)
            a[i] = a[i - 1] * (2 + R(3));
        vector<unsigned> d(1);
        unsigned x = 0;
        do {
            ++x;
            unsigned v = x;
            for (auto c : a)
                if (c <= x)
                    v = min(v, d[x - c] + 1);
            d.push_back(v);
        } while (d[x] <= k);
        auto z = first_excess_banknote_amount(a, k);
        ck(z.amount == x && accumulate(z.counts.begin(), z.counts.end(), U{}) == k + 1);
        U sum = 0;
        for (unsigned i = 0; i < n; ++i)
            sum += z.counts[i] * a[i];
        ck(sum == x);
    }
    for (unsigned it = 0; it < 240; ++it) {
        unsigned l = R(6);
        vector<vector<uint32_t>> p(l);
        vector<vector<pair<size_t, size_t>>> f(l ? l - 1 : 0);
        for (auto &v : p) {
            v.resize(R(5));
            for (auto &x : v)
                x = R(14);
        }
        for (unsigned h = 1; h < l; ++h)
            for (unsigned i = 0; i < p[h - 1].size(); ++i)
                for (unsigned j = 0; j < p[h].size(); ++j)
                    if (R(3) == 0)
                        f[h - 1].emplace_back(i, j);
        optional<U> best;
        auto dfs = [&](auto &&self, unsigned t, size_t last, U spent) -> void {
            if (t == l) {
                if (!best || spent < *best)
                    best = spent;
                return;
            }
            for (size_t i = 0; i < p[t].size(); ++i)
                if (!t || find(f[t - 1].begin(), f[t - 1].end(), pair{last, i}) == f[t - 1].end())
                    self(self, t + 1, i, spent + p[t][i]);
        };
        dfs(dfs, 0, 0, 0);
        auto z = sparse_forbidden_course_menu(p, f);
        ck(bool(z) == bool(best));
        if (z) {
            U sum = 0;
            for (unsigned t = 0; t < l; ++t) {
                auto i = z->dishes[t];
                sum += p[t].at(i);
                if (t)
                    ck(find(f[t - 1].begin(), f[t - 1].end(), pair{z->dishes[t - 1], i}) == f[t - 1].end());
            }
            ck(sum == *best && z->cost == *best);
        }
    }
    for (unsigned it = 0; it < 300; ++it) {
        array<vector<int32_t>, 3> g;
        for (auto &v : g) {
            v.resize(R(7));
            for (auto &x : v)
                x = int(R(35)) - 17;
        }
        auto score = [](int64_t a, int64_t b, int64_t c) {
            return U((a - b) * (a - b) + (b - c) * (b - c) + (c - a) * (c - a));
        };
        optional<U> best;
        for (auto a : g[0])
            for (auto b : g[1])
                for (auto c : g[2]) {
                    auto v = score(a, b, c);
                    if (!best || v < *best)
                        best = v;
                }
        auto z = three_color_squared_dispersion(g);
        ck(bool(z) == bool(best));
        if (z) {
            auto [i, j, k] = z->chosen;
            ck(z->score == *best && score(g[0].at(i), g[1].at(j), g[2].at(k)) == *best);
        }
    }
    for (unsigned it = 0; it < 350; ++it) {
        unsigned c = 1 + R(8), n = R(70);
        vector<uint32_t> req(c), f(c);
        for (auto &x : req)
            x = 1 + R(5);
        vector<size_t> a(n);
        for (auto &x : a)
            x = R(c);
        auto z = streaming_complete_kits(req, a);
        unsigned done = 0;
        for (unsigned i = 0; i < n; ++i) {
            ++f[a[i]];
            bool ok = true;
            for (unsigned j = 0; j < c; ++j)
                ok &= f[j] >= req[j];
            if (ok) {
                ++done;
                for (unsigned j = 0; j < c; ++j)
                    f[j] -= req[j];
            }
            ck(z[i] == done);
        }
    }
    for (unsigned it = 0; it < 190; ++it) {
        unsigned n = R(7), ratio = 2 + R(3), best = 0;
        vector<uint32_t> a(n);
        for (auto &x : a)
            x = R(19);
        auto rec = [&](auto &&self, unsigned m, unsigned need, unsigned sum) -> void {
            best = max(best, sum);
            for (unsigned i = 0; i < n; ++i)
                if (!(m >> i & 1) && a[i] >= need)
                    self(self, m | (1u << i), need * ratio, sum + need);
        };
        for (unsigned s = 1; s <= 18; ++s)
            rec(rec, 0, s, 0);
        auto z = geometric_thematic_contests(a, ratio);
        ck(z.total == best);
        unsigned used = 0, last = 0, total = 0;
        for (auto [i, k] : z.days) {
            ck(i < n && !(used >> i & 1) && k && k <= a[i] && (!last || k == last * ratio));
            last = k;
            total += k;
            used |= 1u << i;
        }
        ck(total == best);
    }
    cout << checks << " independent checks passed\n";
}

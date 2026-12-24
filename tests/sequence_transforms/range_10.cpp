#include "daily/algorithm/EveryWindowThresholdRaises.hpp"
#include "daily/algorithm/PaintExactNeighborhoodCount.hpp"
#include "daily/algorithm/TwoRoadCheckpointCollection.hpp"
#include "daily/algorithm/EarliestCalendarMarking.hpp"
#include "daily/algorithm/IllegalCarRemovalCosts.hpp"
#include "daily/algorithm/OrderedCooldownWaits.hpp"
#include "daily/algorithm/OrderedMonotonePairSplit.hpp"
#include "daily/algorithm/IndivisibleRightBulkPush.hpp"
#include "daily/algorithm/AsymmetricSlopeLowering.hpp"
#include "daily/algorithm/ParallelModuloIncrementSorting.hpp"
#include <bit>
#include <cassert>
#include <iostream>
#include <map>
#include <queue>
#include <set>
using V = std::vector<int>;
using namespace eez::daily;
auto words(int n, int k) {
    std::vector<V> a(1);
    for (int i = 0; i < n; ++i) {
        std::vector<V> b;
        for (auto &x : a) {
            for (int y = 0; y < k; ++y) {
                auto z = x;
                z.push_back(y);
                b.push_back(z);
            }
        }
        a.swap(b);
    }
    return a;
}
int main() {
    int cases = 0;
    for (int n = 0; n <= 6; ++n)
        for (auto &p : words(n, 3)) {
            for (int w = 1; w <= n + 1; ++w) {
                int best = 999;
                for (int m = 0; m < (1 << n); ++m) {
                    auto y = p;
                    int c = 0;
                    for (int i = 0; i < n; ++i)
                        if (m >> i & 1) {
                            c += 2 - p[i];
                            y[i] = 2;
                        }
                    bool ok = true;
                    for (int i = 0; i + w <= n; ++i)
                        if (*std::max_element(y.begin() + i, y.begin() + i + w) < 2)
                            ok = false;
                    if (ok)
                        best = std::min(best, c);
                }
                auto s = every_window_threshold_raises(p, w, 2);
                assert(s && int(s->units) == best);
                auto y = p;
                int cost = 0;
                for (auto i : s->raised) {
                    assert(y[i] < 2);
                    cost += 2 - y[i];
                    y[i] = 2;
                }
                assert(cost == best);
                for (int i = 0; i + w <= n; ++i) {
                    assert(*std::max_element(y.begin() + i, y.begin() + i + w) >= 2);
                }
                ++cases;
            }
        }
    for (int n = 0; n <= 5; ++n)
        for (auto p : words(n, 3)) {
            for (int &x : p)
                --x;
            V c(2 * n);
            for (int i = 0; i < 2 * n; ++i)
                c[i] = (i * 5 + 3) % 7;
            for (int g = 0; g <= n; ++g) {
                int best = 999;
                for (auto &y : words(n, 2)) {
                    int val = 0, runs = 0;
                    bool ok = true;
                    for (int i = 0; i < n; ++i) {
                        if (p[i] >= 0 && y[i] != p[i]) {
                            ok = false;
                        }
                        if (p[i] < 0)
                            val += c[2 * i + y[i]];
                        runs += !i || y[i] != y[i - 1];
                    }
                    if (ok && runs == g)
                        best = std::min(best, val);
                }
                auto s = paint_exact_neighborhood_count(p, 2, g, c);
                assert((s ? int(s->cost) : 999) == best);
                if (s) {
                    int val = 0, runs = 0;
                    for (int i = 0; i < n; ++i) {
                        if (p[i] >= 0)
                            assert(s->colors[i] == p[i]);
                        else
                            val += c[2 * i + s->colors[i]];
                        runs += !i || s->colors[i] != s->colors[i - 1];
                    }
                    assert(runs == g && val == best);
                }
                ++cases;
            }
        }
    for (int m = 0; m < 128; ++m)
        for (int k = 0; k < 128; ++k) {
            V roads[2];
            for (int i = 0; i < 7; ++i) {
                if (m >> i & 1)
                    roads[0].push_back(i - 3);
                if (k >> i & 1)
                    roads[1].push_back(i - 3);
            }
            auto dfs = [&](auto &&self, int lane, int pos) -> int {
                if (pos == int(roads[lane].size()))
                    return 0;
                const int v = roads[lane][pos];
                auto it = std::find(roads[1 - lane].begin(), roads[1 - lane].end(), v);
                int best = self(self, lane, pos + 1);
                if (it != roads[1 - lane].end())
                    best =
                        std::max(best, self(self, 1 - lane, int(it - roads[1 - lane].begin()) + 1));
                return v + best;
            };
            int opt = std::max(dfs(dfs, 0, 0), dfs(dfs, 1, 0));
            auto a = two_road_checkpoint_collection(roads[0], roads[1]);
            assert(a && a->gain == opt);
            int val = 0;
            for (auto [lane, l, r] : a->runs)
                for (auto i = l; i < r; ++i)
                    val += roads[lane][i];
            assert(val == opt);
            ++cases;
        }
    for (int n = 0; n <= 3; ++n)
        for (auto &p : words(n, 2))
            for (auto d : words(5, n + 1)) {
                for (int &x : d) {
                    --x;
                }
                std::set<std::pair<V, int>> states{{p, 0}};
                int best = n ? 99 : 0;
                for (int t = 0; t < int(d.size()); ++t) {
                    auto next = states;
                    for (auto [v, m] : states) {
                        for (int i = 0; i < n; ++i)
                            if (v[i]) {
                                --v[i];
                                next.emplace(v, m);
                                ++v[i];
                            }
                        if (d[t] >= 0 && v[d[t]] == 0)
                            next.emplace(v, m | (1 << d[t]));
                    }
                    states.swap(next);
                    for (auto &[v, m] : states)
                        if (m == (1 << n) - 1)
                            best = std::min(best, t + 1);
                }
                auto a = earliest_calendar_marking(p, d);
                assert((a ? int(a->size()) : 99) == best);
                if (a) {
                    V v = p;
                    int mask = 0;
                    for (int t = 0; t < int(a->size()); ++t) {
                        auto [i, mark] = (*a)[t];
                        if (i < 0)
                            continue;
                        if (mark) {
                            assert(d[t] == i && !v[i] && !(mask >> i & 1));
                            mask |= 1 << i;
                        } else {
                            assert(v[i] > 0);
                            --v[i];
                        }
                    }
                    assert(mask == (1 << n) - 1);
                }
                ++cases;
            }
    for (int n = 0; n <= 7; ++n)
        for (auto &a : words(n, 2))
            for (int l = 0; l < 4; ++l)
                for (int r = 0; r < 4; ++r) {
                    V inner(n);
                    for (int i = 0; i < n; ++i)
                        inner[i] = (3 * i + n) % 5;
                    V dp(1 << n, 9999);
                    dp.back() = 0;
                    int opt = 9999;
                    for (int m = (1 << n) - 1; m >= 0; --m) {
                        int low = n, high = -1;
                        bool clear = true;
                        for (int i = 0; i < n; ++i)
                            if (m >> i & 1) {
                                low = std::min(low, i);
                                high = i;
                                if (a[i]) {
                                    clear = false;
                                    dp[m ^ (1 << i)] = std::min(dp[m ^ (1 << i)], dp[m] + inner[i]);
                                }
                            }
                        if (clear)
                            opt = std::min(opt, dp[m]);
                        if (high >= 0) {
                            dp[m ^ (1 << low)] = std::min(dp[m ^ (1 << low)], dp[m] + l);
                            dp[m ^ (1 << high)] = std::min(dp[m ^ (1 << high)], dp[m] + r);
                        }
                    }
                    auto s = illegal_car_removal_costs(a, l, r, inner);
                    assert(s && s->cost == opt);
                    int paid = 0;
                    V live(n, 1);
                    for (auto i : s->inside) {
                        assert(a[i] && live[i]);
                        live[i] = 0;
                        paid += inner[i];
                    }
                    for (int i = 0; i < n; ++i)
                        if (live[i]) {
                            if (std::size_t(i) < s->prefix)
                                paid += l;
                            else if (std::size_t(n - i) <= s->suffix)
                                paid += r;
                            else
                                assert(!a[i]);
                        }
                    assert(paid == opt);
                    ++cases;
                }
    for (int n = 0; n <= 6; ++n)
        for (auto &p : words(n, 2)) {
            V release(n), cool(n);
            for (int i = 0; i < n; ++i) {
                release[i] = (i + 1) % 4;
                cool[i] = (i + 2) % 4;
            }
            auto s = ordered_cooldown_waits(p, release, cool);
            assert(s);
            std::map<std::pair<int, V>, int> memo;
            auto opt = [&](auto &&self, int t, V &planned) -> int {
                int i = int(planned.size());
                if (i == n)
                    return t;
                int best = 100;
                for (int x = t; x <= t + 5; ++x) {
                    bool ok = x >= release[i];
                    for (int j = i - 1; j >= 0; --j)
                        if (p[i] == p[j]) {
                            ok = ok && x >= planned[j] + 1 + cool[j];
                            break;
                        }
                    if (ok) {
                        planned.push_back(x);
                        best = std::min(best, self(self, x + 1, planned));
                        planned.pop_back();
                    }
                }
                return best;
            };
            V plan;
            assert(s->finish == opt(opt, 0, plan));
            ++cases;
        }
    for (int n = 0; n <= 5; ++n)
        for (auto &p : words(n, 3))
            for (int mode = 0; mode < 2; ++mode) {
                V a(n), b = p;
                for (int j = 0; j < n; ++j)
                    if (mode && j % 2) {
                        a[j] = p[j] / 2;
                        b[j] = p[j] / 2;
                    }
                int count = 0;
                for (auto &x : words(n, 3)) {
                    bool ok = true;
                    for (int i = 0; i < n; ++i) {
                        if (x[i] < a[i] || x[i] > b[i])
                            ok = false;
                        if (i && (x[i] < x[i - 1] || p[i] - x[i] > p[i - 1] - x[i - 1]))
                            ok = false;
                    }
                    count += ok;
                }
                for (unsigned mod : {1u, 3u, 4u, UINT32_MAX}) {
                    auto s = ordered_monotone_pair_split(p, a, b, mod);
                    assert(bool(s) == (count != 0));
                    if (s) {
                        assert(s->count == unsigned(count) % mod &&
                               std::is_sorted(s->increasing.begin(), s->increasing.end()) &&
                               std::is_sorted(s->decreasing.rbegin(), s->decreasing.rend()));
                        for (int i = 0; i < n; ++i)
                            assert(s->increasing[i] + s->decreasing[i] == p[i]);
                    }
                    ++cases;
                }
            }
    for (int n = 0; n <= 5; ++n) {
        auto all = words(n, 3);
        for (auto &p : all) {
            std::map<V, int> d;
            d[p] = 0;
            std::queue<V> q;
            q.push(p);
            while (!q.empty()) {
                auto v = q.front();
                q.pop();
                for (int i = 0; i + 1 < n; ++i)
                    if (v[i]) {
                        auto y = v;
                        y[i + 1] += y[i];
                        y[i] = 0;
                        if (d.try_emplace(y, d[v] + 1).second)
                            q.push(y);
                    }
            }
            V up(std::max(0, n - 1)), down(up.size());
            for (int j = 0; j + 1 < n; ++j) {
                up[j] = (p[j] + j) % 2;
                down[j] = (p[j + 1] + j) % 2;
            }
            int best = 999;
            for (auto &y : all) {
                auto s = indivisible_right_bulk_push(p, y);
                auto it = d.find(y);
                assert(bool(s) == (it != d.end()));
                if (s) {
                    assert(int(s->moves) == it->second);
                    auto v = p;
                    int t = 0;
                    for (auto [l, r] : s->sweeps)
                        for (auto j = l; j < r; ++j) {
                            v[j + 1] += v[j];
                            v[j] = 0;
                            ++t;
                        }
                    assert(v == y && t == it->second);
                }
                int cost = 0;
                bool ok = true;
                for (int i = 0; i < n; ++i) {
                    cost += p[i] - y[i];
                    ok = ok && y[i] <= p[i];
                    if (i)
                        ok = ok && y[i] - y[i - 1] <= up[i - 1] && y[i - 1] - y[i] <= down[i - 1];
                }
                if (ok)
                    best = std::min(best, cost);
                ++cases;
            }
            auto v = asymmetric_slope_lowering(p, up, down);
            assert(v && int(v->moves) == best);
            ++cases;
        }
    }
    for (int mod = 1; mod <= 4; ++mod)
        for (int n = 0; n <= 5; ++n) {
            auto all = words(n, mod);
            for (auto &p : all) {
                int best = mod;
                for (auto &y : all)
                    if (std::is_sorted(y.begin(), y.end())) {
                        int k = 0;
                        for (int i = 0; i < n; ++i)
                            k = std::max(k, (y[i] - p[i] + mod) % mod);
                        best = std::min(best, k);
                    }
                auto s = parallel_modulo_increment_sorting(p, mod);
                assert(s && s->rounds == best &&
                       std::is_sorted(s->result.begin(), s->result.end()));
                for (int i = 0; i < n; ++i) {
                    assert((p[i] + s->uses[i]) % mod == s->result[i] && s->uses[i] <= best);
                }
                ++cases;
            }
        }
    std::cout << "range 10: " << cases << " independent comparisons passed\n";
}

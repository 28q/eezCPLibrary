#include "../../daily/algorithm/TubePairUnload.hpp"
#include "../../daily/algorithm/ColorPourPuzzle.hpp"
#include "../../daily/algorithm/GraphOneRoundSwaps.hpp"
#include "../../daily/algorithm/LampToggleWalk.hpp"
#include "../../daily/algorithm/FloodSeedCompletion.hpp"
#include "../../daily/algorithm/IntervalWaypointLeaps.hpp"
#include "../../daily/algorithm/EndStonePacking.hpp"
#include "../../daily/algorithm/SameLabelTransit.hpp"
#include "../../daily/algorithm/SignalSecondArrival.hpp"
#include "../../daily/algorithm/LatestPassengerBoarding.hpp"
#include <iostream>
#include <set>
#include <map>
#include <queue>
#include <numeric>
#include <cstdlib>
#include <random>
#include <bit>
#include <functional>
using namespace std;
using namespace eez::daily;
using V = vector<int>;
using G = vector<V>;
using E = pair<int, int>;
using I = int64_t;
using U = uint64_t;
long long checks = 0;
void ok(bool x) {
    ++checks;
    if (!x) {
        cerr << "failure at " << checks << "\n";
        abort();
    }
}

bool tubeoracle(G a) {
    bool empty = true;
    for (int i = 0; i < int(a.size()); i++)
        if (!a[i].empty()) {
            empty = false;
            for (int j = 0; j < i; j++)
                if (!a[j].empty() && a[i][0] == a[j][0]) {
                    G b = a;
                    b[i].erase(b[i].begin());
                    b[j].erase(b[j].begin());
                    if (tubeoracle(b))
                        return true;
                }
        }
    return empty;
}
G pour(G t, int i, int j, int cap) {
    if (i == j || t[i].empty() || int(t[j].size()) == cap ||
        (!t[j].empty() && t[i].back() != t[j].back()))
        return t;
    int c = t[i].back(), num = 0;
    for (auto k = t[i].rbegin(); k != t[i].rend() && *k == c; ++k)
        ++num;
    num = min(num, cap - int(t[j].size()));
    t[i].resize(t[i].size() - num);
    t[j].insert(t[j].end(), num, c);
    return t;
}
void tubes() {
    V c{0, 0, 1, 1, 2, 2};
    do {
        for (int a = 0; a <= 6; a++)
            for (int b = a; b <= 6; b++) {
                G p{V(c.begin(), c.begin() + a), V(c.begin() + a, c.begin() + b),
                    V(c.begin() + b, c.end())};
                auto out = tube_pair_unload(p, 3);
                ok(bool(out) == tubeoracle(p));
                if (out) {
                    for (auto [x, y] : *out) {
                        ok(x != y && !p[x].empty() && !p[y].empty() && p[x][0] == p[y][0]);
                        p[x].erase(p[x].begin());
                        p[y].erase(p[y].begin());
                    }
                    ok(p == G(3));
                }
            }
    } while (next_permutation(c.begin(), c.end()));
    set<G> states;
    V e{0, 0, 1, 1};
    do {
        for (int a = 0; a <= 2; ++a)
            for (int b = a; b <= 4 && b - a <= 2; ++b)
                if (4 - b <= 2)
                    states.insert({V(e.begin(), e.begin() + a), V(e.begin() + a, e.begin() + b),
                                   V(e.begin() + b, e.end())});
    } while (next_permutation(e.begin(), e.end()));
    for (auto &p : states) {
        map<G, int> d{{p, 0}};
        vector<G> cur{p};
        for (size_t h = 0; h < cur.size(); ++h)
            for (int a = 0; a < 3; ++a)
                for (int b = 0; b < 3; ++b) {
                    auto t = pour(cur[h], a, b, 2);
                    if (d.emplace(t, d[cur[h]] + 1).second)
                        cur.push_back(t);
                }
        for (auto &q : states) {
            auto ans = color_pour_puzzle(p, q, 2);
            ok(bool(ans) == d.contains(q));
            if (ans) {
                G s = p;
                ok(int(ans->size()) == d[q]);
                for (auto [a, b] : *ans) {
                    auto t = pour(s, a, b, 2);
                    ok(s != t);
                    s = t;
                }
                ok(s == q);
            }
        }
    }
    bool limit = false;
    try {
        (void)color_pour_puzzle(G{{0}, {1}, {}}, G{{}, {1}, {0}}, 1, 1);
    } catch (const length_error &) {
        limit = true;
    }
    ok(limit);
}
void graphs(mt19937 &r) {
    for (int it = 0; it < 2800; ++it) {
        int n = 1 + r() % 6;
        G g(n);
        vector<E> e;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (r() % 4 == 0) {
                    g[i].push_back(j);
                    if (i < j)
                        e.emplace_back(i, j);
                }
        V p(n), q(n);
        for (int &i : p)
            i = r() % 2;
        for (int &i : q)
            i = r() % 2;
        auto seeds = flood_seed_completion(g, p, q);
        int best = 99;
        for (int a = 0; a < 1 << n; ++a) {
            auto reached = p;
            for (int v = 0; v < n; ++v)
                if (a >> v & 1)
                    reached[v] = 1;
            for (int k = 0; k < n; ++k)
                for (int v = 0; v < n; ++v)
                    if (reached[v])
                        for (int u : g[v])
                            reached[u] = 1;
            if (reached == q)
                best = min(best, popcount(unsigned(a)));
        }
        ok((seeds ? int(seeds->size()) : 99) == best);
        if (seeds) {
            V x = p;
            for (int v : *seeds)
                x[v] = 1;
            for (int k = 0; k < n; ++k)
                for (int v = 0; v < n; ++v)
                    if (x[v])
                        for (int u : g[v])
                            x[u] = 1;
            ok(x == q);
        }
        int s = r() % n, t = r() % n;
        vector<pair<V, int>> z{{p, s}};
        map<pair<V, int>, int> dist{{z[0], 0}};
        for (size_t h = 0; h < z.size(); ++h) {
            auto [x, v] = z[h];
            for (int u : g[v]) {
                auto y = x;
                y[u] ^= 1;
                pair<V, int> k{y, u};
                if (dist.emplace(k, dist[z[h]] + 1).second)
                    z.push_back(k);
            }
        }
        auto path = lamp_toggle_walk(g, p, q, s, t);
        ok(bool(path) == dist.contains({q, t}));
        if (path) {
            ok(path->front() == s && path->back() == t && int(path->size()) == dist[{q, t}] + 1);
            auto x = p;
            for (size_t h = 1; h < path->size(); ++h) {
                int u = (*path)[h - 1], v = (*path)[h];
                ok(find(g[u].begin(), g[u].end(), v) != g[u].end());
                x[v] ^= 1;
            }
            ok(x == q);
        }
        for (int &i : p)
            i = r() % 3;
        for (int &i : q)
            i = r() % 3;
        bool can = false;
        for (int a = 0; a < 1 << e.size(); ++a) {
            V x = p, used(n);
            bool good = true;
            for (int i = 0; i < int(e.size()); ++i)
                if (a >> i & 1) {
                    auto [u, v] = e[i];
                    if (used[u]++ || used[v]++)
                        good = false;
                    swap(x[u], x[v]);
                }
            can |= good && x == q;
        }
        auto rem = graph_one_round_swaps(p, q, e);
        ok(bool(rem) == can);
        if (rem) {
            V used(n);
            for (int id : *rem) {
                auto [u, v] = e[id];
                ok(!used[u]++ && !used[v]++);
                swap(p[u], p[v]);
            }
            ok(p == q);
        }
        // Independent exact-front time simulation, retaining each possible time, not shortest-hop
        // distances.
        int T = 1 + r() % 5, phase = 1 + r() % 4;
        set<int> reach{s};
        int cnt = 0;
        optional<U> ans;
        U time = 0;
        for (int h = 0; h <= 3 * n + 3; ++h) {
            if (reach.contains(t) && ++cnt == 2) {
                ans = time;
                break;
            }
            while ((time / phase) % 2)
                ++time;
            time += T;
            set<int> next;
            for (int v : reach)
                for (int u : g[v])
                    next.insert(u);
            reach = next;
        }
        ok(ans == signal_second_arrival(g, s, t, T, phase));
    }
}
void linear(mt19937 &r) {
    for (int it = 0; it < 6500; ++it) {
        int n = r() % 7, s = int(r() % 9) - 4;
        vector<E> ranges;
        V dp(11, 999), ndp;
        dp[s + 5] = 0;
        for (int i = 0; i < n; ++i) {
            int a = int(r() % 11) - 5, b = int(r() % 11) - 5;
            if (a > b)
                swap(a, b);
            ranges.emplace_back(a, b);
            ndp.assign(11, 999);
            for (int j = a; j <= b; ++j)
                for (int k = -5; k <= 5; ++k)
                    ndp[j + 5] = min(ndp[j + 5], max(dp[k + 5], abs(k - j)));
            swap(dp, ndp);
        }
        auto plan = interval_waypoint_leaps(s, ranges);
        ok(plan.step == *min_element(dp.begin(), dp.end()));
        I here = s;
        for (int i = 0; i < n; ++i) {
            I x = plan.positions[i];
            ok(x >= ranges[i].first && x <= ranges[i].second && abs(here - x) <= plan.step);
            here = x;
        }
        int m = 1 + r() % 16;
        V lab(m);
        for (int &x : lab)
            x = r() % 5;
        int a = r() % m, b = r() % m;
        V d(m, 125), qs{a};
        d[a] = 0;
        for (size_t i = 0; i < qs.size(); i++)
            for (int j = 0; j < m; j++)
                if ((abs(qs[i] - j) == 1 || lab[qs[i]] == lab[j]) && d[j] == 125) {
                    d[j] = d[qs[i]] + 1;
                    qs.push_back(j);
                }
        auto path = same_label_transit(lab, a, b);
        ok(path.front() == a && path.back() == b && int(path.size()) == d[b] + 1);
        for (size_t i = 1; i < path.size(); i++)
            ok(abs(path[i] - path[i - 1]) == 1 || lab[path[i]] == lab[path[i - 1]]);
        V buses, pass;
        for (int i = 0; i < 8; ++i) {
            if (r() % 4 == 0)
                buses.push_back(i);
            if (r() % 3 == 0)
                pass.push_back(i);
        }
        int cap = 1 + r() % 3, first = r() % 3;
        optional<I> best;
        for (int x = first; x < 8; ++x)
            if (!binary_search(pass.begin(), pass.end(), x)) {
                auto ppl = pass;
                ppl.push_back(x);
                sort(ppl.begin(), ppl.end());
                size_t idx = 0;
                bool boarded = false;
                for (int tm : buses)
                    for (int j = 0; j < cap && idx < ppl.size() && ppl[idx] <= tm; ++j)
                        boarded |= ppl[idx++] == x;
                if (boarded)
                    best = x;
            }
        ok(latest_passenger_boarding(buses, pass, cap, first) == best);
    }
    map<V, pair<I, I>> memo;
    function<pair<I, I>(V)> f = [&](V x) -> pair<I, I> {
        if (memo.contains(x))
            return memo[x];
        if (x.back() - x.front() + 1 == int(x.size()))
            return {0, 0};
        I lo = 999, hi = -1;
        for (int end : {0, int(x.size()) - 1}) {
            auto y = x;
            y.erase(y.begin() + end);
            for (int j = y.front() + 1; j < y.back(); ++j)
                if (!binary_search(y.begin(), y.end(), j)) {
                    auto z = y;
                    z.insert(lower_bound(z.begin(), z.end(), j), j);
                    auto [a, b] = f(z);
                    lo = min(lo, a + 1);
                    hi = max(hi, b + 1);
                }
        }
        return memo[x] = {lo, hi};
    };
    for (unsigned x = 0; x < 1U << 12; ++x)
        if (popcount(x) >= 3) {
            V s;
            for (int i = 0; i < 12; ++i)
                if (x >> i & 1)
                    s.push_back(i);
            ok(end_stone_packing(s) == f(s));
        }
}
int main() {
    mt19937 r(791);
    tubes();
    graphs(r);
    linear(r);
    cout << "transport VII: " << checks << " checks\n";
}

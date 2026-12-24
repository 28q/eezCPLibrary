#include "../../daily/algorithm/TreeHoleSlide.hpp"
#include "../../daily/algorithm/PathIndependentTokenSlide.hpp"
#include "../../daily/algorithm/TreePathReorientation.hpp"
#include "../../daily/algorithm/TreeTelephoneInform.hpp"
#include "../../daily/algorithm/TreePebbleGather.hpp"
#include "../../daily/algorithm/TreePacketEvacuation.hpp"
#include "../../daily/algorithm/TreeCarpoolGather.hpp"
#include "../../daily/algorithm/TreeRadiusCollectionWalk.hpp"
#include "../../daily/algorithm/LineSweepAgents.hpp"
#include "../../daily/algorithm/LineRepairDepots.hpp"
#include <cassert>
#include <iostream>
#include <map>
#include <numeric>
#include <set>
#include <functional>
#include <random>

using namespace std;
using namespace eez::daily;
using V = vector<int>;
using U = uint64_t;
using M = vector<vector<int>>;
long long queries = 0;
void ck(bool ok) {
    ++queries;
    assert(ok);
    if (!ok)
        abort();
}
V bits(int n, int m) {
    V x(n);
    for (int i = 0; i < n; ++i)
        x[i] = (m >> i) & 1;
    return x;
}
M adj(const V &p) {
    M g(p.size());
    for (int i = 0; i < int(p.size()); ++i)
        if (p[i] >= 0) {
            g[i].push_back(p[i]);
            g[p[i]].push_back(i);
        }
    return g;
}
template <class S, class F> map<S, int> bfs(S start, F gen) {
    queue<S> q;
    map<S, int> dist;
    q.push(start);
    dist[start] = 0;
    while (!q.empty()) {
        auto s = q.front();
        q.pop();
        auto visit = [&](const S &y) {
            if (dist.emplace(y, dist.at(s) + 1).second)
                q.push(y);
        };
        gen(s, visit);
    }
    return dist;
}
void hole(const V &p) {
    auto g = adj(p);
    V a(p.size());
    iota(a.begin(), a.end(), 0);
    a[0] = -1;
    if (a.size() > 3)
        a[2] = a[1];
    auto d = bfs(a, [&](V s, auto add) {
        auto u = int(find(s.begin(), s.end(), -1) - s.begin());
        for (int v : g[u]) {
            swap(s[u], s[v]);
            add(s);
            swap(s[u], s[v]);
        }
    });
    V b = a;
    sort(b.begin(), b.end());
    do {
        auto r = tree_hole_slide(p, a, b);
        ck(bool(r) == bool(d.count(b)));
        if (!r)
            continue;
        ck(int(r->size()) - 1 == d.at(b));
        auto s = a;
        for (size_t j = 1; j < r->size(); ++j) {
            int u = r->at(j - 1), v = r->at(j);
            ck(s[u] == -1 && find(g[u].begin(), g[u].end(), v) != g[u].end());
            swap(s[u], s[v]);
        }
        ck(s == b);
    } while (next_permutation(b.begin(), b.end()));
}
void slide() {
    for (int n = 0; n <= 9; ++n)
        for (int a = 0; a < (1 << n); ++a)
            if (!(a & (a >> 1))) {
                auto d = bfs(a, [n](int s, auto add) {
                    for (int i = 0; i + 1 < n; ++i)
                        if (((s >> i) ^ (s >> (i + 1))) & 1) {
                            int v = s ^ (3 << i);
                            if (!(v & (v >> 1)))
                                add(v);
                        }
                });
                for (int b = 0; b < (1 << n); ++b)
                    if (!(b & (b >> 1))) {
                        auto r = path_independent_token_slide(bits(n, a), bits(n, b));
                        ck(bool(r) == bool(d.count(b)));
                        if (!r)
                            continue;
                        ck(r->moves == U(d.at(b)));
                        int cur = a;
                        for (auto [u, v] : r->runs)
                            while (u != v) {
                                int w = u + (v > u ? 1 : -1);
                                ck((cur >> u & 1) && !(cur >> w & 1));
                                cur ^= (1 << u) | (1 << w);
                                ck(!(cur & (cur >> 1)));
                                u = w;
                            }
                        ck(cur == b);
                    }
            }
}
void orient(const V &p) {
    int n = int(p.size());
    auto g = adj(p);
    for (int a = 0; a < (1 << n); a += 2) {
        auto d = bfs(a, [&](int s, auto add) {
            for (int start = 0; start < n; ++start) {
                auto walk = [&](auto &&self, int u, int par, int mask) -> void {
                    if (mask)
                        add(s ^ mask);
                    for (int v : g[u])
                        if (v != par) {
                            int e = p[u] == v ? u : v;
                            if (bool((s >> e) & 1) == (e == u))
                                self(self, v, u, mask ^ (1 << e));
                        }
                };
                walk(walk, start, -1, 0);
            }
        });
        for (int b = 0; b < (1 << n); b += 2) {
            auto r = tree_path_reorient(p, bits(n, a), bits(n, b));
            ck(int(r.size()) == d.at(b));
            int s = a;
            for (auto &row : r) {
                int flip = 0;
                for (size_t i = 1; i < row.size(); ++i) {
                    int u = row[i - 1], v = row[i], e = p[u] == v ? u : v;
                    ck((p[u] == v || p[v] == u) && ((s >> e & 1) == (e == u)));
                    flip ^= 1 << e;
                }
                s ^= flip;
            }
            ck(s == b);
        }
    }
}
void phone(const V &p) {
    int n = int(p.size());
    auto g = adj(p);
    auto d = bfs(1, [&](int s, auto add) {
        auto next = [&](auto &&self, int v, int ns) -> void {
            if (v == n) {
                add(ns);
                return;
            }
            self(self, v + 1, ns);
            if (s >> v & 1)
                for (int u : g[v])
                    if (!(ns >> u & 1))
                        self(self, v + 1, ns | 1 << u);
        };
        next(next, 0, s);
    });
    for (int marks = 0; marks < (1 << n); ++marks) {
        int opt = n;
        for (auto [s, k] : d)
            if ((s & marks) == marks)
                opt = min(opt, k);
        auto r = tree_telephone_inform(p, bits(n, marks));
        ck(r.rounds == opt);
        sort(r.calls.begin(), r.calls.end());
        int s = 1;
        for (int t = 1; t <= r.rounds; ++t) {
            int ns = s, used = 0;
            for (auto [rt, u, v] : r.calls)
                if (rt == t) {
                    ck((s >> u & 1) && !(ns >> v & 1) && !(used >> u & 1) && p[v] == u);
                    used |= 1 << u;
                    ns |= 1 << v;
                }
            s = ns;
        }
        ck((s & marks) == marks);
    }
}
void collect(const V &p) {
    int n = int(p.size());
    auto g = adj(p);
    M dist(n, V(n, n));
    for (int i = 0; i < n; ++i) {
        dist[i][i] = 0;
        for (int v : g[i])
            dist[i][v] = 1;
    }
    for (int k = 0; k < n; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j]);
    for (int rad = 0; rad <= n; ++rad) {
        V mask(n);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (dist[i][j] <= rad)
                    mask[i] |= 1 << j;
        V opt(1 << n, 2 * n);
        for (int start = 0; start < n; ++start) {
            auto d = bfs(pair{start, mask[start]}, [&](pair<int, int> s, auto add) {
                for (int v : g[s.first])
                    add({v, mask[v] | s.second});
            });
            for (auto [s, k] : d)
                if (s.first == start)
                    for (int sub = s.second;; sub = (sub - 1) & s.second) {
                        opt[sub] = min(opt[sub], k);
                        if (!sub)
                            break;
                    }
        }
        for (int m = 0; m < (1 << n); ++m) {
            auto r = tree_radius_collection_walk(p, bits(n, m), rad);
            ck(int(r.size()) == 1 + opt[m] && r.front() == r.back());
            int seen = 0;
            for (size_t i = 0; i < r.size(); ++i) {
                seen |= mask[r[i]];
                if (i)
                    ck(dist[r[i - 1]][r[i]] == 1);
            }
            ck((seen & m) == m);
        }
    }
}
void shipments(const V &p, mt19937 &rng) {
    int n = int(p.size());
    for (int rep = 0; rep < 24; ++rep) {
        V a(n), factor(n);
        int mass = 0;
        for (int j = 0; j < 4; ++j) {
            ++a[rng() % n];
            ++mass;
        }
        for (auto &k : factor) {
            k = 1 + int(rng() % 3);
        }
        vector<U> x(a.begin(), a.end()), k(factor.begin(), factor.end());
        auto pebbles = bfs(a, [&](V s, auto add) {
            for (int v = 1; v < n; ++v)
                if (s[v] >= factor[v]) {
                    s[v] -= factor[v];
                    ++s[p[v]];
                    add(s);
                    --s[p[v]];
                    s[v] += factor[v];
                }
        });
        int best = 0;
        for (auto &kv : pebbles)
            best = max(best, kv.first[0]);
        auto pe = tree_pebble_gather(p, x, k);
        ck(pe.collected == U(best));
        V play = a;
        for (int v = n - 1; v > 0; --v) {
            int batches = int(pe.trips[v]);
            ck(play[v] >= batches * factor[v]);
            play[v] -= batches * factor[v];
            play[p[v]] += batches;
        }
        ck(play[0] == best);
        auto cars = bfs(a, [&](V s, auto add) {
            for (int v = 1; v < n; ++v)
                for (int j = 1; j <= min(factor[v], s[v]); ++j) {
                    s[v] -= j;
                    s[p[v]] += j;
                    add(s);
                    s[p[v]] -= j;
                    s[v] += j;
                }
        });
        V goal(n);
        goal[0] = mass;
        auto car = tree_carpool_gather(p, x, k);
        ck(car.trips == U(cars.at(goal)));
        auto pack = bfs(a, [&](const V &s, auto add) {
            for (int m = 0; m < (1 << (n - 1)); ++m) {
                V tmp = s;
                bool ok = true;
                for (int v = 1; v < n; ++v)
                    if (m >> (v - 1) & 1) {
                        if (!s[v]) {
                            ok = false;
                            break;
                        }
                        --tmp[v];
                        ++tmp[p[v]];
                    }
                if (ok)
                    add(tmp);
            }
        });
        auto q = tree_packet_evacuation(p, x);
        ck(q.rounds == U(pack.at(goal)));
        set<pair<int, U>> occupied;
        for (int v = 1; v < n; ++v)
            for (U j = 0; j < x[v]; ++j) {
                U tick = q.first[v] + j;
                vector<int> path;
                for (int u = v; u; u = p[u])
                    path.push_back(u);
                reverse(path.begin(), path.end());
                for (int step : path) {
                    ck(tick > 0 && occupied.emplace(step, tick).second);
                    --tick;
                }
            }
    }
}
void lines(mt19937 &rng) {
    for (int rep = 0; rep < 1800; ++rep) {
        int n = rng() % 5, m = rng() % 6;
        V a(n), p(m);
        for (auto &x : a)
            x = int(rng() % 9) - 4;
        for (auto &x : p)
            x = int(rng() % 9) - 4;
        auto s = line_sweep_agents(a, p);
        int best = 999;
        V left = a, right = a;
        auto sweep = [&](auto &&self, int i) -> void {
            if (i == m) {
                int tm = 0;
                for (int v = 0; v < n; ++v)
                    tm = max(tm, right[v] - left[v] + min(right[v] - a[v], a[v] - left[v]));
                best = min(best, tm);
                return;
            }
            for (int v = 0; v < n; ++v) {
                int l = left[v], r = right[v];
                left[v] = min(l, p[i]);
                right[v] = max(r, p[i]);
                self(self, i + 1);
                left[v] = l;
                right[v] = r;
            }
        };
        sweep(sweep, 0);
        ck(bool(s) == (best != 999));
        if (s) {
            ck(s->time == best);
            V seen(m);
            for (auto tr : s->trips) {
                int x = a[tr.agent];
                ck(abs(x - tr.first) + abs(tr.first - tr.last) <= s->time);
                for (int i = 0; i < m; ++i)
                    if (min({x, int(tr.first), int(tr.last)}) <= p[i] &&
                        p[i] <= max({x, int(tr.first), int(tr.last)}))
                        seen[i] = 1;
            }
            ck(find(seen.begin(), seen.end(), 0) == seen.end());
        }
        V cap(n);
        vector<pair<int, int>> f;
        for (int j = 0; j < n; ++j) {
            cap[j] = int(rng() % 4);
            f.emplace_back(a[j], cap[j]);
        }
        best = 999;
        auto assign = [&](auto &&self, int i, int c) -> void {
            if (i == m) {
                best = min(best, c);
                return;
            }
            for (int v = 0; v < n; ++v)
                if (cap[v]) {
                    --cap[v];
                    self(self, i + 1, c + abs(a[v] - p[i]));
                    ++cap[v];
                }
        };
        assign(assign, 0, 0);
        auto opt = line_repair_depots(p, f);
        ck(bool(opt) == (best != 999));
        if (opt)
            ck(*opt == best);
    }
}
int main() {
    std::mt19937 rng(20261225);
    slide();
    lines(rng);
    for (int n = 1; n <= 6; ++n)
        for (int rep = 0; rep < (n == 6 ? 5 : 9); ++rep) {
            V p(n, -1);
            for (int i = 1; i < n; ++i)
                p[i] = int(rng() % i);
            hole(p);
            orient(p);
            phone(p);
            collect(p);
            shipments(p, rng);
        }
    V p{-1, 0, 1}, req{0, 0, 1};
    vector<U> a{0, 0, UINT64_MAX}, k{0, 2, 1};
    ck(tree_pebble_gather(p, a, k).collected == UINT64_MAX / 2);
    a[1] = 1;
    ck(tree_pebble_gather(p, a, k).collected == UINT64_MAX / 2 + 1);
    bool overflow = false;
    try {
        (void)tree_packet_evacuation(p, a);
    } catch (const overflow_error &) {
        overflow = true;
    }
    ck(overflow);
    ck(line_repair_depots(V{INT32_MIN}, {{INT32_MAX, 1}}) == 4294967295LL);
    ck(line_sweep_agents(V{INT32_MIN}, V{INT32_MAX})->time == 4294967295LL);
    try {
        tree_telephone_inform(V{-1, 2, 1}, req);
        ck(false);
    } catch (const invalid_argument &) {
    }
    int n = 200000;
    V chain(n), m(n);
    iota(chain.begin(), chain.end(), -1);
    m.back() = 1;
    vector<U> stock(n);
    stock.back() = 1000;
    ck(tree_telephone_inform(chain, m).rounds == n - 1 &&
       tree_packet_evacuation(chain, stock).rounds == U(n + 998));
    cout << "sequence transport: " << queries << " checks\n";
}

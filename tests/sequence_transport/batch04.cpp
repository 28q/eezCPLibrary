#include "../../daily/algorithm/SingleRoundStockDelivery.hpp"
#include "../../daily/algorithm/AnonymousDeadlineRouting.hpp"
#include "../../daily/algorithm/DistinctColorPairWalk.hpp"
#include "../../daily/algorithm/DirectedCycleReorientation.hpp"
#include "../../daily/algorithm/MinimumSettlementTransfers.hpp"
#include "../../daily/algorithm/TwoJugTransfer.hpp"
#include "../../daily/algorithm/SafeBankCrossing.hpp"
#include "../../daily/algorithm/DepotParcelPickup.hpp"
#include "../../daily/algorithm/LinePickupLatency.hpp"
#include "../../daily/algorithm/RoadRefuelStops.hpp"
#include <iostream>
#include <queue>
#include <set>
#include <map>
#include <random>
#include <numeric>
#include <cstdlib>
using namespace std;
using namespace eez::daily;
using V = vector<int>;
using W = vector<uint32_t>;
using U = uint64_t;
using P = pair<int, int>;
using E = vector<P>;
int checks = 0;
void ck(bool x) {
    ++checks;
    if (!x) {
        cerr << "check: " << checks << '\n';
        abort();
    }
}
template <class S, class F> map<S, int> bfs(S s, F gen) {
    map<S, int> d;
    queue<S> q;
    d[s] = 0;
    q.push(s);
    while (!q.empty()) {
        auto x = q.front();
        q.pop();
        gen(x, [&](const S &y) {
            if (d.emplace(y, d[x] + 1).second)
                q.push(y);
        });
    }
    return d;
}
V bits(int n, int mask) {
    V a(n);
    for (int i = 0; i < n; ++i)
        a[i] = mask >> i & 1;
    return a;
}
void stock(mt19937 &r) {
    for (int z = 0; z < 900; ++z) {
        int n = 1 + r() % 5, m = r() % 6;
        W p(n);
        for (auto &x : p)
            x = r() % 4;
        vector<StockShippingArc> arcs;
        for (int i = 0; i < m; ++i)
            arcs.push_back({int(r() % n), int(r() % n), uint32_t(r() % 4U)});
        W rem = p, delta(n);
        set<W> feasible;
        auto rec = [&](auto &&self, int i) -> void {
            if (i == m) {
                W q(n);
                for (int v = 0; v < n; ++v)
                    q[v] = rem[v] + delta[v];
                feasible.insert(q);
                return;
            }
            auto [u, v, cap] = arcs[i];
            auto avail = min(rem[u], cap);
            for (unsigned f = 0; f <= avail; ++f) {
                rem[u] -= f;
                delta[v] += f;
                self(self, i + 1);
                rem[u] += f;
                delta[v] -= f;
            }
        };
        rec(rec, 0);
        vector<W> qs(feasible.begin(), feasible.end());
        for (int j = 0; j < 5; ++j) {
            W q(n);
            for (auto &x : q)
                x = r() % 5;
            qs.push_back(q);
        }
        for (auto &q : qs) {
            auto plan = single_round_stock_delivery(p, q, arcs);
            ck(bool(plan) == feasible.count(q));
            if (!plan)
                continue;
            W out(n), in(n);
            for (int i = 0; i < m; ++i) {
                auto [u, v, c] = arcs[i];
                auto x = (*plan)[i];
                ck(x <= c);
                out[u] += x;
                in[v] += x;
            }
            for (int i = 0; i < n; ++i)
                ck(out[i] <= p[i] && p[i] - out[i] + in[i] == q[i]);
        }
    }
}
void anonymous(mt19937 &r) {
    for (int z = 0; z < 240; ++z) {
        int n = 1 + r() % 5, rounds = r() % 4, s = int(r() % (1 << n));
        E e;
        vector<V> g(n);
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < u; ++v)
                if (r() % 2) {
                    e.emplace_back(u, v);
                    g[u].push_back(v);
                    g[v].push_back(u);
                }
        set<int> cur{s};
        for (int h = 0; h < rounds; ++h) {
            set<int> next;
            for (int x : cur) {
                V to(n, -1);
                auto go = [&](auto &&self, int i, int occ) -> void {
                    if (i == n) {
                        next.insert(occ);
                        return;
                    }
                    if (!(x >> i & 1)) {
                        self(self, i + 1, occ);
                        return;
                    }
                    auto move = [&](int v) {
                        if ((occ >> v & 1) || (i != v && to[v] == i))
                            return;
                        to[i] = v;
                        self(self, i + 1, occ | 1 << v);
                        to[i] = -1;
                    };
                    move(i);
                    for (int v : g[i])
                        move(v);
                };
                go(go, 0, 0);
            }
            cur.swap(next);
        }
        for (int goal = 0; goal < (1 << n); ++goal) {
            auto plan = anonymous_deadline_routing(bits(n, s), bits(n, goal), e, rounds);
            ck(bool(plan) == cur.count(goal));
            if (!plan)
                continue;
            int x = s;
            for (auto &day : *plan) {
                int src = 0, dest = 0;
                set<P> moves(day.begin(), day.end());
                for (auto [u, v] : day) {
                    ck((x >> u & 1) && !(src >> u & 1) && !(dest >> v & 1) && !moves.count({v, u}) &&
                       find(g[u].begin(), g[u].end(), v) != g[u].end());
                    src |= 1 << u;
                    dest |= 1 << v;
                }
                ck(!(dest & (x ^ src)));
                x = (x ^ src) | dest;
            }
            ck(x == goal);
        }
    }
}
void pairwalk(mt19937 &r) {
    for (int z = 0; z < 240; ++z) {
        int n = 1 + r() % 5;
        V col(n);
        for (auto &x : col)
            x = r() % 3;
        E e;
        set<P> allowed;
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                if (r() % 2) {
                    e.emplace_back(i, j);
                    allowed.insert({i, j});
                }
        P start{r() % n, r() % n};
        auto dist = bfs(start, [&](P x, auto add) {
            for (int a = 0; a < n; ++a)
                for (int b = 0; b < n; ++b)
                    if (col[a] != col[b] && allowed.count({x.first, a}) && allowed.count({x.second, b}))
                        add(P{a, b});
        });
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v) {
                P goal{u, v};
                auto plan = distinct_color_pair_walk(col, e, start, goal);
                ck(bool(plan) == dist.count(goal));
                if (!plan)
                    continue;
                ck(int(plan->size()) == 1 + dist[goal] && plan->front() == start &&
                   plan->back() == goal);
                for (size_t k = 1; k < plan->size(); ++k) {
                    auto [a, b] = (*plan)[k - 1];
                    auto [c, d] = (*plan)[k];
                    ck(col[c] != col[d] && allowed.count({a, c}) && allowed.count({b, d}));
                }
            }
    }
}
void cycles(mt19937 &r) {
    for (int z = 0; z < 300; ++z) {
        int n = 2 + r() % 4, m = r() % 8;
        E arcs;
        for (int i = 0; i < m; ++i) {
            int u = r() % n, v = r() % (n - 1);
            if (v >= u)
                ++v;
            arcs.emplace_back(u, v);
        }
        auto dist = bfs(0, [&](int s, auto add) {
            E cur = arcs;
            for (int i = 0; i < m; ++i)
                if (s >> i & 1)
                    swap(cur[i].first, cur[i].second);
            for (int root = 0; root < n; ++root) {
                auto path = [&](auto &&self, int u, int seen, int mask) -> void {
                    for (int i = 0; i < m; ++i)
                        if (cur[i].first == u) {
                            int v = cur[i].second;
                            if (v == root)
                                add(s ^ mask ^ (1 << i));
                            else if (!(seen >> v & 1))
                                self(self, v, seen | 1 << v, mask | 1 << i);
                        }
                };
                path(path, root, 1 << root, 0);
            }
        });
        for (int t = 0; t < (1 << m); ++t) {
            auto s = directed_cycle_reorient(n, arcs, bits(m, t));
            ck(bool(s) == dist.count(t));
            if (!s)
                continue;
            E cur = arcs;
            int mask = 0;
            for (auto &cy : *s) {
                set<int> used;
                for (size_t j = 0; j < cy.size(); ++j) {
                    auto [u, v] = cur[cy[j]];
                    ck(used.insert(u).second && v == cur[cy[(j + 1) % cy.size()]].first);
                }
                for (int i : cy) {
                    swap(cur[i].first, cur[i].second);
                    mask ^= 1 << i;
                }
            }
            ck(mask == t);
        }
    }
}
void settlement(mt19937 &r) {
    for (int rep = 0; rep < 180; ++rep) {
        int n = 1 + r() % 5;
        W p(n);
        for (int j = 0; j < 4; ++j)
            ++p[r() % n];
        auto all = bfs(p, [&](W x, auto add) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (i != j) {
                        unsigned avail = x[i];
                        for (unsigned k = 1; k <= avail; ++k) {
                            x[i] -= k;
                            x[j] += k;
                            add(x);
                            x[j] -= k;
                            x[i] += k;
                        }
                    }
        });
        for (auto &[q, minimum] : all) {
            auto plan = minimum_settlement_transfers(p, q);
            ck(plan && int(plan->size()) == minimum);
            auto x = p;
            for (auto [from, to, amt] : *plan) {
                ck(amt > 0 && amt <= x[from] && from != to);
                x[from] -= amt;
                x[to] += amt;
            }
            ck(x == q);
        }
    }
}
void jugs() {
    using S = pair<unsigned, unsigned>;
    for (unsigned A = 0; A < 6; ++A)
        for (unsigned B = 0; B < 6; ++B)
            for (unsigned x = 0; x <= A; ++x)
                for (unsigned y = 0; y <= B; ++y) {
                    auto act = [&](S p, int k) -> S {
                        if (k == 0)
                            p.first = A;
                        else if (k == 1)
                            p.second = B;
                        else if (k == 2)
                            p.first = 0;
                        else if (k == 3)
                            p.second = 0;
                        else if (k == 4) {
                            while (p.first && p.second < B) {
                                --p.first;
                                ++p.second;
                            }
                        } else {
                            while (p.second && p.first < A) {
                                --p.second;
                                ++p.first;
                            }
                        }
                        return p;
                    };
                    S start{x, y};
                    auto dist = bfs(start, [&](S p, auto add) {
                        for (int k = 0; k < 6; ++k)
                            add(act(p, k));
                    });
                    for (unsigned u = 0; u <= A; ++u)
                        for (unsigned v = 0; v <= B; ++v) {
                            S t{u, v};
                            auto ans = two_jug_transfer({A, B}, start, t);
                            ck(bool(ans) == dist.count(t));
                            if (ans) {
                                ck(int(ans->size()) == dist[t]);
                                auto cur = start;
                                for (auto k : *ans)
                                    cur = act(cur, int(k));
                                ck(cur == t);
                            }
                        }
                }
}
void banks() {
    for (int a = 0; a < 6; ++a)
        for (int b = 0; b < 6; ++b)
            for (int k = 0; k < 5; ++k) {
                if (a + b > 8)
                    continue;
                auto result = safe_bank_crossing(a, b, k);
                if (a && a < b) {
                    ck(!result);
                    continue;
                }
                if (!a && !b) {
                    ck(result && result->empty());
                    continue;
                }
                int n = a + b, all = (1 << n) - 1;
                auto counts = [&](int s) {
                    return P{popcount(unsigned(s & ((1 << a) - 1))), popcount(unsigned(s >> a))};
                };
                auto good = [&](int s) {
                    auto [x, y] = counts(s);
                    return !x || x >= y;
                };
                auto dist = bfs(P{0, 0}, [&](P s, auto add) {
                    int avail = s.second ? s.first : (all ^ s.first);
                    for (int sub = avail; sub; sub = (sub - 1) & avail)
                        if (popcount(unsigned(sub)) <= k) {
                            int out = s.first ^ sub;
                            if (good(out) && good(all ^ out))
                                add(P{out, 1 - s.second});
                        }
                });
                P goal{all, 1};
                ck(bool(result) == dist.count(goal));
                if (result) {
                    ck(int(result->size()) == dist[goal]);
                    int x = a, y = b, side = 0;
                    for (auto [u, v] : *result) {
                        ck(u + v > 0 && u + v <= k);
                        x += side ? u : -u;
                        y += side ? v : -v;
                        ck(0 <= x && x <= a && 0 <= y && y <= b && (!x || x >= y) &&
                           (a == x || a - x >= b - y));
                        side ^= 1;
                    }
                    ck(!x && !y);
                }
            }
}
void depot(mt19937 &r) {
    for (int z = 0; z < 900; ++z) {
        int n = r() % 9, k = r() % 5;
        V a(n);
        for (auto &x : a)
            x = int(r() % 13) - 6;
        V nz;
        for (int x : a)
            if (x)
                nz.push_back(x);
        int m = int(nz.size());
        int full = (1 << m) - 1, inf = 100000;
        V closed(1 << m, inf), open(1 << m, inf);
        closed[0] = open[0] = 0;
        for (int s = 1; s <= full; ++s)
            for (int t = s; t; t = (t - 1) & s) {
                if (popcount(unsigned(t)) > k)
                    continue;
                int l = 0, u = 0;
                for (int j = 0; j < m; ++j)
                    if (t >> j & 1) {
                        l = min(l, nz[j]);
                        u = max(u, nz[j]);
                    }
                int c = 2 * (u - l), o = (u - l) + min(u, -l);
                closed[s] = min(closed[s], closed[s ^ t] + c);
                open[s] = min(open[s], closed[s ^ t] + o);
            }
        auto sol = depot_parcel_delivery(a, k);
        ck(bool(sol) == (open[full] < inf));
        if (sol) {
            ck(sol->distance == U(open[full]));
            V seen(n);
            int dist = 0;
            for (size_t j = 0; j < sol->trips.size(); ++j) {
                auto &tr = sol->trips[j];
                ck(int(tr.size()) <= k);
                int cur = 0;
                for (int id : tr) {
                    ck(!seen[id]++);
                    dist += abs(cur - a[id]);
                    cur = a[id];
                }
                if (j + 1 < sol->trips.size())
                    dist += abs(cur);
            }
            ck(dist == open[full]);
            for (int i = 0; i < n; ++i)
                ck((a[i] != 0) == (seen[i] != 0));
        }
    }
}
void road(mt19937 &r) {
    for (int z = 0; z < 1200; ++z) {
        int n = r() % 8;
        V p(n), per(n);
        W w(n);
        for (int i = 0; i < n; ++i) {
            p[i] = int(r() % 11) - 5;
            w[i] = r() % 8;
        }
        iota(per.begin(), per.end(), 0);
        int start = int(r() % 11) - 5, best = 99999;
        do {
            int cost = 0, time = 0, cur = start;
            for (int id : per) {
                time += abs(p[id] - cur);
                cost += time * int(w[id]);
                cur = p[id];
            }
            best = min(best, cost);
        } while (next_permutation(per.begin(), per.end()));
        ck(line_pickup_latency(start, p, w) == U(best));
        unsigned dest = r() % 20, init = r() % 15;
        vector<pair<unsigned, unsigned>> s;
        for (int i = 0; i < n; ++i)
            s.emplace_back(r() % (dest + 1), r() % 14);
        best = 9999;
        for (int m = 0; m < (1 << n); ++m) {
            vector<pair<unsigned, unsigned>> chosen;
            for (int i = 0; i < n; ++i)
                if (m >> i & 1)
                    chosen.push_back(s[i]);
            sort(chosen.begin(), chosen.end());
            unsigned reach = init;
            bool ok = true;
            for (auto [x, f] : chosen) {
                if (x > reach)
                    ok = false;
                reach += f;
            }
            if (ok && reach >= dest)
                best = min(best, int(chosen.size()));
        }
        auto plan = road_refuel_stops(dest, init, s);
        ck(bool(plan) == (best < 9999));
        if (plan) {
            ck(int(plan->size()) == best);
            unsigned reach = init;
            for (int i : *plan) {
                ck(s[i].first <= reach);
                reach += s[i].second;
            }
            ck(reach >= dest);
        }
    }
}
int main() {
    mt19937 r(20261225);
    stock(r);
    anonymous(r);
    pairwalk(r);
    cycles(r);
    settlement(r);
    jugs();
    banks();
    depot(r);
    road(r);
    ck(!minimum_settlement_transfers(W{1}, W{2}));
    ck(!single_round_stock_delivery(W{0, 0, 1}, W{1, 0, 0},
                                    vector<StockShippingArc>{{2, 1, 1}, {1, 0, 1}}));
    ck(line_pickup_latency(INT32_MIN, V{INT32_MAX}, W{UINT32_MAX}) == U(UINT32_MAX) * UINT32_MAX);
    cout << "graph transport: " << checks << " checks\n";
}

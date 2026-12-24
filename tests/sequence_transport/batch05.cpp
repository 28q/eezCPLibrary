#include "../../daily/algorithm/CircularHoleSlide.hpp"
#include "../../daily/algorithm/RoundTripFrogStones.hpp"
#include "../../daily/algorithm/PortalDieRoute.hpp"
#include "../../daily/algorithm/KeyDoorCourier.hpp"
#include "../../daily/algorithm/EscapeBeforeSpread.hpp"
#include "../../daily/algorithm/PassengerBusWait.hpp"
#include "../../daily/algorithm/UndirectedStreetInspection.hpp"
#include "../../daily/algorithm/TaxiFleetChains.hpp"
#include "../../daily/algorithm/NoWaitTokenMeeting.hpp"
#include "../../daily/algorithm/HanoiConfigurationDistance.hpp"
#include <iostream>
#include <queue>
#include <set>
#include <map>
#include <random>
#include <numeric>
#include <cstdlib>
#include <bit>
using namespace std;
using namespace eez::daily;
using V = vector<int>;
using W = vector<uint32_t>;
using E = vector<pair<int, int>>;
using U = uint64_t;
int checks = 0;
void ck(bool x) {
    ++checks;
    if (!x) {
        cerr << "check " << checks << '\n';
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
void ring(mt19937 &r) {
    for (int n = 1; n <= 8; ++n)
        for (int rep = 0; rep < 24; ++rep) {
            V p(n);
            for (auto &x : p)
                x = int(r() % 4);
            p[r() % n] = -1;
            auto d = bfs(p, [n](V x, auto emit) {
                int h = int(find(x.begin(), x.end(), -1) - x.begin());
                for (int k : {1, -1}) {
                    int j = (h + k + n) % n;
                    swap(x[h], x[j]);
                    emit(x);
                    swap(x[h], x[j]);
                }
            });
            V q = p;
            sort(q.begin(), q.end());
            do {
                auto a = circular_hole_slide(p, q);
                ck(bool(a) == d.count(q));
                if (a) {
                    ck(abs(*a) == d[q]);
                    auto x = p;
                    int h = int(find(x.begin(), x.end(), -1) - x.begin());
                    for (int j = 0; j < abs(*a); ++j) {
                        int k = (h + (*a > 0 ? 1 : -1) + n) % n;
                        swap(x[h], x[k]);
                        h = k;
                    }
                    ck(x == q);
                }
            } while (next_permutation(q.begin(), q.end()));
        }
}
void frog(mt19937 &r) {
    for (int rep = 0; rep < 900; ++rep) {
        int n = 1 + r() % 10;
        V x(n);
        x[0] = -10;
        for (int i = 1; i < n; ++i)
            x[i] = x[i - 1] + 1 + int(r() % 9);
        int best = 999;
        for (int mask = 0; mask < 1 << max(n - 2, 0); ++mask) {
            V path{0};
            if (n > 1) {
                for (int j = 1; j < n - 1; ++j)
                    if (mask >> (j - 1) & 1)
                        path.push_back(j);
                path.push_back(n - 1);
                for (int j = n - 2; j > 0; --j)
                    if (!(mask >> (j - 1) & 1))
                        path.push_back(j);
                path.push_back(0);
            }
            int cost = 0;
            for (size_t j = 1; j < path.size(); ++j)
                cost = max(cost, abs(x[path[j]] - x[path[j - 1]]));
            best = min(best, cost);
        }
        auto s = round_trip_frog_stones(x);
        ck(s.max_jump == U(best) && s.itinerary.front() == 0 && s.itinerary.back() == 0);
        set<int> seen;
        int maxjump = 0;
        for (size_t j = 1; j < s.itinerary.size(); ++j) {
            int v = s.itinerary[j];
            ck(seen.insert(v).second);
            maxjump = max(maxjump, abs(x[v] - x[s.itinerary[j - 1]]));
        }
        ck(maxjump == best);
    }
}
void portal(mt19937 &r) {
    for (int rep = 0; rep < 4000; ++rep) {
        int n = 1 + r() % 15, k = r() % 8;
        V p(n, -1);
        for (int i = 0; i < n - 1; ++i)
            if (r() % 3 == 0)
                p[i] = r() % n;
        auto resolve = [&](int y) {
            set<int> seen;
            while (p[y] >= 0) {
                if (!seen.insert(y).second)
                    return -1;
                y = p[y];
            }
            return y;
        };
        auto d = bfs(0, [&](int x, auto emit) {
            for (int w = 1; w <= k && x + w < n; ++w) {
                int y = resolve(x + w);
                if (y >= 0)
                    emit(y);
            }
        });
        auto s = portal_die_route(p, k);
        ck(bool(s) == d.count(n - 1));
        if (s) {
            ck(int(s->size()) == d[n - 1]);
            int v = 0;
            for (int w : *s) {
                ck(w > 0 && w <= k && v + w < n);
                v = resolve(v + w);
                ck(v >= 0);
            }
            ck(v == n - 1);
        }
    }
}
void keys(mt19937 &r) {
    for (int rep = 0; rep < 1600; ++rep) {
        int n = 1 + r() % 7, k = r() % 4, src = r() % n, goal = r() % n;
        vector<unsigned> keys(n);
        for (auto &v : keys)
            v = r() % (1 << k);
        vector<KeyDoorArc> arcs;
        for (int u = 0; u < n; ++u)
            for (int v = 0; v < n; ++v)
                if (r() % 4 == 0)
                    arcs.push_back({u, v, unsigned(r() % (1 << k))});
        using S = pair<int, int>;
        auto d = bfs(S{src, int(keys[src])}, [&](S s, auto emit) {
            for (auto [u, v, req] : arcs)
                if (s.first == u && (unsigned(s.second) & req) == req)
                    emit(S{v, int(unsigned(s.second) | keys[v])});
        });
        int best = 999;
        for (auto [s, t] : d)
            if (s.first == goal)
                best = min(best, t);
        auto a = key_door_courier(keys, arcs, k, src, goal);
        ck(bool(a) == (best != 999));
        if (a) {
            ck(int(a->size()) == best);
            int u = src;
            unsigned have = keys[u];
            for (int id : *a) {
                auto [x, y, req] = arcs[id];
                ck(x == u && (have & req) == req);
                u = y;
                have |= keys[u];
            }
            ck(u == goal);
        }
    }
}
void spread(mt19937 &r) {
    for (int rep = 0; rep < 1700; ++rep) {
        int n = 1 + r() % 8;
        E e;
        V fire;
        for (int i = 0; i < n; ++i) {
            if (r() % 5 == 0)
                fire.push_back(i);
            for (int j = 0; j < i; ++j)
                if (r() % 3 == 0)
                    e.emplace_back(i, j);
        }
        int src = r() % n, dst = r() % n;
        V burn(3 * n + 2);
        for (int v : fire)
            burn[0] |= 1 << v;
        for (int h = 1; h < int(burn.size()); ++h) {
            burn[h] = burn[h - 1];
            for (auto [u, v] : e) {
                if (burn[h - 1] >> u & 1)
                    burn[h] |= 1 << v;
                if (burn[h - 1] >> v & 1)
                    burn[h] |= 1 << u;
            }
        }
        auto possible = [&](int delay) {
            int cur = 1 << src;
            if (src == dst)
                return delay == 0 || !(burn[delay - 1] >> dst & 1);
            if (burn[delay] >> src & 1)
                return false;
            for (int t = delay + 1; t <= delay + n; ++t) {
                int next = 0;
                for (auto [u, v] : e) {
                    if (cur >> u & 1)
                        next |= 1 << v;
                    if (cur >> v & 1)
                        next |= 1 << u;
                }
                if ((next >> dst & 1) && !(burn[t - 1] >> dst & 1))
                    return true;
                cur = next & ~burn[t];
            }
            return false;
        };
        int best = -1;
        for (int delay = 0; delay <= n + 1; ++delay)
            if (possible(delay))
                best = delay;
        auto s = escape_before_spread(n, e, fire, src, dst);
        ck(bool(s) == (best >= 0));
        if (!s)
            continue;
        ck(s->unbounded == (best > n));
        if (!s->unbounded)
            ck(s->delay == best);
        ck(s->route.front() == src && s->route.back() == dst);
        int delay = s->delay;
        for (size_t i = 0; i < s->route.size(); ++i) {
            int v = s->route[i], time = delay + int(i) - (v == dst);
            if (time >= 0)
                ck(!(burn[time] >> v & 1));
            if (i) {
                int u = s->route[i - 1];
                ck(find(e.begin(), e.end(), pair{max(v, u), min(v, u)}) != e.end());
            }
        }
    }
}
void buses(mt19937 &r) {
    for (int rep = 0; rep < 1500; ++rep) {
        int n = r() % 9, b = r() % 6, k = r() % 5;
        W a(n);
        for (auto &v : a)
            v = r() % 18;
        int best = 1000;
        V lo(b, 1000), hi(b, -1), ct(b);
        auto assign = [&](auto &&self, int i) -> void {
            if (i == n) {
                int x = 0;
                for (int j = 0; j < b; ++j)
                    if (ct[j])
                        x = max(x, hi[j] - lo[j]);
                best = min(x, best);
                return;
            }
            for (int j = 0; j < b; ++j)
                if (ct[j] < k) {
                    int l = lo[j], h = hi[j];
                    lo[j] = min(l, int(a[i]));
                    hi[j] = max(h, int(a[i]));
                    ++ct[j];
                    self(self, i + 1);
                    --ct[j];
                    lo[j] = l;
                    hi[j] = h;
                    if (!ct[j])
                        break;
                }
        };
        assign(assign, 0);
        auto s = passenger_bus_wait(a, b, k);
        ck(bool(s) == (best < 1000));
        if (s) {
            ck(s->wait == unsigned(best) && int(s->groups.size()) <= b);
            V seen(n);
            for (auto &g : s->groups) {
                unsigned l = UINT32_MAX, h = 0;
                ck(int(g.size()) <= k);
                for (int id : g) {
                    ck(!seen[id]++);
                    l = min(l, a[id]);
                    h = max(h, a[id]);
                }
                ck(h - l <= s->wait);
            }
            ck(find(seen.begin(), seen.end(), 0) == seen.end());
        }
    }
}
void streets(mt19937 &r) {
    for (int rep = 0; rep < 1300; ++rep) {
        int n = 1 + r() % 6, m = r() % 8, src = r() % n, dst = r() % n;
        vector<TJoinEdge> e;
        for (int j = 0; j < m; ++j)
            e.push_back({int(r() % n), int(r() % n), int(r() % 6)});
        using S = pair<int, int>;
        priority_queue<S, vector<S>, greater<S>> pq;
        int base = 1 << m;
        V dist(n * base, 10000);
        dist[src * base] = 0;
        pq.push({0, src * base});
        while (!pq.empty()) {
            auto [t, z] = pq.top();
            pq.pop();
            if (t != dist[z])
                continue;
            int u = z / base, mask = z % base;
            for (int j = 0; j < m; ++j) {
                auto [a, b, w] = e[j];
                if (u != a && u != b)
                    continue;
                int v = u == a ? b : a, zz = v * base + (mask | (1 << j));
                if (t + w < dist[zz]) {
                    dist[zz] = t + int(w);
                    pq.push({dist[zz], zz});
                }
            }
        }
        int best = dist[dst * base + base - 1];
        auto s = undirected_street_inspection(n, e, src, dst);
        ck(bool(s) == (best < 10000));
        if (s) {
            ck(s->cost == U(best));
            int u = src, sum = 0, mask = 0;
            for (auto j : s->edges) {
                auto [a, b, w] = e[j];
                ck(u == a || u == b);
                u = u == a ? b : a;
                sum += int(w);
                mask |= 1 << j;
            }
            ck(u == dst && mask == base - 1 && sum == best);
        }
    }
}
void taxis(mt19937 &r) {
    for (int rep = 0; rep < 600; ++rep) {
        int n = r() % 9;
        vector<TaxiAppointment> a(n);
        for (auto &x : a) {
            x = {int(r() % 12), 0, int(r() % 4), int(r() % 3), int(r() % 4), int(r() % 3)};
            x.end = x.begin + 1 + abs(x.pick_x - x.drop_x) + abs(x.pick_y - x.drop_y);
        }
        V ord(n);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int u, int v) { return a[u].begin < a[v].begin; });
        auto ok = [&](int u, int v) {
            return a[u].end + abs(a[u].drop_x - a[v].pick_x) + abs(a[u].drop_y - a[v].pick_y) <=
                   a[v].begin;
        };
        V last;
        int best = n;
        auto assign = [&](auto &&self, int i) -> void {
            if (i == n) {
                best = min(best, int(last.size()));
                return;
            }
            for (size_t j = 0; j < last.size(); ++j)
                if (ok(last[j], ord[i])) {
                    int v = last[j];
                    last[j] = ord[i];
                    self(self, i + 1);
                    last[j] = v;
                }
            if (int(last.size()) < best) {
                last.push_back(ord[i]);
                self(self, i + 1);
                last.pop_back();
            }
        };
        assign(assign, 0);
        auto s = taxi_fleet_chains(a);
        ck(int(s.size()) == best);
        V seen(n);
        for (auto &chain : s)
            for (size_t j = 0; j < chain.size(); ++j) {
                int v = chain[j];
                ck(!seen[v]++);
                if (j)
                    ck(ok(chain[j - 1], v));
            }
        ck(find(seen.begin(), seen.end(), 0) == seen.end());
    }
}
void meeting(mt19937 &r) {
    for (int rep = 0; rep < 3000; ++rep) {
        int n = 1 + r() % 8;
        E edges;
        V start;
        for (int i = 0; i < n; ++i) {
            if (r() % 3 == 0)
                start.push_back(i);
            for (int j = 0; j <= i; ++j)
                if (r() % 3 == 0)
                    edges.emplace_back(i, j);
        }
        V cur;
        for (int x : start)
            cur.push_back(1 << x);
        set<V> seen;
        int ticks = 0, mask = 0;
        while (seen.insert(cur).second) {
            mask = (1 << n) - 1;
            for (int s : cur)
                mask &= s;
            if (mask)
                break;
            for (int &s : cur) {
                int next = 0;
                for (auto [u, v] : edges) {
                    if (s >> u & 1)
                        next |= 1 << v;
                    if (s >> v & 1)
                        next |= 1 << u;
                }
                s = next;
            }
            ++ticks;
        }
        auto s = no_wait_token_meeting(n, edges, start);
        ck(bool(s) == bool(mask));
        if (s)
            ck(s->rounds == ticks && (mask >> s->vertex & 1));
    }
}
void hanoi() {
    for (int n = 0; n <= 4; ++n) {
        int lim = 1;
        for (int i = 0; i < n; ++i)
            lim *= 3;
        vector<V> configs;
        for (int i = 0; i < lim; ++i) {
            V x(n);
            int v = i;
            for (auto &j : x) {
                j = v % 3;
                v /= 3;
            }
            configs.push_back(x);
        }
        for (auto &p : configs) {
            auto d = bfs(p, [&](V x, auto add) {
                int top[3] = {n, n, n};
                for (int i = n; i--;)
                    top[x[i]] = i;
                for (int i = 0; i < 3; ++i)
                    for (int j = 0; j < 3; ++j)
                        if (top[i] < top[j]) {
                            x[top[i]] = j;
                            add(x);
                            x[top[i]] = i;
                        }
            });
            for (auto &q : configs)
                ck(hanoi_configuration_distance(p, q) == U(d[q]));
        }
    }
}
int main() {
    mt19937 r(20261225);
    ring(r);
    frog(r);
    portal(r);
    keys(r);
    spread(r);
    buses(r);
    streets(r);
    taxis(r);
    meeting(r);
    hanoi();
    ck(hanoi_configuration_distance(V(63, 0), V(63, 1)) == (U(1) << 63) - 1);
    V board(200000, -1);
    auto route = portal_die_route(board, 199999);
    ck(route && route->size() == 1 && route->front() == 199999);
    cout << "transport V: " << checks << " checks\n";
}

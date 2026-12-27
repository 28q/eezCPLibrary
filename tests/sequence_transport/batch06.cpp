#include "../../daily/algorithm/LineSokobanTargets.hpp"
#include "../../daily/algorithm/OrderedDualChecklist.hpp"
#include "../../daily/algorithm/CircularBouncingAnts.hpp"
#include "../../daily/algorithm/RobotCollisionSurvivors.hpp"
#include "../../daily/algorithm/LakeDrainCompletion.hpp"
#include "../../daily/algorithm/PriorityBridgeRelay.hpp"
#include "../../daily/algorithm/ParcelPickupDeliveryTour.hpp"
#include "../../daily/algorithm/PricedRoadFuel.hpp"
#include "../../daily/algorithm/RoadRestSkipBudget.hpp"
#include "../../daily/algorithm/RestrictedContainerYard.hpp"
#include <iostream>
#include <queue>
#include <map>
#include <set>
#include <random>
#include <numeric>
#include <cstdlib>
#include <bit>
using namespace std;
using namespace eez::daily;
using V = vector<int>;
using W = vector<uint32_t>;
using U = uint64_t;
using P = pair<int, int>;
long long checks = 0;
void ck(bool x) {
    ++checks;
    if (!x) {
        cerr << "failed " << checks << "\n";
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
void soko(mt19937 &r) {
    for (int n = 1; n <= 8; ++n)
        for (int rep = 0; rep < 110; ++rep) {
            int cfg = int(r() % (1 << n)), target = int(r() % (1 << n));
            V boxes, aim;
            for (int i = 0; i < n; ++i) {
                if (cfg >> i & 1)
                    boxes.push_back(i + 1);
                if (target >> i & 1)
                    aim.push_back(i + 1);
            }
            int best = popcount(unsigned(cfg & target));
            V s = boxes;
            for (int player = 1; player <= n; ++player) {
                int block = player;
                for (int &x : s)
                    if (x == block) {
                        ++block;
                        ++x;
                    }
                int hits = 0;
                for (int x : s)
                    hits += binary_search(aim.begin(), aim.end(), x);
                best = max(best, hits);
            }
            ck(line_sokoban_targets(boxes, aim) == best);
        }
    ck(line_sokoban_targets(V{-1, 1, 5, 11, 15}, V{-4, -3, -2, 6, 7, 15}) == 4);
}
void checklists(mt19937 &r) {
    using I = std::int64_t;
    auto distance = [](P a, P b) {
        I x = I(a.first) - b.first, y = I(a.second) - b.second;
        return U(x * x + y * y);
    };
    for (int rep = 0; rep < 8000; ++rep) {
        int n = 1 + r() % 6, m = r() % 6;
        vector<P> a(n), b(m);
        for (auto &p : a)
            p = {int(r() % 11) - 5, int(r() % 11) - 5};
        for (auto &p : b)
            p = {int(r() % 11) - 5, int(r() % 11) - 5};
        U best = ~U(0);
        V order(n + m);
        fill(order.begin() + n, order.end(), 1);
        do {
            if (order.front() || order.back())
                continue;
            int i = 0, j = 0;
            U cost = 0;
            P prev = a[0];
            for (int k : order) {
                P x = k ? b[j++] : a[i++];
                cost += distance(prev, x);
                prev = x;
            }
            best = min(best, cost);
        } while (next_permutation(order.begin(), order.end()));
        auto ans = ordered_dual_checklist(a, b);
        ck(bool(ans) == (best != ~U(0)));
        if (ans) {
            ck(ans->cost == best && ans->visits.size() == a.size() + b.size());
            ck(ans->visits.front().stream == 0 && ans->visits.back().stream == 0);
            P prev = a[0];
            U cost = 0;
            int i = 0, j = 0;
            for (auto v : ans->visits) {
                ck(v.stream == 0 || v.stream == 1);
                ck(v.index == (v.stream ? j : i));
                P x = v.stream ? b.at(j++) : a.at(i++);
                cost += distance(prev, x);
                prev = x;
            }
            ck(i == n && j == m && cost == best);
        }
    }
    const vector<P> a{{-1000000, -1000000}, {1000000, 1000000}};
    ck(ordered_dual_checklist(a, vector<P>{})->cost == 8000000000000ULL);
    bool limited = false;
    try {
        (void)ordered_dual_checklist(a, a, 1);
    } catch (const length_error &) {
        limited = true;
    }
    ck(limited);
}
void collisions(mt19937 &r) {
    for (int rep = 0; rep < 3800; ++rep) {
        int len = 2 + r() % 12, n = r() % len, t = r() % 32;
        V loc(len), right(n), dir(n), x(n);
        iota(loc.begin(), loc.end(), 0);
        shuffle(loc.begin(), loc.end(), r);
        loc.resize(n);
        W p(loc.begin(), loc.end()), health(n);
        for (int i = 0; i < n; ++i) {
            right[i] = r() % 2;
            dir[i] = 2 * right[i] - 1;
            x[i] = 2 * loc[i];
            health[i] = 1 + r() % 6;
        }
        auto ants = circular_bouncing_ants(len, p, right, t);
        for (int h = 0; h < 2 * t; ++h) {
            for (int i = 0; i < n; ++i)
                x[i] = (x[i] + dir[i] + 2 * len) % (2 * len);
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < i; ++j)
                    if (x[i] == x[j])
                        swap(dir[i], dir[j]);
        }
        for (int i = 0; i < n; ++i)
            ck(x[i] == 2 * int(ants[i]));
        auto robot = robot_collision_survivors(loc, right, health);
        for (int i = 0; i < n; ++i) {
            x[i] = 2 * loc[i];
            dir[i] = 2 * right[i] - 1;
        }
        for (int h = 0; h <= 2 * len; ++h) {
            for (int i = 0; i < n; ++i)
                if (health[i])
                    x[i] += dir[i];
            for (int i = 0; i < n; ++i)
                if (health[i])
                    for (int j = 0; j < i; ++j)
                        if (health[j] && x[i] == x[j]) {
                            if (health[i] > health[j]) {
                                --health[i];
                                health[j] = 0;
                            } else if (health[j] > health[i]) {
                                --health[j];
                                health[i] = 0;
                            } else
                                health[i] = health[j] = 0;
                        }
        }
        ck(health == robot);
    }
}
void lakes(mt19937 &r) {
    for (int rep = 0; rep < 6000; ++rep) {
        int n = 1 + r() % 5, d = r() % 10, p = r() % (1 << n), q = r() % (1 << n);
        V a(n), b(n), days(d);
        for (int i = 0; i < n; ++i) {
            a[i] = p >> i & 1;
            b[i] = q >> i & 1;
        }
        for (auto &x : days)
            x = r() % 2 ? int(r() % n) : -1;
        set<int> cur{p};
        for (int x : days) {
            set<int> next;
            for (int m : cur)
                if (x < 0) {
                    next.insert(m);
                    for (int i = 0; i < n; ++i)
                        if (m >> i & 1)
                            next.insert(m ^ (1 << i));
                } else if (!(m >> x & 1))
                    next.insert(m | (1 << x));
            cur.swap(next);
        }
        auto s = lake_drain_completion(a, b, days);
        ck(bool(s) == cur.count(q));
        if (s) {
            int m = p;
            for (int i = 0; i < d; ++i)
                if (days[i] >= 0) {
                    ck(!(m >> days[i] & 1));
                    m |= 1 << days[i];
                } else if ((*s)[i] >= 0) {
                    ck(m >> (*s)[i] & 1);
                    m ^= 1 << (*s)[i];
                }
            ck(m == q);
        }
    }
}
void bridges(mt19937 &r) {
    for (int rep = 0; rep < 1800; ++rep) {
        int n = r() % 10, k = r() % 7;
        vector<BridgeCarrier> w(k);
        for (auto &x : w)
            x = {unsigned(r() % 5), unsigned(r() % 5), unsigned(r() % 5), unsigned(r() % 5)};
        auto p = priority_bridge_relay(n, w);
        ck(bool(p) == (!n || k));
        if (!p)
            continue;
        V side(k), ready(k);
        int t = 0, free = n, ret = 0;
        vector<pair<int, bool>> seq;
        while (ret < n) {
            int pick = -1;
            for (int v = 0; v < k; ++v)
                if (ready[v] <= t && (free || side[v])) {
                    auto rank = [&](int u) { return tuple{side[u], w[u].outward + w[u].inward, u}; };
                    if (pick < 0 || rank(v) > rank(pick))
                        pick = v;
                }
            if (pick < 0) {
                ++t;
                continue;
            }
            int v = pick;
            seq.emplace_back(v, side[v]);
            if (!side[v]) {
                --free;
                t += int(w[v].outward);
                ready[v] = t + int(w[v].pickup);
            } else {
                ++ret;
                t += int(w[v].inward);
                ready[v] = t + int(w[v].unload);
            }
            side[v] ^= 1;
        }
        ck(p->final_arrival == U(t) && seq == p->crossings);
    }
}
void parcels(mt19937 &r) {
    for (int rep = 0; rep < 800; ++rep) {
        int n = r() % 5, k = r() % 5, start = int(r() % 9) - 4, goal = int(r() % 9) - 4;
        vector<P> a(n);
        for (auto &[x, y] : a) {
            x = int(r() % 11) - 5;
            y = int(r() % 11) - 5;
        }
        int best = 99999;
        V state(n);
        auto walk = [&](auto &&self, int pos, int load, int steps, int cost) -> void {
            if (steps == 2 * n) {
                best = min(best, cost + abs(pos - goal));
                return;
            }
            for (int i = 0; i < n; ++i)
                if ((state[i] == 0 && load < k) || state[i] == 1) {
                    int x = state[i] ? a[i].second : a[i].first;
                    int add = state[i] ? -1 : 1;
                    ++state[i];
                    self(self, x, load + add, steps + 1, cost + abs(pos - x));
                    --state[i];
                }
        };
        walk(walk, start, 0, 0, 0);
        auto p = parcel_pickup_delivery_tour(a, start, goal, k);
        ck(bool(p) == (best != 99999));
        if (p) {
            int load = 0, pos = start, total = 0;
            for (auto [i, drop] : p->visits) {
                ck(drop ? state[i] == 1 : state[i] == 0);
                ++state[i];
                load += drop ? -1 : 1;
                ck(load >= 0 && load <= k);
                int x = drop ? a[i].second : a[i].first;
                total += abs(x - pos);
                pos = x;
            }
            ck(total + abs(pos - goal) == best && p->distance == U(best));
        }
    }
}
void fuel(mt19937 &r) {
    using S = pair<unsigned, unsigned>;
    for (int rep = 0; rep < 4000; ++rep) {
        unsigned goal = r() % 11, cap = r() % 8, init = r() % (cap + 1);
        int n = r() % 10;
        vector<S> s;
        V cheap(goal + 1, 999);
        for (int i = 0; i < n; ++i) {
            unsigned x = r() % (goal + 1), c = r() % 13;
            s.emplace_back(x, c);
            cheap[x] = min(cheap[x], int(c));
        }
        V dp(cap + 1, 9999);
        dp[init] = 0;
        for (unsigned i = 0; i < goal; ++i) {
            V next(cap + 1, 9999);
            for (unsigned x = 0; x <= cap; ++x)
                if (dp[x] < 9999) {
                    for (unsigned buy = 0; buy + x <= cap; ++buy) {
                        if (buy && cheap[i] == 999)
                            break;
                        if (x + buy)
                            next[x + buy - 1] = min(next[x + buy - 1], dp[x] + int(buy) * cheap[i]);
                    }
                }
            dp.swap(next);
        }
        int best = *min_element(dp.begin(), dp.end());
        auto sol = priced_road_fuel(goal, cap, init, s);
        ck(bool(sol) == (best < 9999));
        if (sol) {
            int cur = 0, f = init, cost = 0;
            for (auto [id, buy] : sol->at_station) {
                auto [x, c] = s[id];
                f -= int(x) - cur;
                ck(f >= 0);
                f += int(buy);
                ck(f <= int(cap));
                cost += int(buy * c);
                cur = x;
            }
            ck(f >= int(goal) - cur && cost == best && sol->cost == U(best));
        }
    }
}
void rests(mt19937 &r) {
    for (int rep = 0; rep < 3400; ++rep) {
        int n = r() % 10;
        unsigned period = 1 + r() % 7, deadline = r() % 55;
        W a(n);
        for (auto &x : a)
            x = r() % 8;
        int best = 100;
        for (int m = 0; m < (1 << max(0, n - 1)); ++m) {
            unsigned time = 0;
            for (int i = 0; i < n; ++i) {
                time += a[i];
                if (i + 1 < n && !(m >> i & 1))
                    while (time % period)
                        ++time;
            }
            if (time <= deadline)
                best = min(best, popcount(unsigned(m)));
        }
        auto s = road_rest_skip_budget(a, period, deadline);
        ck(bool(s) == (best < 100));
        if (s)
            ck(*s == best);
    }
}
void yards(mt19937 &r) {
    using S = vector<V>;
    for (int rep = 0; rep < 1600; ++rep) {
        int k = 1 + r() % 4, h = r() % 4, n = r() % (min(8, k * h) + 1);
        S p(k);
        V labels(n);
        iota(labels.begin(), labels.end(), 0);
        shuffle(labels.begin(), labels.end(), r);
        for (int x : labels) {
            int i = 0;
            do {
                i = r() % k;
            } while (int(p[i].size()) == h);
            p[i].push_back(x);
        }
        auto locate = [&](const S &s, int v) {
            for (int i = 0; i < k; ++i)
                if (find(s[i].begin(), s[i].end(), v) != s[i].end())
                    return i;
            return -1;
        };
        deque<S> q{p};
        map<S, int> d{{p, 0}};
        S empty(k);
        while (!q.empty()) {
            auto x = q.front();
            q.pop_front();
            int want = 0, where;
            while (want < n && (where = locate(x, want)) == -1)
                ++want;
            if (want == n)
                continue;
            auto add = [&](S y, int extra) {
                int val = d[x] + extra;
                auto [it, newone] = d.emplace(y, val);
                if (newone || it->second > val) {
                    it->second = val;
                    if (extra)
                        q.push_back(y);
                    else
                        q.push_front(y);
                }
            };
            if (x[where].back() == want) {
                auto y = x;
                y[where].pop_back();
                add(y, 0);
            } else
                for (int j = 0; j < k; ++j)
                    if (j != where && int(x[j].size()) < h) {
                        auto y = x;
                        y[j].push_back(y[where].back());
                        y[where].pop_back();
                        add(y, 1);
                    }
        }
        auto s = restricted_container_yard(p, h);
        ck(bool(s) == d.count(empty));
        if (s) {
            ck(int(s->size()) == d[empty]);
            auto y = p;
            int j = 0;
            for (int want = 0; want < n; ++want) {
                int where = locate(y, want);
                while (y[where].back() != want) {
                    auto [u, v] = s->at(j++);
                    ck(u == where && v != u && int(y[v].size()) < h);
                    y[v].push_back(y[u].back());
                    y[u].pop_back();
                }
                y[where].pop_back();
            }
            ck(j == int(s->size()));
        }
    }
}
int main() {
    mt19937 r(20261225);
    soko(r);
    checklists(r);
    collisions(r);
    lakes(r);
    bridges(r);
    parcels(r);
    fuel(r);
    rests(r);
    yards(r);
    ck(priced_road_fuel(UINT32_MAX, UINT32_MAX, 0, vector<pair<unsigned, unsigned>>{{0, UINT32_MAX}})
           ->cost == U(UINT32_MAX) * UINT32_MAX);
    ck(circular_bouncing_ants(1, W{0}, V{0}, UINT64_MAX) == W{0});
    cout << "transport VI: " << checks << " checks\n";
}

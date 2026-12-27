#include "../../daily/algorithm/WindAssistedVoyage.hpp"
#include "../../daily/algorithm/BusyRobotCommands.hpp"
#include "../../daily/algorithm/TrainSpeedEnvelope.hpp"
#include "../../daily/algorithm/BrickLadderClimb.hpp"
#include "../../daily/algorithm/ReturningWorkerDispatch.hpp"
#include "../../daily/algorithm/LineCascadeRadius.hpp"
#include "../../daily/algorithm/GuardStackMargin.hpp"
#include "../../daily/algorithm/SunChargeWalk.hpp"
#include "../../daily/algorithm/RoundRobinTickets.hpp"
#include "../../daily/algorithm/TreeGateRace.hpp"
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

void wind(mt19937 &r) {
    for (int it = 0; it < 500; ++it) {
        int n = 1 + r() % 5, x = int(r() % 9) - 4, y = int(r() % 9) - 4;
        string w;
        for (int i = 0; i < n; i++)
            w += "UDLR"[r() % 4];
        optional<I> v;
        set<E> s{{0, 0}};
        int maxT = (abs(x) + abs(y) + 1) * n;
        for (int t = 0; t <= maxT && !v; ++t) {
            if (s.contains({x, y})) {
                v = t;
                break;
            }
            auto c = w[t % n];
            int dx = (c == 'R') - (c == 'L'), dy = (c == 'U') - (c == 'D');
            set<E> b;
            for (auto [a, z] : s)
                for (auto [p, q] : {E{0, 0}, E{0, 1}, E{0, -1}, E{1, 0}, E{-1, 0}})
                    b.emplace(a + dx + p, z + dy + q);
            s.swap(b);
        }
        ok(wind_assisted_voyage(0, 0, x, y, w) == v);
    }
}
void transport(mt19937 &r) {
    for (int it = 0; it < 3500; ++it) {
        int n = 1 + r() % 7;
        vector<U> tm;
        V target;
        U last = 0;
        for (int i = 0; i < n; ++i) {
            last += 1 + r() % 3;
            tm.push_back(last);
            target.push_back(int(r() % 17) - 8);
        }
        int pos = 0, want = 0, idx = -1;
        vector<bool> answer(n);
        for (U t = 0; t <= last + 20; ++t) {
            if (idx >= 0 && pos == target[idx])
                answer[idx] = true;
            if (idx + 1 < n && tm[idx + 1] == t) {
                ++idx;
                if (pos == want)
                    want = target[idx];
                if (pos == target[idx])
                    answer[idx] = true;
            }
            pos += (want > pos) - (want < pos);
        }
        ok(busy_robot_commands(tm, target) == answer);
        vector<uint32_t> d(n), v(n);
        int total = 0;
        for (int i = 0; i < n; i++) {
            d[i] = 1 + r() % 4;
            total += d[i];
            v[i] = r() % 6;
        }
        V cap(2 * total + 1, 20);
        cap[0] = cap.back() = 0;
        int off = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j <= 2 * int(d[i]); ++j)
                cap[off + j] = min(cap[off + j], 2 * int(v[i]));
            off += 2 * d[i];
        }
        V dp(25, -100000);
        dp[0] = 0;
        for (int j = 1; j <= 2 * total; ++j) {
            V nd(25, -100000);
            for (int a = 0; a <= cap[j - 1]; ++a)
                for (int b = max(0, a - 1); b <= min(cap[j], a + 1); ++b)
                    nd[b] = max(nd[b], dp[a] + a + b);
            dp.swap(nd);
        }
        ok(2 * train_speed_envelope(d, v) == unsigned(dp[0]));
        V h(n);
        for (int &x : h)
            x = int(r() % 20) - 10;
        int br = r() % 15, ld = r() % 4, far = 0;
        for (int m = 0; m < 1 << (n - 1); ++m)
            if (popcount(unsigned(m)) <= ld) {
                int cash = br, i = 0;
                for (; i + 1 < n; i++) {
                    if (!(m >> i & 1))
                        cash -= max(0, h[i + 1] - h[i]);
                    if (cash < 0)
                        break;
                }
                far = max(far, i);
            }
        auto plan = brick_ladder_climb(h, br, ld);
        ok(plan.furthest == far && int(plan.ladder_edges.size()) <= ld);
        int cost = 0;
        for (int i = 0; i < far; ++i)
            if (!binary_search(plan.ladder_edges.begin(), plan.ladder_edges.end(), i))
                cost += max(0, h[i + 1] - h[i]);
        ok(cost <= br);
        V sun(n);
        for (int &a : sun)
            a = r() % 2;
        int bat = r() % 5, capacity = r() % 5;
        int fur = 0;
        for (int m = 0; m < 1 << n; ++m) {
            int b = bat, a = capacity;
            int i = 0;
            for (; i < n; ++i)
                if (m >> i & 1) {
                    if (!b)
                        break;
                    --b;
                    if (sun[i])
                        a = min(capacity, a + 1);
                } else {
                    if (!a)
                        break;
                    --a;
                }
            fur = max(fur, i);
        }
        auto u = sun_charge_walk(sun, bat, capacity);
        ok(u.reached == fur && int(u.use_battery.size()) == fur);
        for (int i = 0, a = capacity; i < fur; i++) {
            if (u.use_battery[i]) {
                ok(--bat >= 0);
                if (sun[i])
                    a = min(capacity, a + 1);
            } else
                ok(--a >= 0);
        }
        vector<uint32_t> need(n);
        queue<int> q;
        for (int i = 0; i < n; ++i) {
            need[i] = r() % 8;
            if (need[i])
                q.push(i);
        }
        auto cnt = need;
        vector<U> done(n);
        U t = 0;
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            ++t;
            if (--cnt[v])
                q.push(v);
            else
                done[v] = t;
        }
        ok(round_robin_tickets(need) == done);
        V par(n, -1), value(n);
        for (int i = 0; i < n; ++i) {
            if (i)
                par[i] = r() % i;
            value[i] = int(r() % 15) - 7;
        }
        int bob = r() % n;
        V back;
        for (int u = bob; u >= 0; u = par[u])
            back.push_back(u);
        I best = numeric_limits<I>::min();
        for (int k = 0; k < n; ++k)
            if (find(par.begin(), par.end(), k) == par.end()) {
                V path;
                for (int u = k; u >= 0; u = par[u])
                    path.push_back(u);
                reverse(path.begin(), path.end());
                I score = 0;
                for (int i = 0; i < int(path.size()); ++i) {
                    auto it = find(back.begin(), back.end(), path[i]);
                    if (it == back.end() || it - back.begin() > i)
                        score += 2 * value[path[i]];
                    else if (it - back.begin() == i)
                        score += value[path[i]];
                }
                best = max(best, score);
            }
        auto gate = tree_gate_race(par, value, bob);
        ok(gate.reward_twice == best && gate.path.front() == 0 &&
           find(par.begin(), par.end(), gate.path.back()) == par.end());
    }
}
void dispatch(mt19937 &r) {
    for (int it = 0; it < 10000; ++it) {
        int n = r() % 10, m = r() % 13;
        U time = 0;
        vector<ReturningWorkerRequest> jobs;
        vector<U> free(n), received(n);
        V who;
        for (int j = 0; j < m; ++j) {
            time += r() % 4;
            U amount = r() % 7, d = r() % 10;
            jobs.push_back({time, amount, d});
            int v = -1;
            for (int k = 0; k < n; ++k)
                if (free[k] <= time) {
                    v = k;
                    break;
                }
            who.push_back(v);
            if (v >= 0) {
                received[v] += amount;
                free[v] = time + d;
            }
        }
        auto ans = returning_worker_dispatch(n, jobs);
        ok(ans.recipient == who && ans.received == received);
    }
    const U max = ~U(0);
    auto a = returning_worker_dispatch(
        1, vector<ReturningWorkerRequest>{{0, 2, max}, {max, 3, 0}, {max, 4, 1}, {max, 5, 0}});
    ok(a.received == vector<U>{9} && (a.recipient == V{0, 0, 0, -1}));
    bool overflow = false;
    try {
        (void)returning_worker_dispatch(1, vector<ReturningWorkerRequest>{{0, max, 0}, {0, 1, 0}});
    } catch (const overflow_error &) {
        overflow = true;
    }
    ok(overflow);
}
void cascade() {
    for (int mask = 0; mask < 1 << 10; ++mask) {
        V x;
        for (int i = 0; i < 10; i++)
            if (mask >> i & 1)
                x.push_back(i);
        int ans = 0;
        if (x.size() >= 2) {
            bool found = false;
            for (int p = 0; !found; ++p)
                for (int c = 2 * x.front(); c <= 2 * x.back(); ++c) {
                    V cur{c}, seen(x.size());
                    for (int pow = p; pow >= 0 && !cur.empty(); pow -= 2) {
                        V nx;
                        for (int i = 0; i < int(x.size()); ++i)
                            if (!seen[i])
                                for (int j : cur)
                                    if (abs(j - 2 * x[i]) <= pow) {
                                        seen[i] = 1;
                                        nx.push_back(2 * x[i]);
                                        break;
                                    }
                        cur.swap(nx);
                    }
                    if (all_of(seen.begin(), seen.end(), [](int x) { return x != 0; })) {
                        ans = p;
                        found = true;
                        break;
                    }
                }
        }
        ok(line_cascade_radius_twice(x) == ans);
    }
}
void stack_cases(mt19937 &r) {
    for (int it = 0; it < 1100; ++it) {
        int n = 1 + r() % 7;
        vector<GuardCrate> c(n);
        for (auto &x : c)
            x = {uint32_t(r() % 5), uint32_t(r() % 7), uint32_t(r() % 10)};
        int req = 1 + r() % 19;
        V p(n);
        iota(p.begin(), p.end(), 0);
        int m = -1;
        do {
            int h = 0, w = 0, margin = 999;
            for (int i : p) {
                margin = min(margin, int(c[i].strength) - w);
                h += c[i].height;
                w += c[i].weight;
                if (h >= req)
                    m = max(m, margin);
            }
        } while (next_permutation(p.begin(), p.end()));
        auto g = guard_stack_margin(c, req);
        ok((g ? int(g->margin) : -1) == m);
        if (g) {
            int ww = 0, hh = 0, rem = 999;
            set<int> s;
            for (auto it = g->bottom_to_top.rbegin(); it != g->bottom_to_top.rend(); ++it) {
                ok(s.insert(*it).second);
                rem = min(rem, int(c[*it].strength) - ww);
                hh += c[*it].height;
                ww += c[*it].weight;
            }
            ok(hh >= req && rem == m);
        }
    }
}
int main() {
    mt19937 r(1810);
    wind(r);
    transport(r);
    dispatch(r);
    cascade();
    stack_cases(r);
    cout << "transport X: " << checks << " checks\n";
}

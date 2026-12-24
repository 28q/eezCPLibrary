#include "../../daily/algorithm/LineHarvestBudget.hpp"
#include "../../daily/algorithm/BicycleSwitchRoute.hpp"
#include "../../daily/algorithm/TwoCurrencyCommute.hpp"
#include "../../daily/algorithm/RoadSignRemoval.hpp"
#include "../../daily/algorithm/WeightLimitedBridgeQueue.hpp"
#include "../../daily/algorithm/PriorityTurnstile.hpp"
#include "../../daily/algorithm/TreeQuarantineCut.hpp"
#include "../../daily/algorithm/ReflectingRobotAnnihilation.hpp"
#include "../../daily/algorithm/SwitchLitRoomAccess.hpp"
#include "../../daily/algorithm/AirportGateDocking.hpp"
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

void lines(mt19937 &r) {
    for (int it = 0; it < 2700; ++it) {
        int n = 1 + r() % 8;
        V x(n);
        vector<uint32_t> w(n);
        for (int &i : x)
            i = int(r() % 13) - 6;
        sort(x.begin(), x.end());
        for (auto &i : w)
            i = r() % 7;
        int s = int(r() % 13) - 6, K = r() % 12;
        U best = 0;
        for (int a = -6; a <= 6; ++a)
            for (int b = a; b <= 6; ++b) {
                int l = min(a, s), rr = max(b, s);
                if (min(abs(s - l), abs(s - rr)) + rr - l > K)
                    continue;
                U c = 0;
                for (int i = 0; i < n; i++)
                    if (l <= x[i] && x[i] <= rr)
                        c += w[i];
                best = max(best, c);
            }
        auto v = line_harvest_budget(x, w, s, K);
        ok(v.amount == best);
        U a = 0;
        for (int i = v.first; i < v.last; i++)
            a += w[i];
        ok(a == v.amount);
        for (int i = 0; i < n; ++i)
            x[i] = i * 2;
        int del = r() % n, len = 2 * n;
        auto sign = road_sign_removal(x, w, len, del);
        U opt = ~U(0);
        for (int m = 1; m < 1 << n; m += 2) {
            if (n - popcount(unsigned(m)) > del)
                continue;
            U t = 0, mult = 0;
            for (int i = 0; i < n; ++i) {
                if (m >> i & 1)
                    mult = w[i];
                t += 2 * mult;
            }
            opt = min(opt, t);
        }
        ok(sign.time == opt && int(sign.kept.size()) >= n - del);
        U cnt = 0;
        for (int i = 0; i < int(sign.kept.size()); ++i) {
            int j = sign.kept[i], to = (i + 1 < int(sign.kept.size()) ? x[sign.kept[i + 1]] : len);
            cnt += w[j] * (to - x[j]);
        }
        ok(cnt == opt);
        int duration = 1 + r() % 5, lim = r() % 13;
        auto bridge = weight_limited_bridge_queue(w, duration, lim);
        if (*max_element(w.begin(), w.end()) > unsigned(lim))
            ok(!bridge);
        else {
            vector<U> time;
            for (U tm = 0; time.size() < w.size(); ++tm) {
                U sum = w[time.size()];
                for (size_t i = 0; i < time.size(); ++i)
                    if (time[i] > tm)
                        sum += w[i];
                if (sum <= unsigned(lim))
                    time.push_back(tm + duration);
            }
            ok(bridge && *bridge == time);
        }
        V dirs(n);
        vector<U> arr(n), done(n, 999);
        for (int i = 0; i < n; ++i) {
            arr[i] = r() % 11;
            dirs[i] = r() % 2;
        }
        int pref = r() % 2, last = -1, served = 0;
        for (U time = 0; served < n; ++time) {
            int id = -1;
            for (int j = 0; j < n; ++j)
                if (done[j] == 999 && arr[j] <= time) {
                    auto key = [&](int u) {
                        return tuple{dirs[u] != (last < 0 ? pref : last), arr[u], u};
                    };
                    if (id < 0 || key(j) < key(id))
                        id = j;
                }
            if (id < 0)
                last = -1;
            else {
                last = dirs[id];
                done[id] = time;
                served++;
            }
        }
        ok(priority_turnstile(arr, dirs, pref) == done);
        int Gs = 1 + r() % 7;
        V gates(n);
        for (int &v : gates)
            v = r() % (Gs + 1);
        function<int(int, int)> g = [&](int j, int used) {
            if (j == n)
                return n;
            int top = j;
            for (int a = 1; a <= gates[j]; ++a)
                if (!(used >> a & 1))
                    top = max(top, g(j + 1, used | 1 << a));
            return top;
        };
        auto gate = airport_gate_docking(Gs, gates);
        ok(int(gate.size()) == g(0, 0));
        set<int> uniq;
        for (int i = 0; i < int(gate.size()); ++i)
            ok(0 < gate[i] && gate[i] <= gates[i] && uniq.insert(gate[i]).second);
    }
}
void graphs(mt19937 &r) {
    for (int it = 0; it < 1500; ++it) {
        int n = 1 + r() % 6, s = r() % n, t = r() % n;
        vector<vector<BicycleRoad>> g(n);
        vector<vector<CoinRoad>> cg(n);
        vector<uint32_t> rate(n);
        vector<CoinExchange> ex(n);
        G walk(n), light(n);
        V on(n);
        for (int i = 0; i < n; ++i) {
            rate[i] = r() % 5;
            ex[i] = {uint32_t(r() % 4), uint32_t(r() % 7)};
            on[i] = r() % 3 == 0;
            for (int j = 0; j < n; ++j) {
                if (r() % 4 == 0) {
                    g[i].push_back({j, uint32_t(r() % 5)});
                    cg[i].push_back({j, uint32_t(r() % 4), uint32_t(r() % 7)});
                    walk[i].push_back(j);
                }
                if (r() % 5 == 0)
                    light[i].push_back(j);
            }
        }
        constexpr int inf = 100000;
        G dist(n, V(n, inf));
        dist[s][s] = 0;
        for (int h = 0; h < n * n; ++h) {
            bool change = false;
            for (int v = 0; v < n; ++v)
                for (int f = 0; f < n; ++f)
                    if (dist[v][f] != inf) {
                        auto relax = [&](int &d, int z) {
                            if (z < d) {
                                d = z;
                                change = true;
                            }
                        };
                        relax(dist[v][v], dist[v][f]);
                        for (auto e : g[v])
                            relax(dist[e.to][f], dist[v][f] + int(e.length * rate[f]));
                    }
            if (!change)
                break;
        }
        int val = *min_element(dist[t].begin(), dist[t].end());
        ok(bicycle_switch_route(g, rate, s, t).value_or(inf) == unsigned(val));
        int init = r() % 15, cc = 40;
        G dm(n, V(cc + 1, inf));
        dm[s][init] = 0;
        for (int h = 0; h < n * (cc + 1); ++h) {
            bool go = false;
            for (int v = 0; v < n; ++v)
                for (int b = 0; b <= cc; ++b)
                    if (dm[v][b] < inf) {
                        auto set = [&](int &d, int z) {
                            if (z < d) {
                                d = z;
                                go = true;
                            }
                        };
                        set(dm[v][min(cc, b + int(ex[v].gain))], dm[v][b] + int(ex[v].minutes));
                        for (auto e : cg[v])
                            if (unsigned(b) >= e.coins)
                                set(dm[e.to][b - e.coins], dm[v][b] + int(e.minutes));
                    }
            if (!go)
                break;
        }
        auto commute = two_currency_commute(cg, ex, s, init);
        for (int v = 0; v < n; ++v)
            ok(commute[v].value_or(inf) == unsigned(*min_element(dm[v].begin(), dm[v].end())));
        vector<bool> lit(on.begin(), on.end()), seen(n);
        for (int h = 0; h < 2 * n + 2; ++h) {
            if (lit[s])
                seen[s] = true;
            for (int i = 0; i < n; i++)
                if (seen[i]) {
                    for (int j : walk[i])
                        if (lit[j])
                            seen[j] = true;
                    for (int j : light[i])
                        lit[j] = true;
                }
        }
        auto access = switch_lit_room_access(walk, light, on, s);
        ok(access.entered == seen && access.lit == lit);
    }
}
void other(mt19937 &r) {
    for (int it = 0; it < 2500; ++it) {
        int n = 1 + r() % 9;
        V p(n, -1), inf(n);
        vector<uint32_t> w(n);
        for (int i = 0; i < n; ++i) {
            if (i)
                p[i] = r() % i;
            inf[i] = r() % 4 == 0;
            w[i] = r() % 8;
        }
        int val = 999;
        for (int m = 0; m < 1 << n; m += 2) {
            int c = 0;
            V safe(n);
            for (int i = 0; i < n; ++i) {
                safe[i] = i > 0 && (safe[p[i]] || (m >> i & 1));
                if (m >> i & 1)
                    c += w[i];
                if (!safe[i] && inf[i])
                    c = 999;
            }
            val = min(val, c);
        }
        auto q = tree_quarantine_cut(p, w, inf);
        ok((q ? int(q->cost) : 999) == val);
        if (q) {
            V off(n);
            U c = 0;
            for (int v : q->detached) {
                off[v] = 1;
                c += w[v];
            }
            ok(c == q->cost);
            for (int i = 0; i < n; ++i) {
                if (i)
                    off[i] |= off[p[i]];
                ok(!inf[i] || off[i]);
            }
        }
        int width = 2 + r() % 14;
        V pos, dir;
        for (int i = 1; i < width; ++i)
            if (r() % 2) {
                pos.push_back(i);
                dir.push_back(r() % 2);
            }
        V x = pos, v = dir;
        vector<I> a(x.size(), -1);
        for (int tm = 1; tm <= 4 * width; ++tm) {
            map<int, V> at;
            for (int i = 0; i < int(x.size()); ++i)
                if (a[i] < 0) {
                    if (x[i] == 0)
                        v[i] = 1;
                    if (x[i] == width)
                        v[i] = 0;
                    x[i] += v[i] ? 1 : -1;
                    at[x[i]].push_back(i);
                }
            for (auto &[cell, ids] : at) {
                (void)cell;
                if (ids.size() == 2)
                    for (int i : ids)
                        a[i] = tm;
            }
        }
        ok(reflecting_robot_annihilation(width, pos, dir) == a);
    }
}
int main() {
    mt19937 r(199);
    lines(r);
    graphs(r);
    other(r);
    cout << "transport IX: " << checks << " checks\n";
}

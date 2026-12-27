#include "../../daily/algorithm/TideCauseway.hpp"
#include "../../daily/algorithm/RiverStoneRemovals.hpp"
#include "../../daily/algorithm/FlightCouponItinerary.hpp"
#include "../../daily/algorithm/TwoBankFerryQueue.hpp"
#include "../../daily/algorithm/ToadFrogExchange.hpp"
#include "../../daily/algorithm/TreeQuotaExcursion.hpp"
#include "../../daily/algorithm/SnowBootWalk.hpp"
#include "../../daily/algorithm/RaceCarCommands.hpp"
#include "../../daily/algorithm/RoadLaneChanges.hpp"
#include "../../daily/algorithm/HomeJumpExcursion.hpp"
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

void road(mt19937 &r) {
    for (int it = 0; it < 3000; ++it) {
        int n = 1 + r() % 8, k = r() % 6, L = r() % 10;
        V dep(n);
        for (int &d : dep)
            d = r() % 10;
        int period = max(1, 2 * k);
        G z(n + 2, V(period));
        vector<E> qq{{0, 0}};
        z[0][0] = 1;
        for (size_t i = 0; i < qq.size(); ++i) {
            auto [x, h] = qq[i];
            int ph = (h + 1) % period;
            for (int y = x; y <= min(x + 1, n + 1); ++y)
                if ((y == 0 || y == n + 1 || dep[y - 1] + min(ph, period - ph) <= L) && !z[y][ph]) {
                    z[y][ph] = 1;
                    qq.emplace_back(y, ph);
                }
        }
        ok(tide_causeway(dep, k, L) == (accumulate(z.back().begin(), z.back().end(), 0) > 0));
        int len = 2 + r() % 19;
        V st;
        for (int i = 1; i < len; i++)
            if (r() % 3 == 0 && st.size() < 11)
                st.push_back(i);
        shuffle(st.begin(), st.end(), r);
        int rem = r() % (st.size() + 1);
        int optimum = 0;
        for (unsigned m = 0; m < 1u << st.size(); ++m)
            if (popcount(m) <= rem) {
                V g{0, len};
                for (int i = 0; i < int(st.size()); ++i)
                    if (!(m >> i & 1))
                        g.push_back(st[i]);
                sort(g.begin(), g.end());
                int gap = len;
                for (int i = 1; i < int(g.size()); ++i)
                    gap = min(gap, g[i] - g[i - 1]);
                optimum = max(optimum, gap);
            }
        auto x = river_stone_removals(len, st, rem);
        ok(x.min_gap == optimum && int(x.removed.size()) <= rem);
        set<int> bomb(x.removed.begin(), x.removed.end());
        V keep{0, len};
        for (int i = 0; i < int(st.size()); ++i)
            if (!bomb.contains(i))
                keep.push_back(st[i]);
        sort(keep.begin(), keep.end());
        for (int i = 1; i < int(keep.size()); ++i)
            ok(keep[i] - keep[i - 1] >= x.min_gap);
        int b = 1 + r() % 6;
        vector<SnowBoot> boots;
        for (int i = 0; i < b; ++i)
            boots.push_back({int(r() % 10), int(r() % 5)});
        G reach(b, V(n));
        if (boots[0].depth >= dep[0])
            reach[0][0] = 1;
        int best = b;
        for (int j = 0; j < b; ++j)
            for (int i = 0; i < n; ++i)
                if (reach[j][i]) {
                    if (i == n - 1)
                        best = min(best, j);
                    for (int x = i + 1; x <= min(n - 1, i + boots[j].step); ++x)
                        if (dep[x] <= boots[j].depth)
                            reach[j][x] = 1;
                    for (int h = j + 1; h < b; ++h)
                        if (dep[i] <= boots[h].depth)
                            reach[h][i] = 1;
                }
        auto snow = snow_boot_walk(dep, boots);
        ok(snow.value_or(b) == best);
        int lanes = 1 + r() % 4, start = r() % lanes;
        V mask(n);
        for (auto &v : mask)
            v = r() % (1 << lanes);
        int num = n * lanes;
        V d(num, 999);
        if (!(mask[0] >> start & 1))
            d[start] = 0;
        for (int z = 0; z < num; ++z)
            for (int i = 0; i < n; i++)
                for (int a = 0; a < lanes; ++a)
                    if (d[i * lanes + a] < 999) {
                        for (int b = 0; b < lanes; b++)
                            if (!(mask[i] >> b & 1))
                                d[i * lanes + b] = min(d[i * lanes + b], 1 + d[i * lanes + a]);
                        if (i + 1 < n && !(mask[i + 1] >> a & 1))
                            d[(i + 1) * lanes + a] = min(d[(i + 1) * lanes + a], d[i * lanes + a]);
                    }
        int val = *min_element(d.end() - lanes, d.end());
        ok(road_lane_changes(mask, lanes, start).value_or(999) == val);
        int f = 1 + r() % 8, back = 1 + r() % 8, target = r() % 26;
        V ban;
        set<int> blocked;
        for (int j = 0; j <= 28; ++j)
            if (r() % 12 == 0) {
                ban.push_back(j);
                blocked.insert(j);
            }
        vector<E> queue;
        map<E, int> path;
        if (!blocked.contains(0)) {
            path[{0, 0}] = 0;
            queue.emplace_back(0, 0);
        }
        for (size_t j = 0; j < queue.size(); ++j) {
            auto [p, last] = queue[j];
            for (int sign : {1, -1}) {
                int nx = p + (sign == 1 ? f : -back);
                if (nx < 0 || nx > 220 || blocked.contains(nx) || (last && sign == -1))
                    continue;
                E state{nx, sign == -1};
                if (path.emplace(state, path[queue[j]] + 1).second)
                    queue.push_back(state);
            }
        }
        int shortest = 999;
        for (int v : {0, 1})
            if (path.contains({target, v}))
                shortest = min(shortest, path[{target, v}]);
        ok(home_jump_excursion(f, back, target, ban).value_or(999) == shortest);
    }
}
void flight(mt19937 &r) {
    for (int it = 0; it < 1700; ++it) {
        int n = 1 + r() % 4, m = r() % 8, s = r() % n;
        vector<E> fl;
        for (int i = 0; i < m; ++i)
            fl.emplace_back(r() % n, r() % n);
        V perm(m);
        iota(perm.begin(), perm.end(), 0);
        optional<V> best;
        do {
            V w{s};
            for (int i : perm) {
                if (fl[i].first != w.back())
                    break;
                w.push_back(fl[i].second);
            }
            if (int(w.size()) == m + 1 && (!best || *best > w))
                best = w;
        } while (next_permutation(perm.begin(), perm.end()));
        ok(best == flight_coupon_itinerary(n, s, fl));
        vector<pair<U, int>> cars;
        for (int i = 0; i < m; ++i)
            cars.emplace_back(r() % 12, r() % 2);
        int cap = 1 + r() % 3, cost = 1 + r() % 4;
        vector<U> done(m, 0);
        int side = 0, left = m;
        U tm = 0;
        while (left) {
            vector<pair<U, int>> ready[2];
            for (int i = 0; i < m; ++i)
                if (!done[i] && cars[i].first <= tm)
                    ready[cars[i].second].emplace_back(cars[i].first, i);
            if (ready[0].empty() && ready[1].empty()) {
                ++tm;
                continue;
            }
            sort(ready[side].begin(), ready[side].end());
            tm += cost;
            for (int j = 0; j < min(cap, int(ready[side].size())); ++j) {
                done[ready[side][j].second] = tm;
                --left;
            }
            side ^= 1;
        }
        ok(two_bank_ferry_queue(cars, cap, cost) == done);
    }
}
void quota(mt19937 &r) {
    for (int it = 0; it < 2700; ++it) {
        int n = 1 + r() % 9;
        V p(n, -1), mark(n);
        vector<uint32_t> w(n);
        for (int i = 0; i < n; ++i) {
            if (i) {
                p[i] = r() % i;
                w[i] = r() % 8;
            }
            mark[i] = r() % 2;
        }
        int k = r() % (n + 2);
        optional<U> minc;
        for (int m = 1; m < 1 << n; m += 2) {
            bool conn = true;
            int count = 0;
            U cost = 0;
            for (int i = 0; i < n; ++i)
                if (m >> i & 1) {
                    count += mark[i];
                    if (i) {
                        conn &= m >> p[i] & 1;
                        cost += 2 * w[i];
                    }
                }
            if (conn && count >= k && (!minc || cost < *minc))
                minc = cost;
        }
        ok(tree_quota_excursion(p, w, mark, k) == minc);
    }
}
void puzzles() {
    for (int n = 1; n <= 6; ++n) {
        set<string> all;
        for (int i = 0; i < n; ++i)
            for (int z = 0; z < 1 << (n - 1); ++z) {
                string s(n, '.');
                int k = 0;
                for (int j = 0; j < n; ++j)
                    if (j != i)
                        s[j] = (z >> k++ & 1) ? '>' : '<';
                all.insert(s);
            }
        for (auto &p : all) {
            map<string, int> d{{p, 0}};
            vector<string> open{p};
            for (size_t h = 0; h < open.size(); ++h) {
                auto s = open[h];
                for (int i = 0; i < n; ++i)
                    if (s[i] != '.') {
                        int step = s[i] == '>' ? 1 : -1;
                        int j = i + step;
                        if (j >= 0 && j < n && s[j] != '.' && s[j] != s[i])
                            j += step;
                        if (j < 0 || j >= n || s[j] != '.')
                            continue;
                        auto t = s;
                        swap(t[i], t[j]);
                        if (d.emplace(t, d[s] + 1).second)
                            open.push_back(t);
                    }
            }
            for (auto &q : all) {
                auto v = toad_frog_exchange(p, q);
                ok(bool(v) == d.contains(q));
                if (v) {
                    ok(int(v->size()) == d[q]);
                    auto s = p;
                    for (int i : *v) {
                        int h = int(s.find('.'));
                        int diff = h - i;
                        ok((s[i] == '>' ? diff > 0 : diff < 0) && abs(diff) <= 2 &&
                           (abs(diff) == 1 || s[i] != s[(h + i) / 2]));
                        swap(s[h], s[i]);
                    }
                    ok(s == q);
                }
            }
        }
    }
    using R = pair<int, int>;
    map<R, int> d{{R{0, 1}, 0}};
    vector<R> qs{R{0, 1}};
    V best(101, -1);
    for (size_t i = 0; i < qs.size(); ++i) {
        auto [x, v] = qs[i];
        if (x >= 0 && x <= 100 && best[x] < 0)
            best[x] = d[qs[i]];
        for (auto s : {R{x + v, 2 * v}, R{x, v > 0 ? -1 : 1}})
            if (abs(s.first) <= 300 && abs(s.second) <= 600 && d.emplace(s, d[qs[i]] + 1).second)
                qs.push_back(s);
    }
    for (int i = 0; i <= 100; ++i) {
        auto s = race_car_commands(i);
        ok(int(s.size()) == best[i]);
        int x = 0, v = 1;
        for (char c : s) {
            if (c == 'R')
                v = v > 0 ? -1 : 1;
            else {
                x += v;
                v *= 2;
            }
        }
        ok(x == i);
    }
}
int main() {
    mt19937 r(18808);
    road(r);
    flight(r);
    quota(r);
    puzzles();
    cout << "transport VIII: " << checks << " checks\n";
}

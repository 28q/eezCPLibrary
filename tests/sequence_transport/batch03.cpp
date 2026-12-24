#include "../../daily/algorithm/ParkingArrivalOrder.hpp"
#include "../../daily/algorithm/CircularFuelStarts.hpp"
#include "../../daily/algorithm/LineMachineBalance.hpp"
#include "../../daily/algorithm/MomentumFrogRoute.hpp"
#include "../../daily/algorithm/LinePegCapture.hpp"
#include "../../daily/algorithm/TwoCourierRequests.hpp"
#include "../../daily/algorithm/CircularBarnEnergy.hpp"
#include "../../daily/algorithm/FallingAntExitOrder.hpp"
#include "../../daily/algorithm/CarFleetMergeTimes.hpp"
#include "../../daily/algorithm/DominoPushCompletion.hpp"
#include <map>
#include <queue>
#include <set>
#include <random>
#include <iostream>
#include <cstdlib>
using namespace std;
using namespace eez::daily;
using V = vector<int>;
using W = vector<uint32_t>;
using U = uint64_t;
int checks = 0;
void ck(bool x) {
    ++checks;
    if (!x) {
        cerr << "check " << checks << " failed\n";
        abort();
    }
}
V bits(int n, int s) {
    V a(n);
    for (int i = 0; i < n; ++i)
        a[i] = s >> i & 1;
    return a;
}
void parking(mt19937 &r) {
    for (int rep = 0; rep < 500; ++rep) {
        int n = r() % 8, m = n ? int(r() % (n + 1)) : 0;
        V a(m), seq(m);
        for (auto &x : a)
            x = int(r() % n);
        iota(seq.begin(), seq.end(), 0);
        set<V> obtainable;
        auto run = [&](const V &order) {
            V parked(n, -1);
            for (int id : order) {
                int j = a[id];
                while (parked[j] >= 0)
                    j = (j + 1) % n;
                parked[j] = id;
            }
            return parked;
        };
        do {
            obtainable.insert(run(seq));
        } while (next_permutation(seq.begin(), seq.end()));
        V target(n, -1);
        for (int i = 0; i < m; ++i)
            target[i] = i;
        sort(target.begin(), target.end());
        do {
            auto w = parking_arrival_order(a, target);
            ck(bool(w) == obtainable.count(target));
            if (w)
                ck(run(*w) == target);
        } while (next_permutation(target.begin(), target.end()));
    }
}
void fuels(mt19937 &r) {
    for (int rep = 0; rep < 15000; ++rep) {
        int n = r() % 11;
        unsigned cap = r() % 12;
        W a(n), b(n);
        for (int i = 0; i < n; ++i) {
            a[i] = r() % 15;
            b[i] = r() % 15;
        }
        auto out = circular_fuel_starts(a, b, cap);
        for (int i = 0; i < n; ++i) {
            optional<unsigned> best;
            for (unsigned f = 0; f <= cap; ++f) {
                unsigned v = f;
                bool ok = true;
                for (int k = 0; k < n; ++k) {
                    int j = (i + k) % n;
                    v = min(cap, v + a[j]);
                    if (v < b[j]) {
                        ok = false;
                        break;
                    }
                    v -= b[j];
                }
                if (ok) {
                    best = f;
                    break;
                }
            }
            ck(best == out[i]);
        }
    }
}
void balance(mt19937 &r) {
    for (int rep = 0; rep < 220; ++rep) {
        int n = 1 + r() % 5, mean = r() % 3;
        V a(n);
        for (int i = 0; i < n * mean; ++i)
            ++a[r() % n];
        queue<V> q;
        map<V, int> d;
        d[a] = 0;
        q.push(a);
        V target(n, mean);
        while (!q.empty() && !d.count(target)) {
            auto s = q.front();
            q.pop();
            V t = s;
            int next = d[s] + 1;
            auto gen = [&](auto &&self, int i) -> void {
                if (i == n) {
                    if (d.emplace(t, next).second)
                        q.push(t);
                    return;
                }
                self(self, i + 1);
                if (!s[i])
                    return;
                for (int j : {i - 1, i + 1})
                    if (0 <= j && j < n) {
                        --t[i];
                        ++t[j];
                        self(self, i + 1);
                        --t[j];
                        ++t[i];
                    }
            };
            gen(gen, 0);
        }
        ck(line_machine_balance(W(a.begin(), a.end())) == d.at(target));
    }
    ck(!line_machine_balance(W{1, 0}));
}
void frogs() {
    for (int m = 0; m < (1 << 12); ++m) {
        V a{0};
        for (int i = 0; i < 12; ++i)
            if (m >> i & 1)
                a.push_back(i + 1);
        int n = int(a.size()), best = 999;
        auto walk = [&](auto &&self, int i, int prev, int moves) -> void {
            if (i == n - 1) {
                best = min(best, moves);
                return;
            }
            for (int j = i + 1; j < n; ++j) {
                int d = a[j] - a[i];
                if (abs(d - prev) <= 1)
                    self(self, j, d, moves + 1);
            }
        };
        walk(walk, 0, 0, 0);
        auto w = momentum_frog_route(a);
        ck(bool(w) == (best != 999));
        if (w) {
            ck(int(w->size()) == best + 1 && w->front() == 0 && w->back() == n - 1);
            int last = 0;
            for (size_t j = 1; j < w->size(); ++j) {
                int d = a[(*w)[j]] - a[(*w)[j - 1]];
                ck(d > 0 && abs(d - last) <= 1);
                last = d;
            }
        }
    }
}
void pegs() {
    for (int n = 0; n <= 8; ++n)
        for (int s = 0; s < (1 << n); ++s) {
            queue<int> q;
            set<int> seen{s};
            q.push(s);
            while (!q.empty()) {
                int u = q.front();
                q.pop();
                for (int i = 0; i < n; ++i)
                    if (u >> i & 1)
                        for (int d : {-1, 1}) {
                            int j = i + d, k = j + d;
                            if (k < 0 || k >= n || !(u >> j & 1) || (u >> k & 1))
                                continue;
                            int v = u ^ (1 << i) ^ (1 << j) ^ (1 << k);
                            if (seen.insert(v).second)
                                q.push(v);
                        }
            }
            for (int t = 0; t < (1 << n); ++t) {
                auto a = line_peg_capture(bits(n, s), bits(n, t));
                ck(bool(a) == seen.count(t));
                if (a) {
                    int u = s;
                    for (auto [i, k] : *a) {
                        int j = (i + k) / 2;
                        ck(abs(i - k) == 2 && (u >> i & 1) && (u >> j & 1) && !(u >> k & 1));
                        u ^= (1 << i) | (1 << j) | (1 << k);
                    }
                    ck(u == t);
                }
            }
        }
}
void couriers(mt19937 &r) {
    for (int rep = 0; rep < 2200; ++rep) {
        int n = r() % 10, a = int(r() % 21) - 10, b = int(r() % 21) - 10;
        V q(n);
        for (auto &x : q)
            x = int(r() % 21) - 10;
        long long best = 100000;
        for (int m = 0; m < (1 << n); ++m) {
            long long val = 0;
            int p[2] = {a, b};
            for (int i = 0; i < n; ++i) {
                int k = m >> i & 1;
                val += abs(p[k] - q[i]);
                p[k] = q[i];
            }
            best = min(best, val);
        }
        ck(two_courier_requests(a, b, q) == best);
    }
}
void barns(mt19937 &r) {
    for (int rep = 0; rep < 7500; ++rep) {
        int n = 1 + r() % 9, m = r() % 8;
        W p(n), q(n);
        V src(m), dst(m);
        for (int i = 0; i < m; ++i) {
            src[i] = int(r() % n);
            dst[i] = int(r() % n);
            ++p[src[i]];
            ++q[dst[i]];
        }
        sort(dst.begin(), dst.end());
        int best = 100000;
        do {
            int cost = 0;
            for (int i = 0; i < m; ++i) {
                int d = (dst[i] - src[i] + n) % n;
                cost += d * d;
            }
            best = min(best, cost);
        } while (next_permutation(dst.begin(), dst.end()));
        auto s = circular_barn_energy(p, q);
        ck(s && s->energy == U(best));
        W used(n), got(n);
        U cost = 0;
        for (auto [from, to, count] : s->assignments) {
            used[from] += count;
            got[to] += count;
            int d = (to - from + n) % n;
            cost += U(d * d) * count;
        }
        ck(used == p && got == q && cost == U(best));
    }
}
void ants(mt19937 &r) {
    for (int rep = 0; rep < 2500; ++rep) {
        int len = 2 + r() % 13, n = r() % len;
        V sites(len - 1);
        iota(sites.begin(), sites.end(), 1);
        shuffle(sites.begin(), sites.end(), r);
        sites.resize(n);
        W pos(sites.begin(), sites.end());
        V right(n), v(n), x(n);
        for (int i = 0; i < n; ++i) {
            right[i] = r() % 2;
            v[i] = right[i] ? 1 : -1;
            x[i] = 2 * sites[i];
        }
        auto out = falling_ant_exit_order(len, pos, right);
        vector<tuple<int, int, int>> actual, expect;
        for (int t = 1; t <= 2 * len; ++t) {
            for (int i = 0; i < n; ++i)
                if (v[i]) {
                    x[i] += v[i];
                    if (!x[i] || x[i] == 2 * len) {
                        expect.emplace_back(t, x[i] != 0, i);
                        v[i] = 0;
                    }
                }
            for (int i = 0; i < n; ++i)
                if (v[i])
                    for (int j = i + 1; j < n; ++j)
                        if (v[j] && x[i] == x[j])
                            swap(v[i], v[j]);
        }
        for (auto e : out)
            actual.emplace_back(2 * int(e.time), int(e.right), e.ant);
        sort(expect.begin(), expect.end());
        ck(actual == expect);
    }
}
void fleets(mt19937 &r) {
    for (int rep = 0; rep < 3500; ++rep) {
        int n = r() % 20;
        V p(n);
        W v(n);
        for (int i = 0; i < n; ++i) {
            p[i] = (i ? p[i - 1] : -200) + 1 + int(r() % 10);
            v[i] = r() % 15;
        }
        auto s = car_fleet_merge_times(p, v);
        for (int i = 0; i < n; ++i) {
            optional<pair<U, U>> ans;
            for (int j = i + 1; j < n; ++j)
                if (v[j] < v[i]) {
                    U x = p[j] - p[i], y = v[i] - v[j];
                    if (!ans || x * ans->second < y * ans->first)
                        ans = pair{x, y};
                }
            ck(bool(ans) == bool(s[i]));
            if (ans)
                ck(s[i]->numerator * ans->second == s[i]->denominator * ans->first);
        }
    }
}
string fall(string s) {
    string front = s;
    for (size_t k = 0; k < s.size(); ++k) {
        string ns = s, f(s.size(), '.');
        for (size_t i = 0; i < s.size(); ++i)
            if (s[i] == '.') {
                bool right = i > 0 && front[i - 1] == 'R',
                     left = i + 1 < s.size() && front[i + 1] == 'L';
                if (right != left)
                    ns[i] = f[i] = right ? 'R' : 'L';
            }
        if (ns == s)
            break;
        s = ns;
        front = f;
    }
    return s;
}
void domino(mt19937 &r) {
    string chars = ".LR";
    for (int n = 0; n <= 7; ++n) {
        int m = 1;
        for (int i = 0; i < n; ++i)
            m *= 3;
        vector<string> all;
        for (int z = 0; z < m; ++z) {
            int v = z;
            string s(n, '.');
            for (char &c : s) {
                c = chars[v % 3];
                v /= 3;
            }
            all.push_back(s);
        }
        for (int rep = 0; rep < (n <= 4 ? m : 30); ++rep) {
            string fixed = n <= 4 ? all[rep] : all[r() % m];
            map<string, int> best;
            for (auto &s : all) {
                int extra = 0;
                bool ok = true;
                for (int j = 0; j < n; ++j) {
                    if (fixed[j] != '.' && s[j] != fixed[j])
                        ok = false;
                    extra += s[j] != '.' && fixed[j] == '.';
                }
                if (ok) {
                    auto [it, added] = best.emplace(fall(s), extra);
                    if (!added)
                        it->second = min(it->second, extra);
                }
            }
            for (auto &goal : all) {
                auto sol = domino_push_completion(fixed, goal);
                ck(bool(sol) == best.count(goal));
                if (sol) {
                    ck(sol->extra == best[goal] && fall(sol->initial) == goal);
                    for (int j = 0; j < n; ++j)
                        ck(fixed[j] == '.' || sol->initial[j] == fixed[j]);
                }
            }
        }
    }
}
int main() {
    mt19937 rng(20261225);
    parking(rng);
    fuels(rng);
    balance(rng);
    frogs();
    pegs();
    couriers(rng);
    barns(rng);
    ants(rng);
    fleets(rng);
    domino(rng);
    ck(circular_fuel_starts(W{UINT32_MAX, UINT32_MAX}, W{UINT32_MAX, UINT32_MAX}, UINT32_MAX)[0] == 0);
    ck(two_courier_requests(INT32_MIN, INT32_MAX, V{INT32_MAX, INT32_MIN}) == 0);
    int n = 200000;
    V ids(n), home(n);
    iota(ids.begin(), ids.end(), 0);
    ck(parking_arrival_order(home, ids)->size() == size_t(n));
    cout << "transport line: " << checks << " checks\n";
}

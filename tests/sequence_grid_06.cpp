#include "../daily/algorithm/ColumnQueensReposition.hpp"
#include "../daily/algorithm/CastleWallMerge.hpp"
#include "../daily/algorithm/TerrainEscapeFill.hpp"
#include "../daily/algorithm/IslandBridgeFill.hpp"
#include "../daily/algorithm/IslandDisconnectPlan.hpp"
#include "../daily/algorithm/KeyDoorGatherRoute.hpp"
#include "../daily/algorithm/DecrementalGridExitCosts.hpp"
#include "../daily/algorithm/QuotaDominoRectangle.hpp"
#include "../daily/algorithm/SparseQueenLampBoard.hpp"
#include "../daily/algorithm/ExamSeatingLayout.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <numeric>
#include <set>
using namespace eez::daily::board;
int checks;
void ck(bool v) {
    ++checks;
    assert(v);
}
Bits bits(int h, int w, int m) {
    Bits a(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            a[i][j] += ((m >> (i * w + j)) & 1);
    return a;
}
int pc(int v) { return std::popcount(static_cast<unsigned>(v)); }
int groups(int m, int h, int w) {
    int count = 0;
    for (int k = 0; k < h * w; ++k)
        if ((m >> k) & 1) {
            int s = 1 << k;
            for (int i = 0; i < h * w; ++i)
                for (int u = 0; u < h * w; ++u)
                    if ((s >> u) & 1)
                        for (int v = 0; v < h * w; ++v)
                            if (((m >> v) & 1) && std::abs(v / w - u / w) + std::abs(v % w - u % w) == 1)
                                s |= 1 << v;
            m &= ~s;
            ++count;
        }
    return count;
}
void islands() {
    std::array<int, 512> g{};
    for (int i = 0; i < 512; ++i)
        g[i] = groups(i, 3, 3);
    for (int s = 0; s < 512; ++s) {
        auto p = bits(3, 3, s);
        int best = 10;
        for (int t = 0; t < 512; ++t)
            if ((t & s) == t && g[t] != 1)
                best = std::min(best, pc(s ^ t));
        auto del = island_disconnect_plan(p);
        ck(int(del.size()) == best);
        int m = s;
        for (auto c : del) {
            int k = c.r * 3 + c.c;
            ck((m >> k) & 1);
            m ^= 1 << k;
        }
        ck(g[m] != 1);
        if (g[s] != 2)
            continue;
        best = 10;
        for (int t = 0; t < 512; ++t)
            if ((t & s) == s && g[t] == 1)
                best = std::min(best, pc(s ^ t));
        auto add = island_bridge_fill(p);
        ck(int(add.size()) == best);
        m = s;
        for (auto c : add) {
            int k = c.r * 3 + c.c;
            ck(!((m >> k) & 1));
            m ^= 1 << k;
        }
        ck(g[m] == 1);
    }
}
void terrain() {
    for (int s = 0; s < 19683; s += 2) {
        int k = s;
        Matrix z(3, std::vector<std::int32_t>(3));
        for (auto &r : z)
            for (auto &x : r) {
                x = k % 3 - 1;
                k /= 3;
            }
        auto p = terrain_escape_fill(z);
        std::int64_t vol = 0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j) {
                int y = z[i][j];
                if (i == 1 && j == 1)
                    y = std::max(y, std::min({z[0][1], z[1][0], z[1][2], z[2][1]}));
                ck(y == p.level[i][j]);
                vol += y - z[i][j];
            }
        ck(p.volume == vol);
    }
    Matrix large(5, std::vector<std::int32_t>(5, INT32_MAX));
    for (int i = 1; i < 4; ++i)
        for (int j = 1; j < 4; ++j)
            large[i][j] = INT32_MIN;
    auto p = terrain_escape_fill(large);
    ck(p.volume == 9LL * UINT32_MAX);
}
void queens() {
    for (int n = 1; n <= 7; ++n)
        for (int z = 0; z < 24; ++z) {
            std::vector<int> a(n), p(n);
            std::vector<std::uint32_t> cost(n);
            Bits g(n, std::string(n, '1'));
            for (int i = 0; i < n; ++i) {
                a[i] = (i + z * i + z) % n;
                p[i] = i;
                cost[i] = (i * i + z) % 7;
                if (z % 4)
                    g[(i * i + z) % n][i] = '0';
            }
            int best = 999;
            do {
                bool ok = true;
                int sum = 0;
                for (int j = 0; j < n; ++j) {
                    if (g[p[j]][j] != '1')
                        ok = false;
                    sum += a[j] == p[j] ? 0 : int(cost[j]);
                    for (int i = 0; i < j; ++i)
                        if (std::abs(p[i] - p[j]) == j - i)
                            ok = false;
                }
                if (ok)
                    best = std::min(best, sum);
            } while (std::next_permutation(p.begin(), p.end()));
            auto v = column_queens_reposition(a, g, cost);
            ck(bool(v) == (best < 999));
            if (v) {
                ck(v->cost == std::uint64_t(best));
                for (int j = 0; j < n; ++j) {
                    ck(g[v->row[j]][j] == '1');
                    for (int i = 0; i < j; ++i)
                        ck(v->row[j] != v->row[i] && std::abs(v->row[j] - v->row[i]) != j - i);
                }
            }
        }
}
void dominos() {
    for (int h = 0; h <= 5; ++h)
        for (int w = 0; w <= 5; ++w) {
            std::set<int> good;
            auto enumerate = [&](auto &&self, unsigned used, int k) -> void {
                int t = 0;
                while (t < h * w && ((used >> t) & 1))
                    ++t;
                if (t == h * w) {
                    good.insert(k);
                    return;
                }
                if (t % w + 1 < w && !((used >> (t + 1)) & 1))
                    self(self, used | (3U << t), k + 1);
                if (t / w + 1 < h && !((used >> (t + w)) & 1))
                    self(self, used | (1U << t) | (1U << (t + w)), k);
            };
            enumerate(enumerate, 0, 0);
            for (int k = -1; k <= h * w / 2 + 1; ++k) {
                auto v = quota_domino_rectangle(h, w, k);
                ck(bool(v) == bool(good.count(k)));
                if (v) {
                    int cnt = 0;
                    std::vector<int> covered(h * w);
                    for (auto [s, t] : *v) {
                        ck(std::abs(s.r - t.r) + std::abs(s.c - t.c) == 1);
                        ++covered.at(s.r * w + s.c);
                        ++covered.at(t.r * w + t.c);
                        cnt += s.r == t.r;
                    }
                    ck(cnt == k && std::all_of(covered.begin(), covered.end(), [](int x) { return x == 1; }));
                }
            }
        }
}
void castle() {
    std::vector<std::pair<int, int>> e;
    for (int i = 0; i < 6; ++i)
        for (int j = 0; j < i; ++j)
            if (std::abs(i / 3 - j / 3) + std::abs(i % 3 - j % 3) == 1)
                e.emplace_back(j, i);
    for (int mask = 0; mask < (1 << int(e.size())); ++mask) {
        Matrix a(2, std::vector<std::int32_t>(3));
        for (int k = 0; k < int(e.size()); ++k)
            if ((mask >> k) & 1) {
                auto [x, y] = e[k];
                a[x / 3][x % 3] |= (y == x + 1 ? 4 : 8);
                a[y / 3][y % 3] |= (y == x + 1 ? 1 : 2);
            }
        auto stats = [&](int m) {
            std::array<int, 6> comp{0, 1, 2, 3, 4, 5};
            for (int k = 0; k < int(e.size()); ++k)
                if (!((m >> k) & 1)) {
                    auto [x, y] = e[k];
                    int v = comp[y], u = comp[x];
                    for (auto &z : comp)
                        if (z == v)
                            z = u;
                }
            std::map<int, int> sz;
            int mx = 0;
            for (int u : comp)
                mx = std::max(mx, ++sz[u]);
            return std::pair{int(sz.size()), mx};
        };
        auto p = castle_wall_merge(a);
        auto [count, orig] = stats(mask);
        int best = orig;
        for (int k = 0; k < int(e.size()); ++k)
            best = std::max(best, stats(mask & ~(1 << k)).second);
        ck(p.rooms == count && p.largest_before == orig && p.largest_after == best);
        if (p.removed) {
            auto [x, y] = *p.removed;
            int k = 0;
            while (e[k] != std::pair{x.r * 3 + x.c, y.r * 3 + y.c})
                ++k;
            ck((mask >> k & 1) && stats(mask & ~(1 << k)).second == best);
        }
    }
}
void exitcost() {
    for (int z = 1; z <= 60; ++z) {
        int h = 3 + z % 4, w = 3 + (z / 4) % 5;
        DecrementalGridExitCosts g(h, w);
        std::vector<int> a(h * w, 1);
        for (int k = 0; k < h * w * 2; ++k) {
            int rm = (z + k * k + z * k * 11) % (h * w);
            std::vector<int> ds(h * w, 99);
            for (int r = 0; r < h; ++r)
                for (int c = 0; c < w; ++c)
                    if (!r || !c || r + 1 == h || c + 1 == w)
                        ds[r * w + c] = 0;
            for (int rep = 0; rep < h * w; ++rep)
                for (int i = 0; i < h * w; ++i)
                    for (int j : std::array<int, 4>{i - w, i + w, i - 1, i + 1})
                        if (j >= 0 && j < h * w && std::abs(i / w - j / w) + std::abs(i % w - j % w) == 1)
                            ds[i] = std::min(ds[i], ds[j] + a[j]);
            for (int i = 0; i < h * w; ++i)
                ck(g.cost({i / w, i % w}) == ds[i]);
            auto [changed, old] = g.erase({rm / w, rm % w});
            ck(changed == bool(a[rm]) && old == ds[rm]);
            a[rm] = 0;
        }
    }
}
void lamps() {
    SparseQueenLampBoard g(10);
    std::set<std::pair<int, int>> live;
    for (int i = 0; i < 400; ++i) {
        int r = (i * i + 3 * i + 9) % 10, c = (7 * i + 4) % 10;
        ck(g.enable({r, c}) == live.emplace(r, c).second);
        int t = (3 * i + i * i) % 10, u = (i * 9 + 7) % 10;
        bool light = false;
        for (auto [y, x] : live)
            if (y == t || x == u || std::abs(x - u) == std::abs(y - t))
                light = true;
        ck(g.query_and_extinguish({t, u}) == light);
        for (int y = t - 1; y <= t + 1; ++y)
            for (int x = u - 1; x <= u + 1; ++x)
                live.erase({y, x});
    }
    SparseQueenLampBoard large(INT32_MAX);
    large.enable({INT32_MAX - 1, INT32_MAX - 1});
    ck(large.query_and_extinguish({0, 0}));
}
void seating() {
    for (int m = 0; m < 512; ++m) {
        auto a = bits(3, 3, m);
        std::vector<std::vector<std::uint32_t>> w(3, std::vector<std::uint32_t>(3));
        for (int i = 0; i < 9; ++i)
            w[i / 3][i % 3] = (i * i + m) % 7;
        auto ok = [&](int x) {
            for (int i = 0; i < 9; ++i)
                for (int j = 0; j < i; ++j)
                    if (((x >> i) & (x >> j) & 1) && std::abs(i % 3 - j % 3) == 1 &&
                        std::abs(i / 3 - j / 3) <= 1)
                        return false;
            return true;
        };
        auto val = [&](int x) {
            int v = 0;
            for (int i = 0; i < 9; ++i)
                if ((x >> i) & 1)
                    v += w[i / 3][i % 3];
            return v;
        };
        int best = 0;
        for (int x = m;; x = (x - 1) & m) {
            if (ok(x))
                best = std::max(best, val(x));
            if (!x)
                break;
        }
        auto v = exam_seating_layout(a, w);
        ck(v.profit == std::uint64_t(best));
        int x = 0;
        for (auto c : v.chosen)
            x |= 1 << (c.r * 3 + c.c);
        ck((x & m) == x && ok(x) && val(x) == best);
    }
}
void keys() {
    for (int s = 0; s < 1024; ++s) {
        int t = s;
        Bits f(2, std::string(3, '.'));
        for (int i = 1; i < 6; ++i) {
            f[i / 3][i % 3] = ".aA#"[t % 4];
            t /= 4;
        }
        f[1][2] = 'b';
        unsigned goal = 2;
        for (auto const &r : f)
            if (r.find('a') != std::string::npos)
                goal |= 1;
        std::array<int, 24> d;
        d.fill(99);
        d[0] = 0;
        std::queue<int> q;
        q.push(0);
        int best = 99;
        while (!q.empty()) {
            int u = q.front();
            q.pop();
            unsigned mask = u % 4;
            int p = u / 4;
            if (mask == goal)
                best = std::min(best, d[u]);
            for (int v = 0; v < 6; ++v) {
                if (std::abs(v / 3 - p / 3) + std::abs(v % 3 - p % 3) != 1)
                    continue;
                char c = f[v / 3][v % 3];
                if (c == '#' || (c == 'A' && !(mask & 1)))
                    continue;
                int y = 4 * v + int(mask | (c == 'a' ? 1U : c == 'b' ? 2U : 0U));
                if (d[y] == 99) {
                    d[y] = d[u] + 1;
                    q.push(y);
                }
            }
        }
        auto ans = key_door_gather_route(f, {0, 0});
        ck((ans.verdict == KeyDoorVerdict::solved) == (best != 99));
        if (best < 99) {
            ck(int(ans.commands.size()) == best);
            int y = 0, x = 0;
            unsigned mask = 0;
            for (char c : ans.commands) {
                y += (c == 'D') - (c == 'U');
                x += (c == 'R') - (c == 'L');
                ck(y >= 0 && x >= 0 && y < 2 && x < 3);
                char v = f[y][x];
                ck(v != '#' && (v != 'A' || (mask & 1)));
                mask |= v == 'a' ? 1 : v == 'b' ? 2 : 0;
            }
            ck(mask == goal);
        }
    }
}
int main() {
    islands();
    terrain();
    queens();
    dominos();
    castle();
    exitcost();
    lamps();
    seating();
    keys();
    std::cout << "grid batch 06: " << checks << " assertions passed\n";
}

#include "../daily/algorithm/AdversarialCompassSurvival.hpp"
#include "../daily/algorithm/ConnectedInkIntersection.hpp"
#include "../daily/algorithm/NegativeWindowPositiveTotal.hpp"
#include "../daily/algorithm/TwoColorIslandCountCanvas.hpp"
#include "../daily/algorithm/RowColumnEraseCount.hpp"
#include "../daily/algorithm/MaximumHeadsLineFlips.hpp"
#include "../daily/algorithm/StickyMagnetGrid.hpp"
#include "../daily/algorithm/TwoDistanceLatticeSelection.hpp"
#include "../daily/algorithm/ObstacleBishopRoute.hpp"
#include "../daily/algorithm/ThreeRectangleOneCover.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily::board;
int checks = 0;
void ck(bool f) {
    ++checks;
    assert(f);
}
Bits bit(int h, int w, int m) {
    Bits g(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            g[i][j] += (m >> (i * w + j)) & 1;
    return g;
}
int comps(const Bits &g, char c) {
    int h = g.size(), w = g[0].size(), ans = 0;
    std::vector<bool> vis(h * w);
    for (int i = 0; i < h * w; ++i)
        if (!vis[i] && g[i / w][i % w] == c) {
            ++ans;
            std::vector<int> q{i};
            vis[i] = true;
            for (size_t k = 0; k < q.size(); ++k)
                for (int a : {-1, 1})
                    for (int b : {0, 1}) {
                        int r = q[k] / w + a * b, s = q[k] % w + a * (1 - b);
                        if (r >= 0 && s >= 0 && r < h && s < w && !vis[r * w + s] && g[r][s] == c) {
                            vis[r * w + s] = true;
                            q.push_back(r * w + s);
                        }
                    }
        }
    return ans;
}
void compass() {
    std::string dirs = "UDLR";
    for (int len = 0; len <= 3; ++len)
        for (int m = 0; m < (1 << (4 * len)); ++m) {
            std::string s, t;
            for (int k = 0; k < len; ++k) {
                s += dirs[m >> (4 * k) & 3];
                t += dirs[m >> (4 * k + 2) & 3];
            }
            auto z = adversarial_compass_survival(2, 3, s, t);
            auto brute = [&](auto &&self, int k, int r, int c) -> bool {
                if (r < 0 || c < 0 || r >= 2 || c >= 3)
                    return false;
                if (k == len)
                    return true;
                for (int a = 0; a < 2; ++a) {
                    int v = r + a * ((s[k] == 'D') - (s[k] == 'U')),
                        u = c + a * ((s[k] == 'R') - (s[k] == 'L'));
                    if (v < 0 || u < 0 || v >= 2 || u >= 3)
                        return false;
                    bool ok = false;
                    for (int b = 0; b < 2; ++b)
                        ok |= self(self, k + 1, v + b * ((t[k] == 'D') - (t[k] == 'U')),
                                   u + b * ((t[k] == 'R') - (t[k] == 'L')));
                    if (!ok)
                        return false;
                }
                return true;
            };
            for (int i = 0; i < 6; ++i)
                ck(z.contains({i / 3, i % 3}) == brute(brute, 0, i / 3, i % 3));
        }
}
void construction() {
    for (int m = 0; m < 64; ++m) {
        auto p = bit(4, 5, 0);
        for (int k = 0; k < 6; ++k)
            p[1 + k / 3][1 + k % 3] += (m >> k & 1);
        auto [a, b] = connected_ink_intersection(p);
        ck(comps(a, '1') == 1 && comps(b, '1') == 1);
        for (int i = 0; i < 4; ++i)
            for (int j = 0; j < 5; ++j)
                ck(((a[i][j] == '1') && (b[i][j] == '1')) == (p[i][j] == '1'));
    }
    for (int h = 1; h <= 7; ++h)
        for (int w = 1; w <= 7; ++w)
            for (int a = 1; a <= h; ++a)
                for (int b = 1; b <= w; ++b) {
                    auto g = negative_window_positive_total(h, w, a, b);
                    ck(bool(g) == (h % a || w % b));
                    if (!g)
                        continue;
                    auto sum = [&](int r, int c, int n, int k) {
                        long long val = 0;
                        for (int i = r; i < r + n; ++i)
                            for (int j = c; j < c + k; ++j)
                                val += (*g)[i][j];
                        return val;
                    };
                    ck(sum(0, 0, h, w) > 0);
                    for (int r = 0; r <= h - a; ++r)
                        for (int c = 0; c <= w - b; ++c)
                            ck(sum(r, c, a, b) < 0);
                }
    for (int a = 1; a <= 10; ++a)
        for (int b = 1; b <= 10; ++b)
            for (int w = 3; w <= 11; ++w) {
                auto g = two_color_island_count_canvas(a, b, w);
                ck(comps(g, '0') == a && comps(g, '1') == b);
            }
    for (int n = 1; n <= 5; ++n)
        for (std::uint64_t a : {1ULL, 2ULL, 4ULL, 8ULL, 18ULL, 64ULL, 255ULL, 1ULL << 62})
            for (std::uint64_t b = 1; b <= 35; ++b) {
                auto v = two_distance_lattice_selection(n, a, b);
                std::set<std::pair<int, int>> used;
                ck(int(v.size()) == n * n);
                for (auto p : v) {
                    ck(p.r >= 0 && p.r < 2 * n && p.c >= 0 && p.c < 2 * n);
                    for (auto [r, c] : used) {
                        std::uint64_t ds = (r - p.r) * (r - p.r) + (c - p.c) * (c - p.c);
                        ck(ds != a && ds != b);
                    }
                    ck(used.emplace(p.r, p.c).second);
                }
            }
}
void lines() {
    for (int h : {2, 3}) {
        int w = 5 - h;
        for (int m = 0; m < 64; ++m) {
            auto g = bit(h, w, m);
            int hist[7] = {}, best = 0;
            for (int a = 0; a < 1 << h; ++a)
                for (int b = 0; b < 1 << w; ++b) {
                    int erase = 0, ones = 0;
                    for (int i = 0; i < h; ++i)
                        for (int j = 0; j < w; ++j) {
                            erase += !(a >> i & 1) && !(b >> j & 1) && g[i][j] == '1';
                            ones += (g[i][j] == '1') ^ (a >> i & 1) ^ (b >> j & 1);
                        }
                    ++hist[erase];
                    best = std::max(best, ones);
                }
            for (int k = 0; k <= 6; ++k)
                for (unsigned mod : {1u, 2u, 11u, 4294967295u})
                    ck(row_column_erase_count(g, k, mod) == unsigned(hist[k]) % mod);
            auto p = maximum_heads_line_flips(g);
            ck(p && p->heads == best);
            for (int i : p->rows)
                for (int j = 0; j < w; ++j)
                    g[i][j] ^= 1;
            for (int j : p->columns)
                for (int i = 0; i < h; ++i)
                    g[i][j] ^= 1;
            int score = 0;
            for (auto row : g)
                for (char x : row)
                    score += x == '1';
            ck(score == best);
        }
    }
    ck(!row_column_erase_count(Bits(17, std::string(17, '0')), 0));
    ck(!maximum_heads_line_flips(Bits(21, std::string(21, '0'))));
}
void floor_check() {
    for (int m = 0; m < 512; ++m) {
        auto g = bit(3, 3, m);
        for (auto &row : g)
            for (char &x : row)
                x = x == '1' ? '#' : '.';
        StickyMagnetGrid ix(g);
        int best = 0;
        for (int a = 0; a < 9; ++a) {
            bool open = g[a / 3][a % 3] == '.';
            std::vector<int> q;
            bool vis[9] = {};
            if (open) {
                q.push_back(a);
                vis[a] = 1;
            }
            for (std::size_t k = 0; k < q.size(); ++k) {
                int u = q[k];
                bool sticky = false;
                std::vector<int> adj;
                for (int v = 0; v < 9; ++v)
                    if (abs(v / 3 - u / 3) + abs(v % 3 - u % 3) == 1) {
                        adj.push_back(v);
                        sticky |= g[v / 3][v % 3] == '#';
                    }
                if (!sticky)
                    for (int v : adj)
                        if (!vis[v]) {
                            q.push_back(v);
                            vis[v] = 1;
                        }
            }
            best = std::max(best, int(q.size()));
            ck(ix.reachable_count({a / 3, a % 3}) == int(q.size()));
            for (int b = 0; b < 9; ++b)
                ck(ix.reachable({a / 3, a % 3}, {b / 3, b % 3}) == vis[b]);
            if (!open)
                continue;
            auto slide = [&](int u, int v) {
                int dr = v / 3 - u / 3, dc = v % 3 - u % 3;
                if (!dr || abs(dr) != abs(dc))
                    return false;
                for (int x = 1; x <= abs(dr); ++x)
                    if (g[u / 3 + x * (dr > 0 ? 1 : -1)][u % 3 + x * (dc > 0 ? 1 : -1)] != '.')
                        return false;
                return true;
            };
            int d[9], cnt[9] = {};
            std::fill(d, d + 9, -1);
            d[a] = 0;
            cnt[a] = 1;
            q = {a};
            for (size_t k = 0; k < q.size(); ++k) {
                int u = q[k];
                for (int v = 0; v < 9; ++v)
                    if (slide(u, v)) {
                        if (d[v] < 0) {
                            d[v] = d[u] + 1;
                            q.push_back(v);
                        }
                        if (d[v] == d[u] + 1)
                            cnt[v] += cnt[u];
                    }
            }
            for (int b = 0; b < 9; ++b)
                if (g[b / 3][b % 3] == '.') {
                    auto p = obstacle_bishop_route(g, {a / 3, a % 3}, {b / 3, b % 3}, 2);
                    ck(bool(p) == (d[b] >= 0));
                    if (p) {
                        ck(p->moves == d[b] && p->ways == unsigned(cnt[b] % 2) &&
                           int(p->stops.size()) == d[b] + 1 && p->stops.front() == Cell{a / 3, a % 3} &&
                           p->stops.back() == Cell{b / 3, b % 3});
                        for (size_t k = 1; k < p->stops.size(); ++k)
                            ck(slide(p->stops[k - 1].r * 3 + p->stops[k - 1].c,
                                     p->stops[k].r * 3 + p->stops[k].c));
                    }
                }
        }
        ck(ix.maximum() == best);
    }
}
void covers() {
    std::vector<int> masks;
    for (int t = 0; t < 3; ++t)
        for (int b = t + 1; b <= 3; ++b)
            for (int l = 0; l < 3; ++l)
                for (int r = l + 1; r <= 3; ++r) {
                    int m = 0;
                    for (int i = t; i < b; ++i)
                        for (int j = l; j < r; ++j)
                            m |= 1 << (3 * i + j);
                    masks.push_back(m);
                }
    for (int m = 0; m < 512; ++m) {
        int best = 99;
        for (int a : masks)
            if (a & m)
                for (int b : masks)
                    if ((b & m) && !(b & a))
                        for (int c : masks)
                            if ((c & m) && !(c & (a | b)) && !(m & ~(a | b | c)))
                                best = std::min(best, std::popcount(unsigned(a | b | c)));
        auto p = three_rectangle_one_cover(bit(3, 3, m));
        ck(bool(p) == (best != 99));
        if (p) {
            ck(p->area == best);
            int covered = 0;
            for (auto x : p->boxes) {
                int s = 0;
                for (int i = x.t; i < x.b; ++i)
                    for (int j = x.l; j < x.r; ++j)
                        s |= 1 << (3 * i + j);
                ck((s & m) && !(s & covered));
                covered |= s;
            }
            ck(!(m & ~covered) && std::popcount(unsigned(covered)) == best);
        }
    }
}
int main() {
    compass();
    construction();
    lines();
    floor_check();
    covers();
    std::cout << checks << " grid-08 checks OK\n";
}

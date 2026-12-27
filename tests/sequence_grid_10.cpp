#include "../daily/algorithm/FashionModelUpgrades.hpp"
#include "../daily/algorithm/FallingBallChutes.hpp"
#include "../daily/algorithm/SeededAlphabetRectangles.hpp"
#include "../daily/algorithm/SolidRectangleColumnShuffle.hpp"
#include "../daily/algorithm/CascadeTriangleToggle.hpp"
#include "../daily/algorithm/NeighborSignMaximum.hpp"
#include "../daily/algorithm/PursuitBoundaryEscape.hpp"
#include "../daily/algorithm/TwinHarvestDescent.hpp"
#include "../daily/algorithm/PalindromicCrosswordFill.hpp"
#include "../daily/algorithm/RectangularDigMilestones.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <random>
#include <array>
using namespace eez::daily::board;
int checks;
void ck(bool v) {
    ++checks;
    assert(v);
}
Bits bits(int h, int w, int m) {
    Bits g(h, std::string(w, '0'));
    for (int k = 0; k < h * w; ++k)
        g[k / w][k % w] += m >> k & 1;
    return g;
}
bool fashion_ok(const Bits &g) {
    auto n = int(g.size());
    for (int u = 0; u < n * n; ++u)
        for (int v = u + 1; v < n * n; ++v) {
            auto c = g[u / n][u % n], z = g[v / n][v % n];
            if ((c == 'o' || c == 'x') && (z == 'o' || z == 'x') && (u / n == v / n || u % n == v % n))
                return false;
            if ((c == 'o' || c == '+') && (z == 'o' || z == '+') && abs(u / n - v / n) == abs(u % n - v % n))
                return false;
        }
    return true;
}
void fashion() {
    for (int m = 0; m < 256; ++m) {
        Bits g(2, "..");
        for (int k = 0; k < 4; ++k)
            g[k / 2][k % 2] = ".x+o"[(m >> (2 * k)) & 3];
        int best = -1;
        for (int z = 0; z < 256; ++z)
            if ((m & z) == m) {
                Bits p(2, "..");
                for (int k = 0; k < 4; ++k)
                    p[k / 2][k % 2] = ".x+o"[(z >> (2 * k)) & 3];
                if (fashion_ok(p))
                    best = std::max(best, std::popcount(unsigned(z)));
            }
        auto out = fashion_model_upgrades(g);
        ck(bool(out) == (best >= 0));
        if (out) {
            ck(out->score == best && fashion_ok(out->board));
            for (auto [p, t] : out->edits)
                g[p.r][p.c] = t;
            ck(g == out->board);
        }
    }
}
void falling() {
    for (int w = 1; w <= 6; ++w) {
        std::vector<int> cnt(w);
        auto rec = [&](auto &&self, int j, int left) -> void {
            if (j + 1 < w) {
                for (int n = 0; n <= left; ++n) {
                    cnt[j] = n;
                    self(self, j + 1, left - n);
                }
                return;
            }
            cnt[j] = left;
            auto z = falling_ball_chutes(cnt);
            ck(bool(z) == bool(cnt.front() && cnt.back()));
            if (!z)
                return;
            std::vector<int> order, hist(w);
            for (int c = 0; c < w; ++c)
                for (int t = 0; t < cnt[c]; ++t)
                    order.push_back(c);
            int best = w;
            do {
                int cost = 0;
                for (int c = 0; c < w; ++c)
                    cost = std::max(cost, abs(c - order[c]));
                best = std::min(best, cost);
            } while (std::next_permutation(order.begin(), order.end()));
            ck(int(z->size()) == best + 1);
            for (int c = 0; c < w; ++c) {
                int x = c;
                for (auto row : *z) {
                    ck(row.front() == '.' && row.back() == '.');
                    x += (row[x] == char(92)) - (row[x] == '/');
                }
                ++hist[x];
            }
            ck(cnt == hist);
        };
        rec(rec, 0, w);
    }
}
void cake() {
    for (int m = 1; m < 512; ++m) {
        Bits g(3, "???");
        for (int k = 0; k < 9; ++k)
            if (m >> k & 1)
                g[k / 3][k % 3] = char('A' + k);
        auto r = seeded_alphabet_rectangles(g);
        for (int k = 0; k < 9; ++k) {
            ck(r[k / 3][k % 3] >= 'A' && r[k / 3][k % 3] <= 'I');
            if (m >> k & 1) {
                ck(r[k / 3][k % 3] == g[k / 3][k % 3]);
                std::vector<int> v;
                for (int x = 0; x < 9; ++x)
                    if (r[x / 3][x % 3] == g[k / 3][k % 3])
                        v.push_back(x);
                for (int a : v)
                    for (int b : v)
                        ck(r[a / 3][b % 3] == r[a / 3][a % 3]);
            }
        }
    }
}
void shuffle() {
    for (int m = 0; m < 512; ++m) {
        auto g = bits(3, 3, m);
        std::array<int, 3> a{0, 1, 2};
        int best = 0;
        do {
            for (int t = 0; t < 3; ++t)
                for (int b = t + 1; b <= 3; ++b)
                    for (int l = 0; l < 3; ++l)
                        for (int r = l + 1; r <= 3; ++r) {
                            bool yes = true;
                            for (int y = t; y < b; ++y)
                                for (int x = l; x < r; ++x)
                                    yes &= g[y][a[x]] == '1';
                            if (yes)
                                best = std::max(best, (b - t) * (r - l));
                        }
        } while (std::next_permutation(a.begin(), a.end()));
        auto r = solid_rectangle_column_shuffle(g);
        ck(r.area == best && int(std::set<int>(r.columns.begin(), r.columns.end()).size()) == 3);
        ck((r.bottom - r.top) * r.width == r.area);
        for (int i = r.top; i < r.bottom; ++i)
            for (int j = 0; j < r.width; ++j)
                ck(g[i][r.columns[j]] == '1');
    }
}
void cascade() {
    std::vector<int> minimum(512, 99);
    for (int subset = 0; subset < 512; ++subset) {
        int target = 0;
        for (int u = 0; u < 9; ++u)
            if (subset >> u & 1)
                for (int v = 0; v < 9; ++v)
                    if (v / 3 - u / 3 >= abs(v % 3 - u % 3))
                        target ^= 1 << v;
        minimum[target] = std::min(minimum[target], std::popcount(unsigned(subset)));
    }
    for (int m = 0; m < 512; ++m) {
        int src = (m * 79) % 512, goal = src ^ m;
        auto v = cascade_triangle_toggle(bits(3, 3, src), bits(3, 3, goal));
        ck(int(v.size()) == minimum[m]);
        for (auto a : v)
            for (int k = 0; k < 9; ++k)
                if (k / 3 - a.r >= abs(k % 3 - a.c))
                    src ^= 1 << k;
        ck(src == goal);
    }
}
void signs() {
    std::vector<int> q{0};
    std::set<int> seen{0};
    for (size_t i = 0; i < q.size(); ++i)
        for (int a = 0; a < 6; ++a)
            for (int b = a + 1; b < 6; ++b)
                if (abs(a / 3 - b / 3) + abs(a % 3 - b % 3) == 1) {
                    int y = q[i] ^ (1 << a) ^ (1 << b);
                    if (seen.insert(y).second)
                        q.push_back(y);
                }
    for (int m = 0; m < 729; ++m) {
        auto t = m;
        Matrix g(2, std::vector<std::int32_t>(3));
        long long best = -100;
        for (int k = 0; k < 6; ++k) {
            g[k / 3][k % 3] = t % 3 - 1;
            t /= 3;
        }
        for (int a : q) {
            long long z = 0;
            for (int i = 0; i < 6; ++i)
                z += (a >> i & 1 ? -1 : 1) * g[i / 3][i % 3];
            best = std::max(best, z);
        }
        auto p = neighbor_sign_maximum(g);
        ck(p.sum == best);
        for (auto [a, b] : p.steps) {
            ck(abs(a.r - b.r) + abs(a.c - b.c) == 1);
            g[a.r][a.c] *= -1;
            g[b.r][b.c] *= -1;
        }
        long long sum = 0;
        for (auto row : g)
            for (int x : row)
                sum += x;
        ck(sum == p.sum);
    }
    ck(neighbor_sign_maximum({{INT32_MIN, 0}}).sum == 2147483648LL);
}
void pursuit() {
    for (int m = 0; m < 512; ++m)
        if (!(m >> 4 & 1)) {
            auto g = bits(3, 3, m);
            for (auto &row : g)
                for (char &c : row)
                    c = c == '1' ? '#' : '.';
            for (int mask = 0; mask < 16; ++mask) {
                int danger = 0;
                std::vector<Cell> v;
                for (int j = 0; j < 4; ++j) {
                    int k = 2 * j;
                    if ((mask >> j & 1) && !(m >> k & 1)) {
                        danger |= 1 << k;
                        v.push_back({k / 3, k % 3});
                    }
                }
                auto expand = [&](int a) {
                    int b = a;
                    for (int k = 0; k < 9; ++k)
                        for (int x = 0; x < 9; ++x)
                            if ((a >> k & 1) && abs(k / 3 - x / 3) + abs(k % 3 - x % 3) == 1 && !(m >> x & 1))
                                b |= 1 << x;
                    return b;
                };
                int soon = expand(danger);
                bool can = (expand(1 << 4) & ~soon & ~(1 << 4)) != 0;
                auto p = pursuit_boundary_escape(g, {1, 1}, v);
                ck(bool(p) == can);
                if (p) {
                    ck(p->size() == 1);
                    auto d = std::string("URDL").find((*p)[0]);
                    int end = (1 + detail::dr[d]) * 3 + 1 + detail::dc[d];
                    ck(!((m | soon) >> end & 1));
                }
            }
        }
}
void harvest() {
    std::mt19937 rng(99);
    for (int z = 0; z < 200; ++z) {
        Matrix g(4, std::vector<std::int32_t>(3));
        for (auto &row : g)
            for (auto &x : row)
                x = int(rng() % 19) - 9;
        int a = rng() % 3, b = rng() % 3;
        std::vector<std::vector<int>> all[3];
        for (int s = 0; s < 3; ++s) {
            std::vector<int> p{s};
            auto rec = [&](auto &&self) {
                if (p.size() == 4) {
                    all[s].push_back(p);
                    return;
                }
                for (int i = 0; i < 3; ++i)
                    if (abs(p.back() - i) <= 1) {
                        p.push_back(i);
                        self(self);
                        p.pop_back();
                    }
            };
            rec(rec);
        }
        int best = -999;
        for (auto &x : all[a])
            for (auto &y : all[b]) {
                int sum = 0;
                for (int i = 0; i < 4; ++i)
                    sum += g[i][x[i]] + (x[i] == y[i] ? 0 : g[i][y[i]]);
                best = std::max(best, sum);
            }
        auto r = twin_harvest_descent(g, a, b);
        ck(r.sum == best);
        int tot = 0;
        for (int i = 0; i < 4; ++i) {
            auto [x, y] = r.col_pairs[i];
            ck(abs(x - a) <= 1 && abs(y - b) <= 1);
            tot += g[i][x] + (x == y ? 0 : g[i][y]);
            a = x;
            b = y;
        }
        ck(tot == best);
    }
}
void crossword() {
    for (int m = 0; m < 4096; ++m) {
        auto t = m;
        Bits g(2, "...");
        int fixed = 0;
        for (int k = 0; k < 6; ++k) {
            g[k / 3][k % 3] = "#.AB"[t % 4];
            if (g[k / 3][k % 3] == '.')
                ++fixed;
            t /= 4;
        }
        int valid = 0;
        Bits common(2, "???");
        for (int mask = 0; mask < (1 << fixed); ++mask) {
            auto p = g;
            int j = 0;
            for (auto &row : p)
                for (auto &x : row)
                    if (x == '.')
                        x = "AB"[mask >> j++ & 1];
            bool ok = true;
            auto pal = [&](std::string s) {
                s += '#';
                std::string word;
                for (char c : s)
                    if (c == '#') {
                        auto rev = word;
                        std::reverse(rev.begin(), rev.end());
                        ok &= rev == word;
                        word.clear();
                    } else
                        word += c;
            };
            for (auto row : p)
                pal(row);
            for (int c = 0; c < 3; ++c)
                pal(std::string{p[0][c], p[1][c]});
            if (ok) {
                if (!valid)
                    common = p;
                else
                    for (int k = 0; k < 6; ++k)
                        if (common[k / 3][k % 3] != p[k / 3][k % 3])
                            common[k / 3][k % 3] = '.';
                ++valid;
            }
        }
        auto s = palindromic_crossword_fill(g);
        ck(bool(s) == (valid > 0));
        if (s) {
            int forced = 0;
            for (int k = 0; k < 6; ++k)
                forced += g[k / 3][k % 3] == '.' && common[k / 3][k % 3] != '.';
            ck(s->filled == common && s->forced == forced);
        }
    }
}
void digging() {
    std::mt19937 r(123);
    std::vector<DigRect> q;
    for (int a = 0; a <= 3; ++a)
        for (int b = a; b <= 3; ++b)
            for (int c = 0; c <= 4; ++c)
                for (int d = c; d <= 4; ++d)
                    q.push_back({a, b, c, d});
    for (int z = 0; z < 50; ++z) {
        std::vector<Cell> e;
        for (int i = 0; i < 20; ++i)
            e.push_back({int(r() % 3), int(r() % 4)});
        auto p = rectangular_dig_milestones(3, 4, e, q);
        for (size_t k = 0; k < q.size(); ++k) {
            auto [a, b, c, d] = q[k];
            std::set<std::pair<int, int>> missing;
            for (int i = a; i < b; ++i)
                for (int j = c; j < d; ++j)
                    missing.emplace(i, j);
            size_t at = 0;
            while (!missing.empty() && at < e.size()) {
                auto v = e[at++];
                missing.erase({v.r, v.c});
            }
            if (missing.empty())
                ck(p[k] == at);
            else
                ck(!p[k]);
        }
    }
}
int main() {
    fashion();
    falling();
    cake();
    shuffle();
    cascade();
    signs();
    pursuit();
    harvest();
    crossword();
    digging();
    std::cout << checks << " grid-10 checks OK\n";
}

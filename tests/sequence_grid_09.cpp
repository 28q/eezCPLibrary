#include "../daily/algorithm/GomokuLastPlacement.hpp"
#include "../daily/algorithm/GlobalPipeMaze.hpp"
#include "../daily/algorithm/TwoMarbleTilt.hpp"
#include "../daily/algorithm/WhiteMonotoneRectangleRoute.hpp"
#include "../daily/algorithm/PeriodicCheckerAlignment.hpp"
#include "../daily/algorithm/GravityFourHistory.hpp"
#include "../daily/algorithm/DiagonalMirrorRepair.hpp"
#include "../daily/algorithm/EqualChipWaffleCuts.hpp"
#include "../daily/algorithm/BinarySeedFloodDistance.hpp"
#include "../daily/algorithm/SudokuNineCompletion.hpp"
#include <cassert>
#include <iostream>
#include <set>
#include <random>
#include <tuple>
using namespace eez::daily::board;
int checks;
void ck(bool v) {
    ++checks;
    assert(v);
}
Bits bit(int h, int w, int m) {
    Bits g(h, std::string(w, '0'));
    for (int i = 0; i < h * w; ++i)
        g[i / w][i % w] += m >> i & 1;
    return g;
}
bool line(const Bits &g, int n) {
    int h = g.size(), w = g[0].size();
    for (int u = 0; u < h * w; ++u)
        for (int v = u + 1; v < h * w; ++v) {
            int dr = v / w - u / w, dc = v % w - u % w;
            if (std::max(abs(dr), abs(dc)) != n - 1 || !(dr == 0 || dc == 0 || abs(dr) == abs(dc)))
                continue;
            bool ok = g[u / w][u % w] != '.';
            for (int k = 1; k < n; ++k)
                ok &= g[(u / w) + k * (dr / (n - 1))][(u % w) + k * (dc / (n - 1))] == g[u / w][u % w];
            if (ok)
                return true;
        }
    return false;
}
void games() {
    for (bool gravity : {false, true}) {
        int h = 2, w = gravity ? 4 : 3, n = h * w, total = 1;
        for (int i = 0; i < n; ++i)
            total *= 3;
        std::set<Bits> seen;
        auto dfs = [&](auto &&self, Bits g, int d) -> void {
            if (!seen.insert(g).second || line(g, gravity ? 4 : 3))
                return;
            for (int i = 0; i < n; ++i) {
                int r = i / w, c = i % w;
                if (g[r][c] != '.' || (gravity && r + 1 < h && g[r + 1][c] == '.'))
                    continue;
                g[r][c] = d % 2 ? 'x' : 'o';
                self(self, g, d + 1);
                g[r][c] = '.';
            }
        };
        dfs(dfs, Bits(h, std::string(w, '.')), 0);
        for (int m = 0; m < total; ++m) {
            int t = m;
            Bits g(h, std::string(w, '.')), play = g;
            play.assign(h, std::string(w, '.'));
            for (int i = 0; i < n; ++i) {
                g[i / w][i % w] = ".ox"[t % 3];
                t /= 3;
            }
            bool ok = seen.count(g);
            if (gravity) {
                auto s = gravity_four_history(g);
                ck((s.verdict == FourVerdict::possible) == ok);
                if (ok) {
                    int turn = 0;
                    for (int c : s.columns) {
                        ck(!line(play, 4));
                        int r = h - 1;
                        while (r >= 0 && play[r][c] != '.')
                            --r;
                        ck(r >= 0);
                        play[r][c] = "ox"[turn++ % 2];
                    }
                    ck(play == g);
                }
            } else {
                auto s = gomoku_last_placement(g, 3);
                ck(bool(s) == ok);
                if (s) {
                    int turn = 0;
                    for (auto p : s->moves) {
                        ck(!line(play, 3) && play[p.r][p.c] == '.');
                        play[p.r][p.c] = "ox"[turn++ % 2];
                    }
                    ck(play == g);
                }
            }
        }
    }
}
void pipe() {
    std::string glyph = "+-|^>v<URDL*";
    std::vector<std::string> openings = {"URDL", "RL",  "UD",  "U",   "R",   "D",
                                         "L",    "RDL", "UDL", "URL", "URD", ""};
    for (int a = 0; a < 12; ++a)
        for (int b = 0; b < 12; ++b) {
            std::string x = openings[a], y = openings[b];
            int best = -1;
            for (int i = 0; i < 4; ++i) {
                if (x.find('R') != x.npos && y.find('L') != y.npos) {
                    best = i + 1;
                    break;
                }
                auto rot = [](std::string &s) {
                    for (char &c : s)
                        c = std::string("RDLU")[std::string("URDL").find(c)];
                };
                rot(x);
                rot(y);
            }
            auto s = global_pipe_maze({std::string{glyph[a], glyph[b]}}, {0, 0}, {0, 1});
            ck(bool(s) == (best >= 0));
            if (s)
                ck(*s == std::string(best - 1, 'C') + "R");
        }
}
void tilt() {
    for (int holes = 0; holes < 16; ++holes) {
        int obs = holes & 14;
        auto g = bit(2, 3, obs);
        for (auto &row : g)
            for (char &v : row)
                v = v == '1' ? '#' : '.';
        auto step = [&](int v, int d) {
            if (v < 0)
                return v;
            int r = v / 3 + detail::dr[d], c = v % 3 + detail::dc[d];
            return r < 0 || c < 0 || r >= 2 || c >= 3 || g[r][c] == '#' ? v : 3 * r + c;
        };
        for (int r = 0; r < 6; ++r)
            for (int b = 0; b < 6; ++b)
                for (int e = 0; e < 6; ++e)
                    if (r != b && b != e && r != e && g[r / 3][r % 3] == '.' && g[b / 3][b % 3] == '.' &&
                        g[e / 3][e % 3] == '.') {
                        auto roll = [&](int x, int y, int d) {
                            for (int loop = 0; loop < 8; ++loop) {
                                auto adv = [&](int &v, int other) {
                                    if (v < 0)
                                        return;
                                    int next = step(v, d);
                                    if (next != other)
                                        v = next == e ? -1 : next;
                                };
                                int a = x, z = y;
                                adv(x, y);
                                adv(y, x);
                                if (a == x && z == y)
                                    break;
                            }
                            return std::pair{x, y};
                        };
                        int best = 9;
                        auto search = [&](auto &&self, int x, int y, int k) -> void {
                            if (y < 0)
                                return;
                            if (x < 0) {
                                best = std::min(best, k);
                                return;
                            }
                            if (k == 3)
                                return;
                            for (int d = 0; d < 4; ++d) {
                                auto [a, z] = roll(x, y, d);
                                self(self, a, z, k + 1);
                            }
                        };
                        search(search, r, b, 0);
                        auto p = two_marble_tilt(g, {r / 3, r % 3}, {b / 3, b % 3}, {e / 3, e % 3}, 3);
                        ck((p.verdict == MazeVerdict::solved) == (best < 9));
                        if (best < 9) {
                            ck(int(p.commands.size()) == best);
                            int x = r, y = b;
                            for (auto d : p.commands)
                                std::tie(x, y) = roll(x, y, std::string("URDL").find(d));
                            ck(x < 0 && y >= 0);
                        }
                    }
    }
}
void monotone() {
    std::vector<int> rect;
    for (int i = 0; i < 2; ++i)
        for (int j = i; j < 2; ++j)
            for (int c = 0; c < 3; ++c)
                for (int t = c; t < 3; ++t) {
                    int m = 0;
                    for (int r = i; r <= j; ++r)
                        for (int x = c; x <= t; ++x)
                            m |= 1 << (3 * r + x);
                    rect.push_back(m);
                }
    int d[64];
    std::fill(d, d + 64, 99);
    std::vector<int> q;
    for (int m = 0; m < 64; ++m)
        for (int turn = 0; turn < 3; ++turn) {
            bool ok = true;
            for (int j = 0; j < 3; ++j) {
                if (j <= turn)
                    ok &= !(m >> j & 1);
                if (j >= turn)
                    ok &= !(m >> (j + 3) & 1);
            }
            if (ok && d[m]) {
                d[m] = 0;
                q.push_back(m);
            }
        }
    for (size_t k = 0; k < q.size(); ++k)
        for (int v : rect)
            if (d[q[k] ^ v] == 99) {
                d[q[k] ^ v] = d[q[k]] + 1;
                q.push_back(q[k] ^ v);
            }
    for (int m = 0; m < 64; ++m) {
        auto g = bit(2, 3, m);
        auto p = white_monotone_rectangle_route(g);
        ck(int(p.flips.size()) == d[m]);
        for (auto [a, b] : p.flips)
            for (int i = a.r; i <= b.r; ++i)
                for (int j = a.c; j <= b.c; ++j)
                    g[i][j] ^= 1;
        for (auto c : p.path)
            ck(g[c.r][c.c] == '0');
    }
}
void checker() {
    std::mt19937 rng(123);
    for (int k = 1; k <= 5; ++k)
        for (int z = 0; z < 100; ++z) {
            std::vector<CheckerWish> p;
            for (int i = 0; i < 16; ++i)
                p.push_back({int(rng() % 21) - 10, int(rng() % 21) - 10, bool(rng() % 2)});
            auto score = [&](int r, int c) {
                int cnt = 0;
                for (auto w : p) {
                    auto rem = [&](int a) { return ((a % (2 * k)) + 2 * k) % (2 * k); };
                    bool black = (rem(w.row - r) < k) == (rem(w.col - c) < k);
                    cnt += black == w.black;
                }
                return cnt;
            };
            int best = 0;
            for (int i = 0; i < 2 * k; ++i)
                for (int j = 0; j < 2 * k; ++j)
                    best = std::max(best, score(i, j));
            auto s = periodic_checker_alignment(k, p);
            ck(s.matched == best && score(s.row, s.col) == best);
        }
}
void mirrors() {
    for (int m = 0; m < 16; ++m) {
        auto g = bit(2, 2, m);
        for (auto &row : g)
            for (char &x : row)
                x = x == '1' ? '/' : '\\';
        auto linked = [&](int bits, int s, int t) {
            std::vector<int> q{s};
            bool vis[9] = {};
            vis[s] = 1;
            for (size_t k = 0; k < q.size(); ++k)
                for (int x = 0; x < 4; ++x) {
                    int a = (x / 2) * 3 + x % 2, b = a + 4;
                    if (bits >> x & 1) {
                        ++a;
                        --b;
                    }
                    if (a == q[k] && !vis[b]) {
                        vis[b] = 1;
                        q.push_back(b);
                    }
                    if (b == q[k] && !vis[a]) {
                        vis[a] = 1;
                        q.push_back(a);
                    }
                }
            return vis[t];
        };
        for (int s = 0; s < 9; ++s)
            for (int t = 0; t < 9; ++t) {
                int best = 99;
                for (int x = 0; x < 16; ++x)
                    if (linked(x, s, t))
                        best = std::min(best, std::popcount(unsigned(x ^ m)));
                auto z = diagonal_mirror_repair(g, {s / 3, s % 3}, {t / 3, t % 3});
                ck(bool(z) == (best < 99));
                if (z) {
                    int v = m;
                    for (auto c : z->changed)
                        v ^= 1 << (2 * c.r + c.c);
                    ck(linked(v, s, t) && int(z->changed.size()) == best);
                }
            }
    }
}
void waffle_flood() {
    for (int m = 0; m < 512; ++m) {
        auto g = bit(3, 3, m);
        for (int nr = 1; nr <= 3; ++nr)
            for (int nc = 1; nc <= 3; ++nc) {
                auto check = [&](int x, int y) {
                    int a[3][3] = {};
                    for (int i = 0; i < 3; ++i)
                        for (int j = 0; j < 3; ++j)
                            a[std::popcount(unsigned(x & ((1 << i) - 1)))]
                             [std::popcount(unsigned(y & ((1 << j) - 1)))] += g[i][j] == '1';
                    for (int i = 0; i < nr; ++i)
                        for (int j = 0; j < nc; ++j)
                            if (a[i][j] != a[0][0])
                                return false;
                    return true;
                };
                bool poss = false;
                for (unsigned x = 0; x < 4; ++x)
                    for (unsigned y = 0; y < 4; ++y)
                        if (std::popcount(x) + 1 == nr && std::popcount(y) + 1 == nc)
                            poss |= check(x, y);
                auto z = equal_chip_waffle_cuts(g, nr, nc);
                ck(bool(z) == poss);
                if (z) {
                    int x = 0, y = 0;
                    for (int i : z->row_ends)
                        if (i < 3)
                            x |= 1 << (i - 1);
                    for (int i : z->col_ends)
                        if (i < 3)
                            y |= 1 << (i - 1);
                    ck(check(x, y));
                }
            }
        for (int s = 0; s < 9; ++s) {
            auto board = g;
            int old = 0;
            auto res = binary_seed_flood_distance(g, {s / 3, s % 3});
            for (int t = 0;; ++t) {
                bool used[9] = {};
                std::vector<int> q{s};
                used[s] = 1;
                for (size_t i = 0; i < q.size(); ++i)
                    for (int j = 0; j < 9; ++j)
                        if (!used[j] && abs(j / 3 - q[i] / 3) + abs(j % 3 - q[i] % 3) == 1 &&
                            board[j / 3][j % 3] == board[s / 3][s % 3]) {
                            used[j] = 1;
                            q.push_back(j);
                        }
                ck(t < int(res.annexed.size()) && res.annexed[t] == int(q.size()) - old);
                old = q.size();
                if (old == 9) {
                    ck(t == res.moves);
                    break;
                }
                for (int j : q)
                    board[j / 3][j % 3] ^= 1;
            }
        }
    }
}
void sudoku() {
    Bits g(9, std::string(9, '1'));
    for (int i = 0; i < 9; ++i)
        for (int j = 0; j < 9; ++j)
            g[i][j] += ((3 * i + i / 3 + j) % 9);
    for (int m = 0; m < 512; ++m) {
        auto a = g;
        for (int i = 0; i < 9; ++i)
            if (m >> i & 1)
                a[i][i] = '.';
        auto res = sudoku_nine_completion(a);
        ck(res.verdict == SudokuVerdict::unique && res.example == g);
    }
    auto a = g;
    a[0][1] = a[0][0];
    ck(sudoku_nine_completion(a).verdict == SudokuVerdict::none);
    a.assign(9, std::string(9, '.'));
    ck(sudoku_nine_completion(a, 0).verdict == SudokuVerdict::search_limit);
    auto z = sudoku_nine_completion(a);
    ck(z.verdict == SudokuVerdict::multiple);
    for (int i = 0; i < 9; ++i) {
        std::set<char> r, c, b;
        for (int j = 0; j < 9; ++j) {
            r.insert(z.example[i][j]);
            c.insert(z.example[j][i]);
            b.insert(z.example[(i / 3) * 3 + j / 3][(i % 3) * 3 + j % 3]);
        }
        ck(r.size() == 9 && c.size() == 9 && b.size() == 9);
    }
}
int main() {
    games();
    pipe();
    tilt();
    monotone();
    checker();
    mirrors();
    waffle_flood();
    sudoku();
    std::cout << checks << " grid-09 checks OK\n";
}

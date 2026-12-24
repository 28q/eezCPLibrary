#include "../daily/algorithm/BreachBudgetGridRoute.hpp"
#include "../daily/algorithm/LastDryCrossing.hpp"
#include "../daily/algorithm/FaceConstrainedDiceWalk.hpp"
#include "../daily/algorithm/CrosswordWordPlacements.hpp"
#include "../daily/algorithm/WallBlockedBishopPlacement.hpp"
#include "../daily/algorithm/StrictPeakStabilization.hpp"
#include "../daily/algorithm/ThreeColorGridCompletions.hpp"
#include "../daily/algorithm/CostumeConflictRecolor.hpp"
#include "../daily/algorithm/LargestIslandPaintCross.hpp"
#include "../daily/algorithm/WhiteSquareLineGain.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily::board;
int checks;
void ck(bool v) {
    ++checks;
    assert(v);
}
Bits bit(int h, int w, int m) {
    Bits g(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            g[i][j] += ((m >> (i * w + j)) & 1);
    return g;
}
int pc(int x) { return std::popcount(static_cast<unsigned>(x)); }
void walls() {
    auto path = [](int wall, int src, int dest) {
        std::array<int, 6> d;
        d.fill(99);
        d[src] = 0;
        for (int k = 0; k < 6; ++k)
            for (int u = 0; u < 6; ++u)
                for (int v = 0; v < 6; ++v)
                    if (!(wall >> u & 1) && !(wall >> v & 1) &&
                        std::abs(u / 3 - v / 3) + std::abs(u % 3 - v % 3) == 1)
                        d[v] = std::min(d[v], d[u] + 1);
        return d[dest];
    };
    for (int s = 0; s < 64; ++s)
        for (int a = 0; a < 6; ++a)
            for (int b = 0; b < 6; ++b)
                if (!(s >> a & 1) && !(s >> b & 1)) {
                    auto g = bit(2, 3, s);
                    for (int k = 0; k <= 3; ++k) {
                        int best = 99;
                        for (int m = s;; m = (m - 1) & s) {
                            if (pc(m) <= k)
                                best = std::min(best, path(s ^ m, a, b));
                            if (!m)
                                break;
                        }
                        auto r = breach_budget_grid_route(g, {a / 3, a % 3}, {b / 3, b % 3}, k);
                        ck(bool(r) == (best < 99));
                        if (r) {
                            ck(int(r->removed.size()) <= k && int(r->path.size()) == best + 1);
                            int wall = s, u = a;
                            for (auto v : r->removed) {
                                int x = 3 * v.r + v.c;
                                ck((wall >> x) & 1);
                                wall ^= 1 << x;
                            }
                            for (size_t i = 1; i < r->path.size(); ++i) {
                                auto v = r->path[i];
                                int x = v.r * 3 + v.c;
                                ck(!((wall >> x) & 1) && std::abs(v.r - u / 3) + std::abs(v.c - u % 3) == 1);
                                u = x;
                            }
                            ck(u == b);
                        }
                    }
                }
    std::array<int, 6> perm{0, 1, 2, 3, 4, 5};
    do {
        std::vector<Cell> v;
        std::vector<int> masks{0};
        for (int x : perm) {
            v.push_back({x / 3, x % 3});
            masks.push_back(masks.back() | (1 << x));
            v.push_back({x / 3, x % 3});
            masks.push_back(masks.back());
        }
        int best = 0;
        for (int k = 0; k < int(masks.size()); ++k) {
            bool found = false;
            for (int a = 0; a < 3; ++a)
                for (int b = 3; b < 6; ++b)
                    if (path(masks[k], a, b) < 99)
                        found = true;
            if (found)
                best = k;
        }
        auto p = last_dry_crossing(2, 3, v);
        ck(p.prefix == size_t(best) && p.path.front().r == 0 && p.path.back().r == 1);
        for (auto c : p.path)
            ck(!(masks[best] >> (3 * c.r + c.c) & 1));
    } while (std::next_permutation(perm.begin(), perm.end()));
}
void dice() {
    using S = std::array<int, 4>;
    auto apply = [](S a, int d) {
        auto [u, t, n, e] = a;
        if (d == 0)
            return S{u, 7 - n, t, e};
        if (d == 1)
            return S{u, 7 - e, n, t};
        if (d == 2)
            return S{u, n, 7 - t, e};
        return S{u, e, n, 7 - t};
    };
    int dr[] = {-1, 0, 1, 0}, dc[] = {0, 1, 0, -1};
    for (int z = 0; z < 60; ++z) {
        Bits g(2, std::string(3, '.'));
        int code = z;
        for (int i = 1; i < 5; ++i) {
            g[i / 3][i % 3] = "..#235"[code % 6];
            code = code * 7 / 3 + z;
        }
        S st{0, 1, 2, 4};
        std::map<S, int> ds{{st, 0}};
        std::vector<S> q{st};
        for (size_t k = 0; k < q.size(); ++k) {
            auto s = q[k];
            int u = s[0];
            for (int d = 0; d < 4; ++d) {
                int r = u / 3 + dr[d], c = u % 3 + dc[d];
                if (r < 0 || c < 0 || r >= 2 || c >= 3)
                    continue;
                auto t = apply(s, d);
                t[0] = 3 * r + c;
                if (g[r][c] != '.' && g[r][c] != '0' + t[1])
                    continue;
                if (ds.emplace(t, ds[s] + 1).second)
                    q.push_back(t);
            }
        }
        for (int face = 0; face <= 6; ++face) {
            int best = 99;
            for (auto [s, v] : ds)
                if (s[0] == 5 && (!face || s[1] == face))
                    best = std::min(best, v);
            auto v = face_constrained_dice_walk(g, {0, 0}, {1, 2}, face);
            ck(bool(v) == (best < 99));
            if (v) {
                ck(int(v->size()) == best);
                auto s = st;
                for (char c : *v) {
                    int d = int(std::string("URDL").find(c));
                    int r = s[0] / 3 + dr[d], x = s[0] % 3 + dc[d];
                    s = apply(s, d);
                    s[0] = 3 * r + x;
                    ck(r >= 0 && x >= 0 && r < 2 && x < 3 && (g[r][x] == '.' || g[r][x] == '0' + s[1]));
                }
                ck(s[0] == 5 && (!face || s[1] == face));
            }
        }
    }
}
void slots() {
    for (int z = 0; z < 4096; z += 3) {
        int t = z;
        Bits p(2, std::string(3, '.'));
        for (auto &r : p)
            for (auto &c : r) {
                c = "#.ab"[t % 4];
                t /= 4;
            }
        for (std::string word : {"a", "b", "ab", "aa", "aba", "bbbb"}) {
            std::set<std::array<int, 4>> good;
            for (int r = 0; r < 2; ++r)
                for (int c = 0; c < 3; ++c)
                    for (auto d : std::array<Cell, 4>{Cell{-1, 0}, {1, 0}, {0, 1}, {0, -1}}) {
                        auto read = [&](int k) {
                            int y = r + k * d.r, x = c + k * d.c;
                            return y < 0 || x < 0 || y >= 2 || x >= 3 ? '#' : p[y][x];
                        };
                        if (read(-1) != '#' || read(int(word.size())) != '#')
                            continue;
                        bool ok = true;
                        for (int j = 0; j < int(word.size()); ++j)
                            if (read(j) != '.' && read(j) != word[j])
                                ok = false;
                        if (ok)
                            good.insert({r, c, d.r, d.c});
                    }
            auto v = crossword_word_placements(p, word);
            ck(v.size() == good.size());
            for (auto e : v)
                ck(good.erase({e.start.r, e.start.c, e.dr, e.dc}) == 1);
        }
    }
}
void bishops() {
    for (int s = 0; s < 512; ++s) {
        auto p = bit(3, 3, s);
        for (auto &r : p)
            for (auto &c : r)
                c = c == '1' ? '.' : '#';
        auto valid = [&](int t) {
            for (int i = 0; i < 9; ++i)
                for (int j = i + 1; j < 9; ++j)
                    if (((t >> i) & (t >> j) & 1) && j / 3 - i / 3 == std::abs(j % 3 - i % 3)) {
                        int y = i / 3 + 1, dx = j % 3 > i % 3 ? 1 : -1, x = i % 3 + dx;
                        bool blocked = false;
                        while (y < j / 3) {
                            blocked |= p[y][x] == '#';
                            ++y;
                            x += dx;
                        }
                        if (!blocked)
                            return false;
                    }
            return true;
        };
        int best = 0;
        for (int t = s;; t = (t - 1) & s) {
            if (valid(t))
                best = std::max(best, pc(t));
            if (!t)
                break;
        }
        auto v = wall_blocked_bishop_placement(p);
        int t = 0;
        for (auto c : v)
            t |= 1 << (c.r * 3 + c.c);
        ck((t & s) == t && valid(t) && pc(t) == best && int(v.size()) == best);
    }
}
void color() {
    using A = std::array<int, 6>;
    std::vector<A> good;
    for (int k = 0; k < 729; ++k) {
        int z = k;
        A a;
        bool ok = true;
        for (int i = 0; i < 6; ++i) {
            a[i] = z % 3;
            z /= 3;
            if ((i % 3 && a[i] == a[i - 1]) || (i >= 3 && a[i] == a[i - 3]))
                ok = false;
        }
        if (ok)
            good.push_back(a);
    }
    for (int s = 0; s < 4096; ++s) {
        int z = s;
        Bits p(2, std::string(3, '.'));
        for (auto &r : p)
            for (auto &c : r) {
                c = ".012"[z % 4];
                z /= 4;
            }
        int count = 0;
        for (auto a : good) {
            bool ok = true;
            for (int i = 0; i < 6; ++i)
                ok &= p[i / 3][i % 3] == '.' || p[i / 3][i % 3] == '0' + a[i];
            count += ok;
        }
        for (std::uint32_t mod : {1U, 11U, UINT32_MAX}) {
            auto v = three_color_grid_completions(p, mod);
            ck(v.within_width && v.count == std::uint32_t(count) % mod);
        }
    }
}
void peaks() {
    for (int s = 0; s < 4096; ++s) {
        int z = s;
        Matrix a(2, std::vector<std::int32_t>(3));
        for (auto &r : a)
            for (auto &v : r) {
                v = z % 4 - 2;
                z /= 4;
            }
        auto p = strict_peak_stabilization(a);
        for (bool rev : {false, true}) {
            auto v = a;
            int cnt = 0;
            for (;;) {
                bool found = false;
                for (int q = 0; q < 6; ++q) {
                    int k = rev ? 5 - q : q;
                    bool high = true;
                    for (int j = 0; j < 6; ++j)
                        if (std::abs(j / 3 - k / 3) + std::abs(j % 3 - k % 3) == 1 &&
                            v[k / 3][k % 3] <= v[j / 3][j % 3])
                            high = false;
                    if (high) {
                        --v[k / 3][k % 3];
                        found = true;
                        ++cnt;
                        break;
                    }
                }
                if (!found)
                    break;
            }
            ck(v == p.board && p.operations == cnt);
        }
    }
    ck(strict_peak_stabilization({{INT32_MIN, INT32_MAX}}).operations == UINT32_MAX);
}
void costume() {
    for (int s = 0; s < 729; ++s) {
        int z = s;
        Matrix a(2, std::vector<std::int32_t>(3));
        for (auto &r : a)
            for (auto &x : r) {
                x = z % 3 - 1;
                z /= 3;
            }
        int min = 6;
        for (int mask = 0; mask < 64; ++mask) {
            bool ok = true;
            for (int i = 0; i < 6; ++i)
                for (int j = 0; j < i; ++j)
                    if (!((mask >> i | mask >> j) & 1) && (i % 3 == j % 3 || i / 3 == j / 3) &&
                        a[i / 3][i % 3] == a[j / 3][j % 3])
                        ok = false;
            if (ok)
                min = std::min(min, pc(mask));
        }
        auto v = costume_conflict_recolor(a);
        ck(int(v.size()) == min);
        std::array<std::int64_t, 6> b;
        for (int i = 0; i < 6; ++i)
            b[i] = a[i / 3][i % 3];
        for (auto ch : v)
            b[3 * ch.cell.r + ch.cell.c] = ch.new_value;
        for (int i = 0; i < 6; ++i)
            for (int j = 0; j < i; ++j)
                if (i / 3 == j / 3 || i % 3 == j % 3)
                    ck(b[i] != b[j]);
    }
}
int biggest(int m) {
    int best = 0;
    for (int k = 0; k < 9; ++k)
        if ((m >> k) & 1) {
            int reach = 1 << k;
            for (int it = 0; it < 9; ++it)
                for (int i = 0; i < 9; ++i)
                    if ((reach >> i) & 1)
                        for (int j = 0; j < 9; ++j)
                            if (((m >> j) & 1) && std::abs(i / 3 - j / 3) + std::abs(i % 3 - j % 3) == 1)
                                reach |= 1 << j;
            best = std::max(best, pc(reach));
            m &= ~reach;
        }
    return best;
}
void paint() {
    for (int s = 0; s < 512; ++s) {
        auto p = bit(3, 3, s);
        auto cross = [&](int i, int j) {
            int m = s;
            for (int z = 0; z < 3; ++z)
                m |= (1 << (i * 3 + z)) | (1 << (z * 3 + j));
            return biggest(m);
        };
        int best = 0;
        for (int i = 0; i < 3; ++i)
            for (int j = 0; j < 3; ++j)
                best = std::max(best, cross(i, j));
        auto v = largest_island_paint_cross(p);
        ck(v.area == best && cross(v.center.r, v.center.c) == best);
        for (int k = 1; k <= 3; ++k) {
            auto white = [&](int r, int c) {
                auto q = p;
                for (int i = r; i < r + k; ++i)
                    for (int j = c; j < c + k; ++j)
                        q[i][j] = '0';
                int t = 0;
                for (int j = 0; j < 3; ++j) {
                    t += q[j] == "000";
                    t += q[0][j] == '0' && q[1][j] == '0' && q[2][j] == '0';
                }
                return t;
            };
            best = 0;
            for (int i = 0; i <= 3 - k; ++i)
                for (int j = 0; j <= 3 - k; ++j)
                    best = std::max(best, white(i, j));
            auto a = white_square_line_gain(p, k);
            ck(a && a->white_lines == best && white(a->top_left.r, a->top_left.c) == best);
        }
    }
}
int main() {
    walls();
    dice();
    slots();
    bishops();
    color();
    peaks();
    costume();
    paint();
    ck(!three_color_grid_completions({"..", ".."}, 5, 1).within_width);
    std::cout << "grid batch 07: " << checks << " assertions passed\n";
}

#include "../daily/algorithm/StockedStripePainting.hpp"
#include "../daily/algorithm/VisibleABCBoard.hpp"
#include "../daily/algorithm/ThreePolyominoTiling.hpp"
#include "../daily/algorithm/DiagonalPaletteAssignment.hpp"
#include "../daily/algorithm/NoIsolatedRowFlipPlan.hpp"
#include "../daily/algorithm/DominoUnitAdditionPlan.hpp"
#include "../daily/algorithm/OrderedAppleCutCount.hpp"
#include "../daily/algorithm/TriangularAdjacentRowSwaps.hpp"
#include "../daily/algorithm/PalindromicPathRecolor.hpp"
#include "../daily/algorithm/ArrowGridReroute.hpp"
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily::board;
int checks;
void ck(bool x) {
    ++checks;
    assert(x);
}
Bits bit(int h, int w, int s) {
    Bits p(h, std::string(w, '0'));
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            p[i][j] += ((s >> (i * w + j)) & 1);
    return p;
}
Matrix mat(int h, int w, int s, int m = 2) {
    Matrix a(h, std::vector<std::int32_t>(w));
    for (auto &r : a)
        for (auto &x : r) {
            x = s % m;
            s /= m;
        }
    return a;
}
int pc(int x) { return std::popcount(static_cast<unsigned>(x)); }
void stripes() {
    for (int h = 1; h <= 5; ++h)
        for (int w = 1; w <= 5; ++w)
            for (int m = 0; m < 4096; m += 5) {
                int v = m;
                std::vector<std::uint64_t> stock(3);
                for (auto &x : stock) {
                    x = v % 16;
                    v /= 16;
                }
                bool ok = false;
                for (bool horiz : {false, true}) {
                    int n = horiz ? h : w, span = horiz ? w : h;
                    for (int a = 0; a <= n; ++a)
                        for (int b = 0; b <= n - a; ++b) {
                            int c = n - a - b;
                            if (a != 1 && b != 1 && c != 1 && std::uint64_t(a * span) <= stock[0] &&
                                std::uint64_t(b * span) <= stock[1] && std::uint64_t(c * span) <= stock[2])
                                ok = true;
                        }
                }
                auto p = stocked_stripe_painting(h, w, stock);
                ck(bool(p) == ok);
                if (p) {
                    int begin = 0;
                    std::set<size_t> used;
                    for (auto s : p->runs) {
                        int span = p->horizontal ? w : h;
                        ck(s.begin == begin && s.end - s.begin >= 2 && used.insert(s.color).second &&
                           std::uint64_t((s.end - s.begin) * span) <= stock[s.color]);
                        begin = s.end;
                    }
                    ck(begin == (p->horizontal ? h : w));
                }
            }
}
std::pair<std::string, std::string> clues(const Bits &g) {
    int n = int(g.size());
    std::string a(n, '.'), b(n, '.');
    for (int i = 0; i < n; ++i) {
        std::set<char> r, c;
        for (int j = 0; j < n; ++j) {
            if (g[i][j] != '.') {
                if (a[i] == '.')
                    a[i] = g[i][j];
                r.insert(g[i][j]);
            }
            if (g[j][i] != '.') {
                if (b[i] == '.')
                    b[i] = g[j][i];
                c.insert(g[j][i]);
            }
        }
        if (r.size() != 3 || c.size() != 3)
            return {"", ""};
    }
    return {a, b};
}
void abcboard() {
    std::set<std::pair<std::string, std::string>> good;
    std::string r = "ABC";
    Bits opts;
    do {
        opts.push_back(r);
    } while (std::next_permutation(r.begin(), r.end()));
    for (auto a : opts)
        for (auto b : opts)
            for (auto c : opts)
                good.insert(clues({a, b, c}));
    auto clue = [](int x) {
        std::string s;
        for (int j = 0; j < 3; ++j) {
            s += char('A' + x % 3);
            x /= 3;
        }
        return s;
    };
    for (int i = 0; i < 27; ++i)
        for (int j = 0; j < 27; ++j) {
            auto a = clue(i), b = clue(j);
            auto x = visible_abc_board(a, b);
            ck(bool(x) == bool(good.count({a, b})));
            if (x)
                ck(clues(*x) == std::pair{a, b});
        }
}
int rot(int k, int t) {
    while (t--) {
        int r = k / 4, c = k % 4;
        k = 4 * c + 3 - r;
    }
    return k;
}
void poly() {
    std::array<int, 5> choices{0, 1, 3, 17, 19};
    for (int a : choices)
        for (int b : choices)
            for (int c : choices) {
                std::array<Bits, 3> p{bit(4, 4, a), bit(4, 4, b), bit(4, 4, c)};
                std::set<int> reachable{0};
                for (int m : {a, b, c}) {
                    std::set<int> next;
                    for (int s : reachable)
                        for (int t = 0; t < 4; ++t)
                            for (int r = -3; r <= 3; ++r)
                                for (int j = -3; j <= 3; ++j) {
                                    int add = 0;
                                    bool ok = true;
                                    for (int k = 0; k < 16; ++k)
                                        if ((m >> k) & 1) {
                                            int x = rot(k, t), y = x / 4 + r, z = x % 4 + j;
                                            if (y < 0 || z < 0 || y >= 2 || z >= 3) {
                                                ok = false;
                                                break;
                                            }
                                            add |= 1 << (4 * y + z);
                                        }
                                    if (ok && !(s & add))
                                        next.insert(s | add);
                                }
                    reachable = next;
                }
                for (int m = 0; m < 64; ++m) {
                    int goal = 0;
                    for (int k = 0; k < 6; ++k)
                        if ((m >> k) & 1)
                            goal |= 1 << ((k / 3) * 4 + k % 3);
                    auto v = three_polyomino_tiling(p, bit(4, 4, goal));
                    ck(bool(v) == bool(reachable.count(goal)));
                    if (v) {
                        int placed = 0, zz = 0;
                        for (int mask : {a, b, c}) {
                            auto s = (*v)[zz++];
                            for (int k = 0; k < 16; ++k)
                                if ((mask >> k) & 1) {
                                    int x = rot(k, s.quarter_turns), i = x / 4 + s.dr, j = x % 4 + s.dc;
                                    ck(i >= 0 && j >= 0 && i < 4 && j < 4 && !(placed >> (4 * i + j) & 1));
                                    placed |= 1 << (4 * i + j);
                                }
                        }
                        ck(placed == goal);
                    }
                }
            }
}
void colors() {
    for (int s = 0; s < 729; s += 3) {
        auto p = mat(2, 3, s, 3);
        Matrix price = {{1, 4, 2}, {7, 0, 2}, {3, 5, 2}};
        for (int k = 1; k <= 3; ++k) {
            std::array<int, 3> a{0, 1, 2};
            int best = 999;
            do {
                int z = 0;
                for (int r = 0; r < 2; ++r)
                    for (int c = 0; c < 3; ++c)
                        z += price[p[r][c]][a[(r + c) % k]];
                best = std::min(best, z);
            } while (std::next_permutation(a.begin(), a.end()));
            auto v = diagonal_palette_assignment(p, k, price);
            ck(v && v->cost == best && int(std::set<int>(v->palette.begin(), v->palette.end()).size()) == k);
            int z = 0;
            for (int i = 0; i < 2; ++i)
                for (int j = 0; j < 3; ++j)
                    z += price[p[i][j]][v->palette[(i + j) % k]];
            ck(z == best);
        }
    }
}
bool isolated(const Bits &p) {
    int h = int(p.size()), w = int(p[0].size());
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            bool ok = false;
            for (int r = 0; r < h; ++r)
                for (int c = 0; c < w; ++c)
                    if (std::abs(i - r) + std::abs(j - c) == 1 && p[i][j] == p[r][c])
                        ok = true;
            if (!ok)
                return true;
        }
    return false;
}
bool palpaths(const Bits &p) {
    int h = int(p.size()), w = int(p[0].size());
    std::string steps(h - 1, 'D');
    steps += std::string(w - 1, 'R');
    do {
        std::string s(1, p[0][0]);
        int i = 0, j = 0;
        for (char c : steps) {
            if (c == 'D')
                ++i;
            else
                ++j;
            s += p[i][j];
        }
        if (!std::equal(s.begin(), s.end(), s.rbegin()))
            return false;
    } while (std::next_permutation(steps.begin(), steps.end()));
    return true;
}
void flip() {
    for (int h = 1; h <= 3; ++h)
        for (int w = 1; w <= 3; ++w) {
            int n = 1 << (h * w);
            std::vector<int> good;
            for (int s = 0; s < n; ++s)
                if (palpaths(bit(h, w, s)))
                    good.push_back(s);
            for (int s = 0; s < n; ++s) {
                auto a = bit(h, w, s);
                std::vector<std::uint32_t> rp(h);
                for (int i = 0; i < h; ++i)
                    rp[i] = (s + i) % 4;
                int best = 999;
                auto apply = [&](int mask) {
                    auto x = a;
                    for (int i = 0; i < h; ++i)
                        if ((mask >> i) & 1)
                            for (auto &c : x[i])
                                c ^= 1;
                    return x;
                };
                for (int m = 0; m < (1 << h); ++m)
                    if (!isolated(apply(m))) {
                        int cost = 0;
                        for (int i = 0; i < h; ++i)
                            if ((m >> i) & 1)
                                cost += rp[i];
                        best = std::min(best, cost);
                    }
                auto rows = no_isolated_row_flip_plan(a, rp);
                ck(bool(rows) == (best < 999));
                if (rows) {
                    ck(rows->cost == std::uint64_t(best));
                    int v = 0;
                    for (int i : rows->rows)
                        v |= 1 << i;
                    ck(!isolated(apply(v)));
                }
                std::vector<std::vector<std::uint32_t>> weight(h, std::vector<std::uint32_t>(w));
                for (int i = 0; i < h; ++i)
                    for (int j = 0; j < w; ++j)
                        weight[i][j] = (s + i * 3 + j) % 6;
                best = 999;
                for (int t : good) {
                    int z = 0;
                    for (int k = 0; k < h * w; ++k)
                        if (((s ^ t) >> k) & 1)
                            z += weight[k / w][k % w];
                    best = std::min(best, z);
                }
                auto v = palindromic_path_recolor(a, weight);
                ck(v.cost == std::uint64_t(best));
                auto x = a;
                for (auto c : v.flips)
                    x[c.r][c.c] ^= 1;
                ck(palpaths(x));
            }
        }
}
void domino() {
    Matrix zero = mat(2, 3, 0);
    std::set<Matrix> good{zero};
    std::vector<Matrix> st{zero};
    for (size_t i = 0; i < st.size(); ++i)
        for (int a = 0; a < 6; ++a)
            for (int b = 0; b < a; ++b)
                if (std::abs(a % 3 - b % 3) + std::abs(a / 3 - b / 3) == 1 && st[i][a / 3][a % 3] < 2 &&
                    st[i][b / 3][b % 3] < 2) {
                    auto x = st[i];
                    ++x[a / 3][a % 3];
                    ++x[b / 3][b % 3];
                    if (good.insert(x).second)
                        st.push_back(x);
                }
    for (int s = 0; s < 729; ++s) {
        auto q = mat(2, 3, s, 3);
        auto v = domino_unit_addition_plan(zero, q);
        ck(bool(v) == bool(good.count(q)));
        if (v) {
            auto x = zero;
            std::int64_t total = 0;
            for (auto r : v->runs) {
                ck(std::abs(r.a.r - r.b.r) + std::abs(r.a.c - r.b.c) == 1 && r.repeat > 0);
                x[r.a.r][r.a.c] += int(r.repeat);
                x[r.b.r][r.b.c] += int(r.repeat);
                total += r.repeat;
            }
            ck(x == q && total == v->moves);
        }
    }
}
void apples() {
    for (int s = 0; s < 512; ++s) {
        auto a = bit(3, 3, s);
        auto has = [&](int r, int c, int b, int w) {
            for (int i = r; i < b; ++i)
                for (int j = c; j < w; ++j)
                    if (a[i][j] == '1')
                        return true;
            return false;
        };
        auto dfs = [&](auto &&self, int r, int c, int k) -> int {
            if (k == 1)
                return has(r, c, 3, 3);
            int v = 0;
            for (int i = r + 1; i < 3; ++i)
                if (has(r, c, i, 3))
                    v += self(self, i, c, k - 1);
            for (int j = c + 1; j < 3; ++j)
                if (has(r, c, 3, j))
                    v += self(self, r, j, k - 1);
            return v;
        };
        for (int k = 1; k <= 6; ++k)
            for (std::uint32_t mod : {1U, 7U, UINT32_MAX})
                ck(ordered_apple_cut_count(a, k, mod) == std::uint32_t(dfs(dfs, 0, 0, k)) % mod);
    }
}
void triangle() {
    for (int s = 0; s < 512; ++s) {
        auto p = bit(3, 3, s);
        std::vector<int> a{0, 1, 2};
        int best = 99;
        do {
            bool ok = true;
            for (int i = 0; i < 3; ++i)
                for (int j = i + 1; j < 3; ++j)
                    if (p[a[i]][j] == '1')
                        ok = false;
            if (ok) {
                int d = (a[0] > a[1]) + (a[0] > a[2]) + (a[1] > a[2]);
                best = std::min(best, d);
            }
        } while (std::next_permutation(a.begin(), a.end()));
        auto v = triangular_adjacent_row_swaps(p);
        ck(bool(v) == (best != 99));
        if (v) {
            ck(v->swaps == best);
            for (auto r : v->lifts)
                for (int i = r.from; i > r.to; --i)
                    std::swap(p[i], p[i - 1]);
            for (int i = 0; i < 3; ++i)
                for (int j = i + 1; j < 3; ++j)
                    ck(p[i][j] == '0');
        }
    }
}
void arrows() {
    for (int code = 0; code < 15625; code += 7) {
        int n = code;
        Bits a(2, std::string(3, '#'));
        for (auto &r : a)
            for (auto &c : r) {
                c = "URDL#"[n % 5];
                n /= 5;
            }
        if (a[0][0] == '#' || a[1][2] == '#')
            continue;
        std::pair<int, int> best{99, 99};
        std::string route;
        auto dfs = [&](auto &&self, int x, int visited, int edits) -> void {
            if (x == 5) {
                best = std::min(best, std::pair{edits, int(route.size())});
                return;
            }
            for (int d = 0; d < 4; ++d) {
                int r = x / 3 + std::array<int, 4>{-1, 0, 1, 0}[d],
                    c = x % 3 + std::array<int, 4>{0, 1, 0, -1}[d];
                if (r < 0 || c < 0 || r >= 2 || c >= 3 || a[r][c] == '#' || (visited >> (3 * r + c) & 1))
                    continue;
                char ch = "URDL"[d];
                route += ch;
                self(self, 3 * r + c, visited | (1 << (3 * r + c)), edits + (a[x / 3][x % 3] != ch));
                route.pop_back();
            }
        };
        dfs(dfs, 0, 1, 0);
        auto v = arrow_grid_reroute(a, {0, 0}, {1, 2});
        ck(bool(v) == (best.first != 99));
        if (v) {
            ck(int(v->changes.size()) == best.first && int(v->path.size()) == best.second + 1);
            for (auto ch : v->changes)
                a[ch.cell.r][ch.cell.c] = ch.direction;
            for (size_t k = 0; k + 1 < v->path.size(); ++k) {
                auto x = v->path[k], y = v->path[k + 1];
                char c = a[x.r][x.c];
                ck(y.r - x.r == (c == 'D') - (c == 'U') && y.c - x.c == (c == 'R') - (c == 'L'));
            }
        }
    }
}
int main() {
    stripes();
    abcboard();
    poly();
    colors();
    flip();
    domino();
    apples();
    triangle();
    arrows();
    ck(domino_unit_addition_plan({{INT32_MIN, INT32_MIN}}, {{INT32_MAX, INT32_MAX}})->moves == UINT32_MAX);
    std::cout << "grid batch 05: " << checks << " assertions passed\n";
}

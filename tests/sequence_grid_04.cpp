#include "../daily/algorithm/IceStopRoute.hpp"
#include "../daily/algorithm/RollingBlockRoute.hpp"
#include "../daily/algorithm/CornerPivotDominoRoute.hpp"
#include "../daily/algorithm/ChocolateFullLineCuts.hpp"
#include "../daily/algorithm/MatrixRingRotationPlan.hpp"
#include "../daily/algorithm/CornerHalfTurnPuzzle.hpp"
#include "../daily/algorithm/MatchThreeCascade.hpp"
#include "../daily/algorithm/MatchingPaperFoldPlan.hpp"
#include "../daily/algorithm/FallingBricksAfterHits.hpp"
#include "../daily/algorithm/LatinRectangleCompletion.hpp"
#include <array>
#include <cassert>
#include <iostream>
#include <set>
using namespace eez::daily::board;
int checks = 0;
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
Matrix mbit(int h, int w, int s, int base = 2) {
    Matrix q(h, std::vector<std::int32_t>(w));
    for (auto &r : q)
        for (auto &v : r) {
            v = s % base;
            s /= base;
        }
    return q;
}
int pc(int x) { return std::popcount(static_cast<unsigned>(x)); }
void chocolate() {
    for (int h = 1; h <= 3; ++h)
        for (int w = 1; w <= 3; ++w)
            for (int m = 0; m < (1 << (h * w)); ++m) {
                auto p = bit(h, w, m);
                auto maxpiece = [&](int r, int c) {
                    std::array<int, 9> a{};
                    for (int i = 0; i < h; ++i)
                        for (int j = 0; j < w; ++j)
                            a[3 * pc(r & ((1 << i) - 1)) + pc(c & ((1 << j) - 1))] += p[i][j] - '0';
                    return *std::max_element(a.begin(), a.end());
                };
                for (int k = 0; k <= 4; ++k) {
                    int best = 99;
                    for (int r = 0; r < (1 << (h - 1)); ++r)
                        for (int c = 0; c < (1 << (w - 1)); ++c)
                            if (maxpiece(r, c) <= k)
                                best = std::min(best, pc(r) + pc(c));
                    auto v = chocolate_full_line_cuts(p, k);
                    ck((v.verdict == ChocolateVerdict::solved) == (best < 99));
                    if (best < 99) {
                        int r = 0, c = 0;
                        for (int i : v.rows)
                            r |= 1 << (i - 1);
                        for (int j : v.columns)
                            c |= 1 << (j - 1);
                        ck(maxpiece(r, c) <= k && pc(r) + pc(c) == best);
                    }
                }
            }
}
std::vector<Matrix> next_fold(const Matrix &p) {
    int h = int(p.size()), w = int(p[0].size());
    std::vector<Matrix> v;
    for (int axis : {0, 1})
        for (int keep : {0, 1}) {
            int n = axis ? w : h, b = axis ? h : w;
            for (int cut = 1; cut < n; ++cut) {
                int thrown = keep ? cut : n - cut;
                if (thrown > n - thrown)
                    continue;
                bool ok = true;
                for (int k = 0; k < thrown; ++k)
                    for (int j = 0; j < b; ++j) {
                        int x = cut - 1 - k, y = cut + k;
                        if ((axis ? p[j][x] : p[x][j]) != (axis ? p[j][y] : p[y][j]))
                            ok = false;
                    }
                if (!ok)
                    continue;
                Matrix z;
                for (int r = 0; r < h; ++r) {
                    if (!axis && ((r < cut) == bool(keep)))
                        continue;
                    z.push_back({});
                    for (int c = 0; c < w; ++c) {
                        if (axis && ((c < cut) == bool(keep)))
                            continue;
                        z.back().push_back(p[r][c]);
                    }
                }
                v.push_back(z);
            }
        }
    return v;
}
void folds() {
    for (int s = 0; s < 512; s += 7) {
        auto p = mbit(3, 3, s);
        std::set<Matrix> good{p};
        std::vector<Matrix> q{p};
        for (size_t i = 0; i < q.size(); ++i)
            for (auto n : next_fold(q[i]))
                if (good.insert(n).second)
                    q.push_back(n);
        for (int a = 1; a <= 3; ++a)
            for (int b = 1; b <= 3; ++b)
                for (int m = 0; m < (1 << (a * b)); ++m) {
                    auto z = mbit(a, b, m);
                    auto v = matching_paper_fold_plan(p, z, 3);
                    ck((v.verdict == FoldVerdict::solved) == bool(good.count(z)));
                    if (v.verdict == FoldVerdict::solved) {
                        int t = 0, l = 0, bt = 3, r = 3;
                        auto cur = p;
                        for (auto f : v.folds) {
                            auto allowed = next_fold(cur);
                            if (f.row) {
                                if (f.drop_low)
                                    t = f.crease;
                                else
                                    bt = f.crease;
                            } else {
                                if (f.drop_low)
                                    l = f.crease;
                                else
                                    r = f.crease;
                            }
                            Matrix n;
                            for (int i = t; i < bt; ++i)
                                n.emplace_back(p[i].begin() + l, p[i].begin() + r);
                            ck(std::find(allowed.begin(), allowed.end(), n) != allowed.end());
                            cur = n;
                        }
                        ck(cur == z);
                    }
                }
    }
}
Bits stable(Bits p) {
    int n = int(p.size()), w = int(p[0].size());
    Bits a(n, std::string(w, '0'));
    a[0] = p[0];
    for (int k = 0; k < n * w; ++k)
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < w; ++j) {
                if (p[i][j] == '1' &&
                    ((i && a[i - 1][j] == '1') || (j && a[i][j - 1] == '1') ||
                     (i + 1 < n && a[i + 1][j] == '1') || (j + 1 < w && a[i][j + 1] == '1')))
                    a[i][j] = '1';
            }
    return a;
}
void brick() {
    int h = 2, w = 3;
    for (int s = 0; s < 64; ++s) {
        auto p = bit(h, w, s);
        if (stable(p) != p)
            continue;
        for (int a = 0; a < 6; ++a)
            for (int b = 0; b < 6; ++b)
                for (int c = 0; c < 6; ++c) {
                    auto q = p;
                    std::vector<int> f;
                    std::vector<Cell> hits;
                    for (int k : {a, b, c}) {
                        hits.push_back({k / w, k % w});
                        q[k / w][k % w] = '0';
                        auto x = stable(q);
                        int count = 0;
                        for (int i = 0; i < h; ++i)
                            for (int j = 0; j < w; ++j)
                                count += q[i][j] != x[i][j];
                        q = x;
                        f.push_back(count);
                    }
                    auto v = falling_bricks_after_hits(p, hits);
                    ck(v.fell == f && v.final == q);
                }
    }
}
void cascade() {
    for (int s = 0; s < 19683; ++s) {
        auto a = mbit(3, 3, s, 3), p = a;
        std::vector<std::set<int>> hits;
        for (;;) {
            std::set<int> z;
            for (int i = 0; i < 3; ++i) {
                if (a[i][0] && a[i][0] == a[i][1] && a[i][1] == a[i][2])
                    for (int j = 0; j < 3; ++j)
                        z.insert(3 * i + j);
                if (a[0][i] && a[0][i] == a[1][i] && a[1][i] == a[2][i])
                    for (int j = 0; j < 3; ++j)
                        z.insert(3 * j + i);
            }
            if (z.empty())
                break;
            hits.push_back(z);
            for (int j : z)
                a[j / 3][j % 3] = 0;
            for (int j = 0; j < 3; ++j)
                for (int k = 0; k < 3; ++k)
                    for (int i = 2; i > 0; --i)
                        if (!a[i][j])
                            std::swap(a[i][j], a[i - 1][j]);
        }
        auto v = match_three_cascade(p);
        ck(v.stable == a && v.removed.size() == hits.size());
        for (size_t i = 0; i < hits.size(); ++i) {
            std::set<int> cells;
            for (auto c : v.removed[i])
                cells.insert(c.r * 3 + c.c);
            ck(cells == hits[i]);
        }
    }
}
void latin() {
    std::vector<int> x{0, 1, 2};
    std::vector<std::vector<int>> perm;
    do {
        perm.push_back(x);
    } while (std::next_permutation(x.begin(), x.end()));
    std::set<Matrix> good;
    for (auto a : perm)
        for (auto b : perm)
            for (auto c : perm) {
                Matrix p = {a, b, c};
                bool ok = true;
                for (int j = 0; j < 3; ++j)
                    if (std::set<int>{a[j], b[j], c[j]}.size() != 3)
                        ok = false;
                if (ok) {
                    good.insert(p);
                    p.pop_back();
                    good.insert(p);
                    p.pop_back();
                    good.insert(p);
                }
            }
    for (int r = 1; r <= 3; ++r) {
        int z = 1;
        for (int i = 0; i < 3 * r; ++i)
            z *= 3;
        for (int s = 0; s < z; ++s) {
            auto p = mbit(r, 3, s, 3);
            auto result = latin_rectangle_completion(3, p);
            ck(bool(result) == bool(good.count(p)));
            if (result)
                ck(result->size() == 3 && good.count(*result) &&
                   std::equal(p.begin(), p.end(), result->begin()));
        }
    }
    ck(latin_rectangle_completion(8, {})->size() == 8);
}
void corners() {
    Matrix base = {{0, 1, 2}, {3, 4, 5}, {6, 7, 8}};
    auto turn = [](Matrix a, int d) {
        int i = d / 2, j = d % 2;
        std::swap(a[i][j], a[i + 1][j + 1]);
        std::swap(a[i][j + 1], a[i + 1][j]);
        return a;
    };
    std::map<Matrix, int> ds{{base, 0}};
    std::vector<Matrix> q{base};
    for (size_t i = 0; i < q.size(); ++i) {
        int d = ds[q[i]];
        if (d == 5)
            continue;
        for (int j = 0; j < 4; ++j) {
            auto v = turn(q[i], j);
            if (ds.emplace(v, d + 1).second)
                q.push_back(v);
        }
    }
    for (auto [t, d] : ds)
        for (int b : std::array<int, 2>{d, std::max(0, d - 1)}) {
            auto p = corner_half_turn_puzzle(base, t, b);
            ck((p.verdict == HalfTurnVerdict::solved) == (d <= b));
            if (d <= b) {
                auto v = base;
                for (auto c : p.corners)
                    v = turn(v, 2 * c.r + c.c);
                ck(v == t && int(p.corners.size()) == d);
            }
        }
}
void rings() {
    Matrix a(4, std::vector<std::int32_t>(4));
    int k = 0;
    for (auto &row : a)
        for (auto &v : row)
            v = k++;
    std::vector<std::vector<Cell>> pos = {
        {{0, 0}, {0, 1}, {0, 2}, {0, 3}, {1, 3}, {2, 3}, {3, 3}, {3, 2}, {3, 1}, {3, 0}, {2, 0}, {1, 0}},
        {{1, 1}, {1, 2}, {2, 2}, {2, 1}}};
    auto shift = [&](Matrix v, int ring, int dir) {
        auto p = v;
        auto s = pos[ring];
        int n = int(s.size());
        for (int i = 0; i < n; ++i) {
            auto x = s[i], y = s[(i + dir + n) % n];
            v[x.r][x.c] = p[y.r][y.c];
        }
        return v;
    };
    std::vector<Matrix> q{a};
    std::map<Matrix, int> ds{{a, 0}};
    for (size_t i = 0; i < q.size(); ++i)
        for (int r : {0, 1})
            for (int d : {-1, 1}) {
                auto y = shift(q[i], r, d);
                if (ds.emplace(y, ds[q[i]] + 1).second)
                    q.push_back(y);
            }
    for (auto [t, d] : ds) {
        auto p = matrix_ring_rotation_plan(a, t);
        ck(p && p->moves == d);
        auto v = a;
        for (int r = 0; r < 2; ++r)
            for (int k_ = 0; k_ < std::abs(p->offsets[r]); ++k_)
                v = shift(v, r, p->offsets[r] > 0 ? 1 : -1);
        ck(v == t);
    }
    ck(!matrix_ring_rotation_plan({{1, 2, 3}}, {{3, 2, 1}}));
}
void routes() {
    for (int mask = 0; mask < (1 << 12); mask += 59) {
        int h = 3, w = 4, n = h * w;
        auto f = bit(h, w, mask);
        for (auto &row : f)
            for (auto &ch : row)
                ch = ch == '0' ? '.' : '#';
        auto free = [&](int r, int c) { return r >= 0 && r < h && c >= 0 && c < w && f[r][c] == '.'; };
        std::array<int, 4> dr{-1, 0, 1, 0}, dc{0, 1, 0, -1};
        using D = std::pair<int, int>;
        const D no = {999, 999};
        std::vector<std::vector<D>> dist(n, std::vector<D>(n, no));
        auto roll = [&](int k, int d) {
            int r = k / w, c = k % w, dd = 0;
            while (free(r + dr[d], c + dc[d])) {
                r += dr[d];
                c += dc[d];
                ++dd;
            }
            return std::pair{r * w + c, dd};
        };
        for (int i = 0; i < n; ++i)
            if (free(i / w, i % w)) {
                dist[i][i] = {0, 0};
                for (int d = 0; d < 4; ++d) {
                    auto [j, z] = roll(i, d);
                    if (z)
                        dist[i][j] = {z, 1};
                }
            }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    dist[i][j] = std::min(dist[i][j], D{dist[i][k].first + dist[k][j].first,
                                                        dist[i][k].second + dist[k][j].second});
        for (int s = 0; s < n; ++s)
            if (free(s / w, s % w)) {
                using Pair = std::pair<int, int>;
                std::map<Pair, int> bd{{{s, s}, 0}};
                std::queue<Pair> q;
                q.emplace(s, s);
                while (!q.empty()) {
                    auto z = q.front();
                    q.pop();
                    auto [a, b] = z;
                    for (int d = 0; d < 4; ++d) {
                        int loR = a / w, hiR = b / w, loC = a % w, hiC = b % w;
                        if (a == b) {
                            int r1 = loR + dr[d], c1 = loC + dc[d], r2 = r1 + dr[d], c2 = c1 + dc[d];
                            if (!free(r1, c1) || !free(r2, c2))
                                continue;
                            int x = r1 * w + c1, y = r2 * w + c2;
                            auto next = std::minmax(x, y);
                            Pair p = {next.first, next.second};
                            if (bd.emplace(p, bd[z] + 1).second)
                                q.push(p);
                        } else {
                            bool along = (loR == hiR) ? dc[d] != 0 : dr[d] != 0;
                            int y1 = loR + dr[d], y2 = hiR + dr[d], x1 = loC + dc[d], x2 = hiC + dc[d];
                            if (along) {
                                int r = d <= 1 ? (d == 0 ? y1 : y2) : (d == 2 ? y2 : y1),
                                    c = d <= 1 ? (d == 0 ? x1 : x2) : (d == 2 ? x2 : x1);
                                if (!free(r, c))
                                    continue;
                                Pair p = {r * w + c, r * w + c};
                                if (bd.emplace(p, bd[z] + 1).second)
                                    q.push(p);
                            } else if (free(y1, x1) && free(y2, x2)) {
                                Pair p = {y1 * w + x1, y2 * w + x2};
                                if (bd.emplace(p, bd[z] + 1).second)
                                    q.push(p);
                            }
                        }
                    }
                }
                for (int t = 0; t < n; ++t)
                    if (free(t / w, t % w)) {
                        auto p = ice_stop_route(f, {s / w, s % w}, {t / w, t % w});
                        ck(bool(p) == (dist[s][t] != no));
                        if (p) {
                            int x = s, dd = 0;
                            for (char ch : p->commands) {
                                auto [y, v] = roll(x, int(std::string("URDL").find(ch)));
                                x = y;
                                dd += v;
                            }
                            ck(x == t && dd == dist[s][t].first && p->distance == dd &&
                               int(p->commands.size()) == dist[s][t].second);
                        }
                        auto block = rolling_block_route(f, {s / w, s % w}, {t / w, t % w});
                        auto it = bd.find({t, t});
                        ck(bool(block) == (it != bd.end()));
                        if (block)
                            ck(int(block->size()) == it->second);
                    }
            }
        std::map<std::pair<int, int>, int> ids;
        std::vector<DominoPose> poses;
        for (int i = 0; i < n; ++i)
            for (int v : {0, 1})
                if (free(i / w, i % w) && free(i / w + v, i % w + 1 - v)) {
                    ids.emplace(std::pair{i, v}, int(poses.size()));
                    poses.push_back({{i / w, i % w}, bool(v)});
                }
        for (int i = 0; i < int(poses.size()); ++i) {
            std::queue<int> todo;
            todo.push(i);
            std::vector<int> dst(poses.size(), -1);
            dst[i] = 0;
            while (!todo.empty()) {
                int a = todo.front();
                todo.pop();
                auto x = poses[a];
                for (int j = 0; j < int(poses.size()); ++j) {
                    auto y = poses[j];
                    bool arc = false;
                    if (x.vertical == y.vertical)
                        arc = (x.anchor.r == y.anchor.r && x.anchor.c + 1 == y.anchor.c) ||
                              (x.anchor.r + 1 == y.anchor.r && x.anchor.c == y.anchor.c);
                    else if (x.anchor == y.anchor && free(x.anchor.r + 1, x.anchor.c + 1))
                        arc = true;
                    if (arc && dst[j] < 0) {
                        dst[j] = dst[a] + 1;
                        todo.push(j);
                    }
                }
            }
            for (int j = 0; j < int(poses.size()); ++j) {
                auto p = corner_pivot_domino_route(f, poses[i], poses[j]);
                ck(bool(p) == (dst[j] >= 0));
                if (p)
                    ck(int(p->size()) == dst[j]);
            }
        }
    }
}
int main() {
    chocolate();
    folds();
    brick();
    cascade();
    latin();
    corners();
    rings();
    routes();
    ck(chocolate_full_line_cuts({"11", "11"}, 1, 0).verdict == ChocolateVerdict::width_limit);
    ck(corner_half_turn_puzzle({{0, 1}, {2, 3}}, {{1, 0}, {2, 3}}, 5, 0).verdict ==
       HalfTurnVerdict::state_limit);
    ck(matching_paper_fold_plan({{1, 1}}, {{1}}, 0).verdict == FoldVerdict::axis_limit);
    std::cout << "grid batch 04: " << checks << " assertions passed\n";
}

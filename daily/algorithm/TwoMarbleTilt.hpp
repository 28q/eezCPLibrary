#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMarbleTilt.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMarbleTilt.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct MarbleTiltPlan {
    MazeVerdict verdict;
    std::string commands;
};
inline MarbleTiltPlan two_marble_tilt(const Bits &g, Cell red, Cell blue, Cell hole, int limit = 10,
                                      std::size_t states = 2000000) {
    detail::MazeCells b(g);
    if (limit < 0)
        throw std::invalid_argument("move limit");
    int e = b.open(hole), r = b.open(red), s = b.open(blue), n = b.cells.size();
    if (r == s || s == e || r == e)
        throw std::invalid_argument("overlapping starts");
    if (!states)
        return {MazeVerdict::state_limit, {}};
    struct Node {
        int a, b, depth;
        std::size_t parent;
        char ch;
    };
    std::vector<Node> q{{r, s, 0, 0, 0}};
    auto key = [&](int a, int v) { return std::uint64_t(a) * n + v; };
    std::map<std::uint64_t, int> seen{{key(r, s), 1}};
    for (std::size_t k = 0; k < q.size(); ++k) {
        auto u = q[k];
        if (u.depth == limit)
            continue;
        for (int d = 0; d < 4; ++d) {
            auto roll = [&](int v) {
                int len = 0;
                while (v != e && b.to[v][d] >= 0) {
                    v = b.to[v][d];
                    ++len;
                }
                return std::pair(v, len);
            };
            auto [aa, da] = roll(u.a);
            auto [bb, db] = roll(u.b);
            if (bb == e)
                continue;
            if (aa == e) {
                std::string out(1, "URDL"[d]);
                for (auto x = k; x; x = q[x].parent)
                    out += q[x].ch;
                std::reverse(out.begin(), out.end());
                return {MazeVerdict::solved, out};
            }
            if (aa == bb) {
                if (da > db)
                    aa = b.to[aa][(d + 2) % 4];
                else
                    bb = b.to[bb][(d + 2) % 4];
            }
            auto id = key(aa, bb);
            if (seen.count(id))
                continue;
            if (q.size() >= states)
                return {MazeVerdict::state_limit, {}};
            seen[id] = 1;
            q.push_back({aa, bb, u.depth + 1, k, "URDL"[d]});
        }
    }
    return {MazeVerdict::impossible, {}};
}
} // namespace eez::daily::board

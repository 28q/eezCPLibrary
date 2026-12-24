#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollingBlockRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RollingBlockRoute.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
// Roll a 1x1x2 cuboid one face at a time. Start and end upright; no bridges or fragile tiles.
inline std::optional<std::string> rolling_block_route(const Bits &field, Cell start, Cell goal) {
    detail::MazeCells m(field);
    m.open(start);
    m.open(goal);
    struct Pose {
        int r, c, o;
    };
    auto roll = [](Pose a, int d) {
        auto &[r, c, o] = a;
        if (o == 0) {
            if (d == 0) {
                r -= 2;
                o = 2;
            }
            if (d == 1) {
                ++c;
                o = 1;
            }
            if (d == 2) {
                ++r;
                o = 2;
            }
            if (d == 3) {
                c -= 2;
                o = 1;
            }
        } else if (o == 1) {
            if (d == 0)
                --r;
            if (d == 2)
                ++r;
            if (d == 1) {
                c += 2;
                o = 0;
            }
            if (d == 3) {
                --c;
                o = 0;
            }
        } else {
            if (d == 1)
                ++c;
            if (d == 3)
                --c;
            if (d == 0) {
                --r;
                o = 0;
            }
            if (d == 2) {
                r += 2;
                o = 0;
            }
        }
        return a;
    };
    auto floor = [&](int r, int c) { return r >= 0 && c >= 0 && r < m.h && c < m.w && field[r][c] == '.'; };
    auto key = [&](Pose a) { return 3 * static_cast<std::size_t>(a.r * m.w + a.c) + a.o; };
    std::vector<signed char> par(3 * static_cast<std::size_t>(m.h * m.w), -1);
    Pose a{start.r, start.c, 0};
    std::vector<Pose> q{a};
    par[key(a)] = 4;
    for (std::size_t k = 0; k < q.size(); ++k) {
        a = q[k];
        if (!a.o && Cell{a.r, a.c} == goal) {
            std::string s;
            for (int d = par[key(a)]; d != 4; d = par[key(a)]) {
                s.push_back("URDL"[d]);
                a = roll(a, d ^ 2);
            }
            std::reverse(s.begin(), s.end());
            return s;
        }
        for (int d = 0; d < 4; ++d) {
            Pose n = roll(a, d);
            if (!floor(n.r, n.c) || (n.o == 1 && !floor(n.r, n.c + 1)) ||
                (n.o == 2 && !floor(n.r + 1, n.c)) || par[key(n)] >= 0)
                continue;
            par[key(n)] = static_cast<signed char>(d);
            q.push_back(n);
        }
    }
    return {};
}
} // namespace eez::daily::board

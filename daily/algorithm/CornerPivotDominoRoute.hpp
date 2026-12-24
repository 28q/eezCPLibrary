#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CornerPivotDominoRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CornerPivotDominoRoute.hpp.html
#include "detail/grid_operation_base.inc"
#include "detail/board_maze_cells.inc"
namespace eez::daily::board {
struct DominoPose {
    Cell anchor;
    bool vertical;
};
// Translate right/down only; pivot in a free 2x2 square about the upper/left cell.
inline std::optional<std::string> corner_pivot_domino_route(const Bits &field, DominoPose from,
                                                            DominoPose target) {
    detail::MazeCells m(field);
    auto ok = [&](int r, int c) { return r >= 0 && c >= 0 && r < m.h && c < m.w && field[r][c] == '.'; };
    auto valid = [&](DominoPose a) {
        auto [r, c] = a.anchor;
        return ok(r, c) && ok(r + int(a.vertical), c + int(!a.vertical));
    };
    if (!valid(from) || !valid(target))
        throw std::invalid_argument("domino pose outside open cells");
    auto id = [&](DominoPose a) {
        return 2 * static_cast<std::size_t>(a.anchor.r * m.w + a.anchor.c) + a.vertical;
    };
    std::vector<char> par(2 * static_cast<std::size_t>(m.h * m.w));
    std::vector<DominoPose> q{from};
    par[id(from)] = 'S';
    for (std::size_t k = 0; k < q.size(); ++k) {
        auto a = q[k];
        auto [r, c] = a.anchor;
        if (id(a) == id(target)) {
            std::string out;
            for (char ch = par[id(a)]; ch != 'S'; ch = par[id(a)]) {
                out += ch;
                if (ch == 'R')
                    --a.anchor.c;
                else if (ch == 'D')
                    --a.anchor.r;
                else
                    a.vertical = !a.vertical;
            }
            std::reverse(out.begin(), out.end());
            return out;
        }
        auto offer = [&](DominoPose n, char ch) {
            if (valid(n) && !par[id(n)]) {
                par[id(n)] = ch;
                q.push_back(n);
            }
        };
        offer({{r, c + 1}, a.vertical}, 'R');
        offer({{r + 1, c}, a.vertical}, 'D');
        if (ok(r + 1, c + 1) && ok(r + 1, c) && ok(r, c + 1))
            offer({{r, c}, !a.vertical}, 'T');
    }
    return {};
}
} // namespace eez::daily::board

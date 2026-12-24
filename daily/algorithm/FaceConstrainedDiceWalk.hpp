#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FaceConstrainedDiceWalk.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FaceConstrainedDiceWalk.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
namespace eez::daily::board {
// Cells: '#' wall, '.' unrestricted, '1'..'6' required upward face upon arrival.
inline std::optional<std::string> face_constrained_dice_walk(const Bits &p, Cell s, Cell t,
                                                             int target_top = 0) {
    auto [h, w] = detail::shape(p);
    if (target_top < 0 || target_top > 6)
        throw std::invalid_argument("target face");
    for (auto const &row : p)
        for (char c : row)
            if (c != '#' && c != '.' && (c < '1' || c > '6'))
                throw std::invalid_argument("invalid dice tile");
    auto in = [&](Cell x) { return x.r >= 0 && x.c >= 0 && x.r < h && x.c < w; };
    if (!in(s) || !in(t) || p[s.r][s.c] == '#' || p[t.r][t.c] == '#')
        throw std::invalid_argument("die endpoints");
    using Face = std::array<int, 6>; // top bottom north south west east; initial 1,6,2,5,3,4.
    auto turn = [](Face f, int d) -> Face {
        auto [a, b, n, s, w, e] = f;
        if (d == 0)
            return {s, n, a, b, w, e};
        if (d == 1)
            return {w, e, n, s, b, a};
        if (d == 2)
            return {n, s, b, a, w, e};
        return {e, w, n, s, a, b};
    };
    std::vector<Face> orientation{{1, 6, 2, 5, 3, 4}};
    std::vector<std::array<int, 4>> move;
    for (std::size_t i = 0; i < orientation.size(); ++i) {
        std::array<int, 4> x;
        for (int d = 0; d < 4; ++d) {
            auto o = turn(orientation[i], d);
            auto it = std::find(orientation.begin(), orientation.end(), o);
            int id = static_cast<int>(it - orientation.begin());
            if (it == orientation.end())
                orientation.push_back(o);
            x[d] = id;
        }
        move.push_back(x);
    }
    auto allow = [&](Cell c, int top) { return p[c.r][c.c] == '.' || p[c.r][c.c] == '0' + top; };
    if (!allow(s, 1))
        return {};
    auto key = [&](Cell x, int o) { return std::size_t(x.r * w + x.c) * 24 + o; };
    struct Node {
        Cell x;
        int o;
        std::size_t par;
        int d;
    };
    std::vector<Node> q{{s, 0, 0, -1}};
    std::vector<bool> seen(std::size_t(h * w) * 24);
    seen[key(s, 0)] = true;
    for (std::size_t i = 0; i < q.size(); ++i) {
        auto u = q[i];
        if (u.x == t && (!target_top || orientation[u.o][0] == target_top)) {
            std::string seq;
            for (auto k = i; q[k].d >= 0; k = q[k].par)
                seq += "URDL"[q[k].d];
            std::reverse(seq.begin(), seq.end());
            return seq;
        }
        for (int d = 0; d < 4; ++d) {
            Cell v{u.x.r + detail::dr[d], u.x.c + detail::dc[d]};
            int o = move[u.o][d];
            if (in(v) && allow(v, orientation[o][0]) && !seen[key(v, o)]) {
                seen[key(v, o)] = true;
                q.push_back({v, o, i, d});
            }
        }
    }
    return {};
}
} // namespace eez::daily::board

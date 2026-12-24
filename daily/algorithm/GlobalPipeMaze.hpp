#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GlobalPipeMaze.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GlobalPipeMaze.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
inline std::optional<std::string> global_pipe_maze(const Bits &g, Cell a, Cell b) {
    auto [h, w] = detail::shape(g);
    if (1LL * h * w > std::numeric_limits<int>::max() / 4)
        throw std::length_error("phase graph");
    auto idx = [&](Cell p) {
        if (p.r < 0 || p.r >= h || p.c < 0 || p.c >= w)
            throw std::invalid_argument("coordinate");
        return p.r * w + p.c;
    };
    int st = 4 * idx(a), dest = idx(b);
    std::vector<int> mask;
    for (auto &row : g)
        for (char c : row) {
            auto j = std::string("+ -|^>v<URDL*").find(c);
            static constexpr int m[] = {15, -1, 10, 5, 1, 2, 4, 8, 14, 13, 11, 7, 0};
            if (j == std::string::npos || m[j] < 0)
                throw std::invalid_argument("pipe glyph");
            mask.push_back(m[j]);
        }
    std::vector<int> par(4 * h * w, -1), q{st};
    std::vector<char> step(4 * h * w);
    par[st] = st;
    auto add = [&](int u, int v, char ch) {
        if (par[v] < 0) {
            par[v] = u;
            step[v] = ch;
            q.push_back(v);
        }
    };
    for (std::size_t k = 0; k < q.size(); ++k) {
        int u = q[k], p = u / 4, t = u % 4;
        if (p == dest) {
            std::string s;
            for (; u != st; u = par[u])
                s += step[u];
            std::reverse(s.begin(), s.end());
            return s;
        }
        add(u, p * 4 + (t + 1) % 4, 'C');
        for (int d = 0; d < 4; ++d) {
            int r = p / w + detail::dr[d], c = p % w + detail::dc[d];
            if (r < 0 || r >= h || c < 0 || c >= w)
                continue;
            int v = r * w + c, j = (d - t + 4) % 4;
            if ((mask[p] >> j & 1) && (mask[v] >> ((j + 2) % 4) & 1))
                add(u, 4 * v + t, "URDL"[d]);
        }
    }
    return std::nullopt;
}
} // namespace eez::daily::board

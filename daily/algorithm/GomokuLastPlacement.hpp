#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GomokuLastPlacement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GomokuLastPlacement.hpp.html
#include "detail/grid_operation_base.inc"
#include <array>
#include <deque>
namespace eez::daily::board {
struct GomokuHistory {
    std::vector<Cell> moves;
};
inline std::optional<GomokuHistory> gomoku_last_placement(const Bits &g, int run = 5) {
    auto [h, w] = detail::shape(g);
    if (run <= 0)
        throw std::invalid_argument("positive run required");
    std::vector<Cell> stones[2];
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            char c = g[i][j];
            if (c == 'o' || c == 'x')
                stones[c == 'x'].push_back({i, j});
            else if (c != '.')
                throw std::invalid_argument("invalid stone");
        }
    int a = stones[0].size(), b = stones[1].size();
    if (a != b && a != b + 1)
        return std::nullopt;
    if (a + b == 0)
        return GomokuHistory{};
    int who = a == b;
    char ch = who ? 'x' : 'o';
    std::vector<int> hits(h * w);
    int wins = 0;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (g[i][j] != '.')
                for (auto [dr, dc] : std::array<Cell, 4>{{{0, 1}, {1, 0}, {1, -1}, {1, 1}}}) {
                    int r = i - dr, c = j - dc;
                    if (r >= 0 && c >= 0 && r < h && c < w && g[r][c] == g[i][j])
                        continue;
                    int len = 0;
                    for (r = i, c = j; r >= 0 && c >= 0 && r < h && c < w && g[r][c] == g[i][j];
                         r += dr, c += dc)
                        ++len;
                    if (len < run)
                        continue;
                    if (g[i][j] != ch || len - run >= run)
                        return std::nullopt;
                    ++wins;
                    for (int t = len - run; t < run; ++t)
                        ++hits[(i + t * dr) * w + (j + t * dc)];
                }
    int last = -1;
    for (int i = 0; i < int(stones[who].size()); ++i) {
        auto p = stones[who][i];
        if (hits[p.r * w + p.c] == wins) {
            last = i;
            break;
        }
    }
    if (last < 0)
        return std::nullopt;
    std::swap(stones[who][last], stones[who].back());
    GomokuHistory out;
    for (int i = 0; i < a + b; ++i)
        out.moves.push_back(stones[i % 2][i / 2]);
    return out;
}
} // namespace eez::daily::board

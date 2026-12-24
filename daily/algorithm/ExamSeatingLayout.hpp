#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ExamSeatingLayout.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ExamSeatingLayout.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
struct ExamSeating {
    std::uint64_t profit;
    std::vector<Cell> chosen;
};
// No adjacent horizontal or diagonal selected seats; immediate vertical neighbours are allowed.
inline ExamSeating exam_seating_layout(const Bits &usable,
                                       const std::vector<std::vector<std::uint32_t>> &weight = {}) {
    auto [h, w] = detail::bits(usable);
    if (!weight.empty() && detail::shape(weight) != detail::Shape{h, w})
        throw std::invalid_argument("seat weights shape");
    int n = h * w;
    if (n > INT32_MAX - 2)
        throw std::length_error("seat flow node limit");
    auto val = [&](int r, int c) -> std::int64_t { return weight.empty() ? 1 : weight[r][c]; };
    std::int64_t total = 0;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (usable[i][j] == '1')
                total += val(i, j);
    eez::daily::MaxFlow g(n + 2);
    int s = n, t = n + 1;
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (usable[i][j] == '1') {
                int x = i * w + j;
                if (j & 1) {
                    g.add_edge(x, t, val(i, j));
                    continue;
                }
                g.add_edge(s, x, val(i, j));
                for (int di = -1; di <= 1; ++di)
                    for (int dj : {-1, 1}) {
                        int r = i + di, c = j + dj;
                        if (r >= 0 && r < h && c >= 0 && c < w && usable[r][c] == '1')
                            g.add_edge(x, r * w + c, total + 1);
                    }
            }
    auto cut = g.flow(s, t, total);
    auto side = g.min_cut(s);
    ExamSeating out{static_cast<std::uint64_t>(total - cut), {}};
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (usable[i][j] == '1' && bool(side[i * w + j]) != bool(j & 1))
                out.chosen.push_back({i, j});
    return out;
}
} // namespace eez::daily::board

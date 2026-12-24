#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DominoUnitAdditionPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DominoUnitAdditionPlan.hpp.html
#include "detail/grid_operation_base.inc"
#include "../graph/MaxFlow.hpp"
namespace eez::daily::board {
struct DominoAddition {
    Cell a, b;
    std::int64_t repeat;
};
struct DominoAdditionPlan {
    std::int64_t moves;
    std::vector<DominoAddition> runs;
};
// Add +1 to exactly two edge-adjacent cells per move.
inline std::optional<DominoAdditionPlan> domino_unit_addition_plan(const Matrix &p, const Matrix &q) {
    auto [h, w] = detail::shape(p);
    if (detail::shape(q) != detail::Shape{h, w})
        return {};
    int n = h * w;
    if (n > INT32_MAX - 2)
        throw std::length_error("domino flow node limit");
    int s = n, t = n + 1;
    eez::daily::MaxFlow mf(n + 2);
    std::int64_t odd = 0, even = 0;
    std::vector<std::pair<std::size_t, std::pair<Cell, Cell>>> edges;
    auto D = [&](int i, int j) { return std::int64_t(q[i][j]) - p[i][j]; };
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            auto d = D(i, j);
            if (d < 0)
                return {};
            if (!d)
                continue;
            int id = i * w + j;
            if (((i ^ j) & 1)) {
                odd += d;
                mf.add_edge(id, t, d);
            } else {
                even += d;
                mf.add_edge(s, id, d);
                for (int k = 0; k < 4; ++k) {
                    int r = i + detail::dr[k], c = j + detail::dc[k];
                    if (r >= 0 && c >= 0 && r < h && c < w && D(r, c) > 0) {
                        auto e = mf.add_edge(id, r * w + c, std::min(d, D(r, c)));
                        edges.push_back({e, {{i, j}, {r, c}}});
                    }
                }
            }
        }
    if (even != odd || mf.flow(s, t, even) != even)
        return {};
    DominoAdditionPlan out{even, {}};
    for (auto [id, pair] : edges) {
        auto f = mf.edge(id).flow;
        if (f)
            out.runs.push_back({pair.first, pair.second, f});
    }
    return out;
}
} // namespace eez::daily::board

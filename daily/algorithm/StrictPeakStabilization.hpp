#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrictPeakStabilization.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrictPeakStabilization.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct PeakRun {
    Cell cell;
    std::int64_t decrements;
};
struct PeakStable {
    Matrix board;
    std::int64_t operations;
    std::vector<PeakRun> runs;
};
// Repeatedly decrease by 1 a cell strictly greater than ALL its orthogonal neighbours (at least one neighbour).
inline PeakStable strict_peak_stabilization(const Matrix &a) {
    auto [h, w] = detail::shape(a);
    PeakStable out{a, 0, {}};
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            bool has = false;
            auto m = INT32_MIN;
            for (int d = 0; d < 4; ++d) {
                int r = i + detail::dr[d], c = j + detail::dc[d];
                if (r >= 0 && c >= 0 && r < h && c < w) {
                    has = true;
                    m = std::max(m, a[r][c]);
                }
            }
            if (has && a[i][j] > m) {
                auto k = std::int64_t(a[i][j]) - m;
                out.board[i][j] = m;
                out.operations += k;
                out.runs.push_back({{i, j}, k});
            }
        }
    return out;
}
} // namespace eez::daily::board

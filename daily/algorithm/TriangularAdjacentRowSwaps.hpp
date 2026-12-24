#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TriangularAdjacentRowSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TriangularAdjacentRowSwaps.hpp.html
#include "detail/grid_operation_base.inc"
#include <numeric>
namespace eez::daily::board {
struct RowLift {
    int from, to;
}; // repeatedly swap current row from upwards to to
struct TriangleRowPlan {
    std::int64_t swaps;
    std::vector<RowLift> lifts;
};
// Arrange the rows of a binary square matrix until all entries strictly above the main diagonal are zero.
inline std::optional<TriangleRowPlan> triangular_adjacent_row_swaps(const Bits &p) {
    auto [h, w] = detail::bits(p);
    if (h != w)
        return {};
    std::vector<int> last(h, -1), order(h);
    std::iota(order.begin(), order.end(), 0);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j)
            if (p[i][j] == '1')
                last[i] = j;
    TriangleRowPlan out{0, {}};
    for (int i = 0; i < h; ++i) {
        int t = i;
        while (t < h && last[order[t]] > i)
            ++t;
        if (t == h)
            return {};
        if (t == i)
            continue;
        out.swaps += t - i;
        out.lifts.push_back({t, i});
        std::rotate(order.begin() + i, order.begin() + t, order.begin() + t + 1);
    }
    return out;
}
} // namespace eez::daily::board

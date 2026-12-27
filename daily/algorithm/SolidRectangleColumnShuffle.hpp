#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SolidRectangleColumnShuffle.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SolidRectangleColumnShuffle.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct SolidShufflePlan {
    int area, top, bottom, width;
    std::vector<int> columns;
};
inline SolidShufflePlan solid_rectangle_column_shuffle(const Bits &g) {
    auto [h, w] = detail::bits(g);
    std::vector<int> height(w), index(w);
    for (int j = 0; j < w; ++j)
        index[j] = j;
    SolidShufflePlan out{0, 0, 0, 0, index};
    for (int i = 0; i < h; ++i) {
        for (int j = 0; j < w; ++j)
            height[j] = g[i][j] == '1' ? height[j] + 1 : 0;
        std::sort(index.begin(), index.end(), [&](int a, int b) { return height[a] > height[b]; });
        int best = out.area, len = 0, high = 0;
        for (int j = 0; j < w; ++j) {
            int k = (j + 1) * height[index[j]];
            if (k > best) {
                best = k;
                len = j + 1;
                high = height[index[j]];
            }
        }
        if (len)
            out = {best, i + 1 - high, i + 1, len, index};
    }
    return out;
}
} // namespace eez::daily::board

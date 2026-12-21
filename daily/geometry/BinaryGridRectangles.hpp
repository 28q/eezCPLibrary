#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/geometry/BinaryGridRectangles.hpp
// https://28q.github.io/eezCPLibrary/daily/geometry/BinaryGridRectangles.hpp.html
#include "../algorithm/MonotoneNeighbors.hpp"
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct BinaryGridRectangleStats {
    std::uint64_t count = 0, max_area = 0;
    std::size_t top = 0, bottom = 0, left = 0, right = 0;
};

inline BinaryGridRectangleStats binary_grid_rectangles(
    const std::vector<std::vector<bool>>& cells) {
    using U = std::uint64_t;
    constexpr U max = std::numeric_limits<U>::max();
    const auto w = cells.empty() ? 0 : cells[0].size();
    std::vector<U> heights(w);
    struct Run { U height, width; };
    std::vector<Run> stack;
    stack.reserve(w);
    BinaryGridRectangleStats ans;
    for (std::size_t i = 0; i < cells.size(); ++i) {
        if (cells[i].size() != w) throw std::invalid_argument("ragged binary grid");
        stack.clear();
        U endings = 0;
        for (std::size_t j = 0; j < w; ++j) {
            const U h = heights[j] = cells[i][j] ? heights[j] + 1 : 0;
            U width = 1;
            while (!stack.empty() && stack.back().height >= h) {
                auto [old_height, old_width] = stack.back();
                stack.pop_back();
                endings -= old_height * old_width;
                width += old_width;
            }
            if (h && width > (max-endings)/h)
                throw std::overflow_error("binary grid rectangle count overflow");
            endings += h*width;
            if (ans.count > max-endings)
                throw std::overflow_error("binary grid rectangle count overflow");
            ans.count += endings;
            stack.push_back({h, width});
        }
        auto r = largest_histogram_rectangle(heights);
        if (r.area > ans.max_area) {
            ans.max_area = r.area;
            ans.top = i+1-r.height;
            ans.bottom = i+1;
            ans.left = r.left;
            ans.right = r.right;
        }
    }
    return ans;
}

} // namespace eez::daily

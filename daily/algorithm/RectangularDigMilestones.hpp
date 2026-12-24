#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RectangularDigMilestones.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RectangularDigMilestones.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct DigRect {
    int top, bottom, left, right;
};
inline std::vector<std::optional<std::size_t>>
rectangular_dig_milestones(int h, int w, const std::vector<Cell> &events,
                           const std::vector<DigRect> &regions) {
    detail::positive(h, w);
    if (std::int64_t(h) * w > std::numeric_limits<int>::max() / 4)
        throw std::length_error("range tree size");
    int width = 2 * w;
    std::size_t inf = std::numeric_limits<std::size_t>::max();
    std::vector<std::size_t> a(std::size_t(4) * h * w, inf);
    auto at = [&](int i, int j) -> std::size_t & { return a[std::size_t(i) * width + j]; };
    for (std::size_t i = 0; i < events.size(); ++i) {
        auto [r, c] = events[i];
        if (r < 0 || r >= h || c < 0 || c >= w)
            throw std::invalid_argument("bad dig coordinate");
        at(r + h, c + w) = std::min(at(r + h, c + w), i + 1);
    }
    for (int i = h; i < 2 * h; ++i)
        for (int j = w - 1; j; --j)
            at(i, j) = std::max(at(i, 2 * j), at(i, 2 * j + 1));
    for (int i = h - 1; i; --i)
        for (int j = 1; j < 2 * w; ++j)
            at(i, j) = std::max(at(2 * i, j), at(2 * i + 1, j));
    std::vector<std::optional<std::size_t>> out;
    out.reserve(regions.size());
    for (auto [r, b, c, d] : regions) {
        if (r < 0 || r > b || b > h || c < 0 || c > d || d > w)
            throw std::invalid_argument("bad rectangle");
        std::size_t ans = 0;
        auto visit = [&](int i) {
            for (int x = c + w, y = d + w; x < y; x /= 2, y /= 2) {
                if (x & 1)
                    ans = std::max(ans, at(i, x++));
                if (y & 1)
                    ans = std::max(ans, at(i, --y));
            }
        };
        for (int x = r + h, y = b + h; x < y; x /= 2, y /= 2) {
            if (x & 1)
                visit(x++);
            if (y & 1)
                visit(--y);
        }
        if (ans == inf)
            out.push_back(std::nullopt);
        else
            out.push_back(ans);
    }
    return out;
}
} // namespace eez::daily::board

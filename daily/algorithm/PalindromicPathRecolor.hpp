#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PalindromicPathRecolor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PalindromicPathRecolor.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
struct PathRecolorPlan {
    std::uint64_t cost;
    std::vector<Cell> flips;
};
// Every top-left to bottom-right monotone (right/down) path must spell a palindrome.
inline PathRecolorPlan palindromic_path_recolor(const Bits &p,
                                                const std::vector<std::vector<std::uint32_t>> &price = {}) {
    auto [h, w] = detail::bits(p);
    if (!price.empty() && detail::shape(price) != detail::Shape{h, w})
        throw std::invalid_argument("cell price shape");
    if (!h || !w)
        return {0, {}};
    int depth = (h - 1) + (w - 1), half = (depth + 1) / 2;
    std::vector<std::uint64_t> to0(half), to1(half);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            int d = std::min(i + j, depth - i - j);
            if (2LL * d == depth)
                continue;
            auto v = price.empty() ? 1U : price[i][j];
            (p[i][j] == '1' ? to0 : to1)[d] += v;
        }
    PathRecolorPlan out{0, {}};
    for (int i = 0; i < half; ++i)
        out.cost += std::min(to0[i], to1[i]);
    for (int i = 0; i < h; ++i)
        for (int j = 0; j < w; ++j) {
            int d = std::min(i + j, depth - i - j);
            if (2LL * d != depth && (p[i][j] == '1') != (to1[d] < to0[d]))
                out.flips.push_back({i, j});
        }
    return out;
}
} // namespace eez::daily::board

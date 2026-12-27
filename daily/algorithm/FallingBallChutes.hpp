#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingBallChutes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingBallChutes.hpp.html
#include "detail/grid_operation_base.inc"
namespace eez::daily::board {
inline std::optional<Bits> falling_ball_chutes(const std::vector<int> &counts) {
    if (counts.empty())
        throw std::invalid_argument("empty landing row");
    if (counts.size() > std::numeric_limits<int>::max() - 1)
        throw std::length_error("width");
    int w = counts.size();
    std::int64_t sum = 0;
    for (int x : counts) {
        if (x < 0)
            throw std::invalid_argument("negative landing count");
        sum += x;
    }
    if (sum != w || counts.front() == 0 || counts.back() == 0)
        return std::nullopt;
    std::vector<int> dest;
    int depth = 0;
    for (int j = 0; j < w; ++j)
        for (int k = 0; k < counts[j]; ++k) {
            depth = std::max(depth, std::abs(j - static_cast<int>(dest.size())));
            dest.push_back(j);
        }
    if (std::int64_t(depth + 1) * w > std::numeric_limits<int>::max() - 1)
        throw std::length_error("chute board");
    Bits rows(depth + 1, std::string(w, '.'));
    for (int j = 0; j < w; ++j) {
        int d = dest[j] > j ? 1 : -1;
        for (int t = 0; t < std::abs(dest[j] - j); ++t)
            rows[t][j + t * d] = d == 1 ? '\\' : '/';
    }
    return rows;
}
} // namespace eez::daily::board

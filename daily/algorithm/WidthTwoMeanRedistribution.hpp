#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WidthTwoMeanRedistribution.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WidthTwoMeanRedistribution.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct MeanRedistributionPlan {
    std::size_t shared;
    std::vector<std::int32_t> values;
};
inline MeanRedistributionPlan width_two_mean_redistribution(std::span<const std::int32_t> v) {
    if (v.empty())
        return {0, {}};
    auto [lo, hi] = std::minmax_element(v.begin(), v.end());
    auto d = std::int64_t(*hi) - *lo;
    if (d > 2)
        throw std::invalid_argument("support width <=2");
    if (d < 2)
        return {v.size(), {v.begin(), v.end()}};
    std::array<std::size_t, 3> c{};
    for (auto x : v)
        ++c[static_cast<unsigned>(std::int64_t(x) - *lo)];
    auto down = std::min(c[0], c[2]), up = c[1] / 2, best = std::max(down, up);
    if (down >= up) {
        c[0] -= down;
        c[2] -= down;
        c[1] += 2 * down;
    } else {
        c[0] += up;
        c[2] += up;
        c[1] -= 2 * up;
    }
    MeanRedistributionPlan z{v.size() - 2 * best, {}};
    for (unsigned i = 0; i < 3; ++i)
        z.values.insert(z.values.end(), c[i], static_cast<std::int32_t>(std::int64_t(*lo) + i));
    return z;
}
} // namespace eez::daily

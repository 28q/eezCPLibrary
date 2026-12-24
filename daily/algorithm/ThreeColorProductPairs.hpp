#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreeColorProductPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreeColorProductPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_three_color_pair_score_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_three_color_pair_score_detail
inline std::uint64_t maximum_three_color_pair_score(std::span<const std::uint32_t> red,
                                                    std::span<const std::uint32_t> green,
                                                    std::span<const std::uint32_t> blue,
                                                    std::size_t cell_limit = 8000000) {
    using namespace maximum_three_color_pair_score_detail;

    check(red.size());
    check(green.size());
    check(blue.size());
    std::size_t cells = 1;
    for (auto s : {red.size(), green.size(), blue.size()}) {
        if (s == std::numeric_limits<std::size_t>::max() || cells > cell_limit / (s + 1))
            throw std::length_error("three-color DP limit");
        cells *= s + 1;
    }
    std::vector<std::uint32_t> r(red.begin(), red.end()), g(green.begin(), green.end()),
        b(blue.begin(), blue.end());
    std::sort(r.rbegin(), r.rend());
    std::sort(g.rbegin(), g.rend());
    std::sort(b.rbegin(), b.rend());
    std::vector<U> dp(cells);
    auto at = [&](std::size_t i, std::size_t j, std::size_t k) -> U & {
        return dp[(i * (g.size() + 1) + j) * (b.size() + 1) + k];
    };
    auto gain = [](U v, U x, U y) {
        U w = x * y;
        if (v > std::numeric_limits<U>::max() - w)
            throw std::overflow_error("pair-product score overflow");
        return v + w;
    };
    for (std::size_t i = r.size() + 1; i-- > 0;)
        for (std::size_t j = g.size() + 1; j-- > 0;)
            for (std::size_t k = b.size() + 1; k-- > 0;) {
                U &v = at(i, j, k);
                if (i < r.size() && j < g.size())
                    v = std::max(v, gain(at(i + 1, j + 1, k), r[i], g[j]));
                if (i < r.size() && k < b.size())
                    v = std::max(v, gain(at(i + 1, j, k + 1), r[i], b[k]));
                if (j < g.size() && k < b.size())
                    v = std::max(v, gain(at(i, j + 1, k + 1), g[j], b[k]));
            }
    return dp[0];
}
} // namespace eez::daily

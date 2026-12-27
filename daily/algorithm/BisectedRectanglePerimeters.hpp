#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BisectedRectanglePerimeters.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BisectedRectanglePerimeters.hpp.html
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<long double>
bisected_rectangle_perimeters(std::span<const std::pair<std::uint32_t, std::uint32_t>> rect,
                              long double cap) {
    if (!std::isfinite(cap) || cap < 0 || rect.size() > 100000)
        throw std::invalid_argument("finite nonnegative cap and <=100000 rectangles");
    std::size_t s = 0;
    std::uint64_t base = 0;
    for (auto [w, h] : rect) {
        auto x = std::min(w, h);
        if (!x || x > 2000000 - s)
            throw std::invalid_argument("positive sides and short-side sum <=2e6");
        s += x;
        base += 2 * (std::uint64_t(w) + h);
    }
    if (base > cap)
        return std::nullopt;
    std::vector<long double> dp(s + 1, -1);
    dp[0] = 0;
    std::size_t used = 0;
    for (auto [w, h] : rect) {
        auto x = std::min(w, h);
        auto y = std::hypot(static_cast<long double>(w), static_cast<long double>(h));
        for (std::size_t j = used + 1; j-- > 0;)
            if (dp[j] >= 0)
                dp[j + x] = std::max(dp[j + x], dp[j] + y);
        used += x;
    }
    long double extra = (cap - base) / 2, ans = 0;
    for (std::size_t j = 0; j <= s && j <= extra; ++j)
        ans = std::max(ans, std::min(extra, dp[j]));
    return base + 2 * ans;
}
} // namespace eez::daily

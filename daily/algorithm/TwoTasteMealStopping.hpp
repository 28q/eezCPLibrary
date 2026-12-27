#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTasteMealStopping.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTasteMealStopping.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
using TwoTasteDish = std::pair<std::uint32_t, std::uint32_t>;
inline std::size_t minimum_two_taste_meals(std::span<const TwoTasteDish> d, std::uint64_t x,
                                           std::uint64_t y) {
    auto one = [&](bool second, std::uint64_t left) {
        std::vector<std::uint32_t> v;
        for (auto a : d)
            v.push_back(second ? a.second : a.first);
        std::sort(v.rbegin(), v.rend());
        for (std::size_t i = 0; i < v.size(); ++i) {
            if (v[i] > left)
                return i + 1;
            left -= v[i];
        }
        return v.size();
    };
    return std::min(one(false, x), one(true, y));
}
inline std::size_t maximum_two_taste_meals(std::span<const TwoTasteDish> d, std::uint32_t x, std::uint32_t y,
                                           std::size_t cell_cap = 5000000) {
    using U = std::uint64_t;
    if (d.empty())
        return 0;
    bool swap = x > y;
    if (swap)
        std::swap(x, y);
    U width = U(x) + 1;
    if (width > cell_cap || d.size() >= cell_cap / width)
        throw std::length_error("meal DP cell cap");
    U inf = U(y) + 1;
    std::vector<U> dp((d.size() + 1) * static_cast<std::size_t>(width), inf);
    dp[0] = 0;
    std::size_t best = 0;
    for (auto [a, b] : d) {
        if (swap)
            std::swap(a, b);
        if (a > x || b > y)
            continue;
        for (std::size_t count = best + 1; count-- > 0;) {
            for (U w = 0; w + a < width; ++w) {
                auto src = dp[count * width + w];
                if (src > y - b)
                    continue;
                auto &dest = dp[(count + 1) * width + w + a];
                dest = std::min(dest, src + b);
                best = std::max(best, count + 1);
            }
        }
    }
    return std::min(d.size(), best + 1);
}
} // namespace eez::daily

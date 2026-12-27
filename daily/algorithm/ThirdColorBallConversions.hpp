#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThirdColorBallConversions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThirdColorBallConversions.hpp.html
#include <array>
#include <cstdint>
#include <optional>
#include <utility>

namespace eez::daily {
inline std::array<std::optional<std::uint32_t>, 3>
third_color_ball_conversions(std::array<std::uint32_t, 3> v) {
    std::array<std::optional<std::uint32_t>, 3> z;
    for (unsigned c = 0; c < 3; ++c) {
        auto x = v[(c + 1) % 3], y = v[(c + 2) % 3];
        if (x > y)
            std::swap(x, y);
        if (x % 3 == y % 3 && (!y || x || v[c]))
            z[c] = y;
    }
    return z;
}
} // namespace eez::daily

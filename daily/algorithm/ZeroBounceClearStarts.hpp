#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ZeroBounceClearStarts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ZeroBounceClearStarts.hpp.html
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ZeroBounceStart {
    std::size_t index;
    int direction;
};
// Start on 0. Move over 0, and on a positive cell decrement once and reverse before moving.
inline std::optional<std::vector<ZeroBounceStart>>
zero_bounce_clear_starts(std::span<const int> p) {
    if (p.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("bounce length");
    std::int64_t l = 0, r = 0;
    for (int x : p) {
        if (x < 0)
            return std::nullopt;
        r += x;
    }
    std::vector<ZeroBounceStart> out;
    for (std::size_t i = 0; i < p.size(); ++i) {
        r -= p[i];
        if (!p[i]) {
            if (l == r || l == r + 1)
                out.push_back({i, -1});
            if (l == r || r == l + 1)
                out.push_back({i, 1});
        }
        l += p[i];
    }
    return out;
}
} // namespace eez::daily

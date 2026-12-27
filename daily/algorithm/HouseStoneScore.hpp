#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HouseStoneScore.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HouseStoneScore.hpp.html
#include <algorithm>
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::array<std::size_t, 2>
house_stone_score(std::uint32_t h, std::uint32_t s, std::span<const std::pair<std::int32_t, std::int32_t>> a,
                  std::span<const std::pair<std::int32_t, std::int32_t>> b) {
    using U = std::uint64_t;
    if (h > 1000000000 || s > 1000000000)
        throw std::out_of_range("radius limit");
    U rad = U(h + s) * (h + s);
    auto dist = [](auto p) {
        auto [x, y] = p;
        if (x < -1000000000 || x > 1000000000 || y < -1000000000 || y > 1000000000)
            throw std::out_of_range("coordinate limit");
        return U(std::int64_t(x) * x + std::int64_t(y) * y);
    };
    std::array<std::size_t, 2> ret{};
    std::array<U, 2> near{rad, rad};
    std::array sides{a, b};
    for (unsigned k = 0; k < 2; ++k)
        for (auto p : sides[k])
            near[k] = std::min(near[k], dist(p));
    for (unsigned k = 0; k < 2; ++k)
        for (auto p : sides[k])
            ret[k] += dist(p) <= near[k ^ 1];
    return ret;
}
} // namespace eez::daily

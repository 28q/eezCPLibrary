#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwinDivisionAuthorKits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwinDivisionAuthorKits.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t twin_division_author_kits(std::span<const std::array<std::uint32_t, 3>> a) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("authors");
    U x = 0, y = 0, s = 0;
    for (auto [h, m, e] : a) {
        x += std::min(h, m);
        y += std::min(e, m);
        s += std::min<U>(m, U(h) + e);
    }
    return std::min({x, y, s / 2});
}
} // namespace eez::daily

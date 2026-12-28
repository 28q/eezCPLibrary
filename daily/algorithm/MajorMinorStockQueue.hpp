#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MajorMinorStockQueue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MajorMinorStockQueue.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline bool major_minor_stock_queue(std::uint64_t a, std::uint64_t b, std::uint64_t major,
                                    std::uint64_t minor) {
    if (std::max({a, b, major, minor}) > 1000000000000000000ULL)
        throw std::out_of_range("stock");
    return minor <= std::min(a, b) && major + minor <= a + b;
}
} // namespace eez::daily

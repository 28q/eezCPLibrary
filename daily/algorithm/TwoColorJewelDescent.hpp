#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoColorJewelDescent.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoColorJewelDescent.hpp.html
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
struct JewelDescentCounts {
    std::uint64_t red, blue;
};
inline JewelDescentCounts two_color_jewel_descent(unsigned n, std::uint32_t x, std::uint32_t y) {
    if (!n || n > 1000000)
        throw std::out_of_range("jewel level");
    using U = std::uint64_t;
    auto addmul = [](U a, U b, U c) {
        if (c && b > (std::numeric_limits<U>::max() - a) / c)
            throw std::overflow_error("jewel yield");
        return a + b * c;
    };
    U red = 0, blue = 1;
    for (unsigned level = 1; level < n; ++level) {
        blue = addmul(red, y, blue);
        red = addmul(red, x, blue);
    }
    return {red, blue};
}
} // namespace eez::daily

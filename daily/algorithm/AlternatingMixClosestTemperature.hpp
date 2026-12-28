#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AlternatingMixClosestTemperature.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AlternatingMixClosestTemperature.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline unsigned alternating_mix_closest_temperature(unsigned h, unsigned c, unsigned t) {
    using U = std::uint64_t;
    if (h > 1000000 || c >= h || t < c || t > h)
        throw std::invalid_argument("temperatures");
    if (2 * t <= h + c)
        return 2;
    U d = 2 * t - h - c, e = h - t, k = e / d;
    U a = 2 * k + 1, b = a + 2;
    return static_cast<unsigned>((e - k * d) * b <= ((k + 1) * d - e) * a ? a : b);
}
} // namespace eez::daily

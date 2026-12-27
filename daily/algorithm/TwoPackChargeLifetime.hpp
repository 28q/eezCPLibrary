#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPackChargeLifetime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPackChargeLifetime.hpp.html
#include <cstdint>

namespace eez::daily {
inline std::uint64_t two_pack_charge_lifetime(std::uint32_t a, std::uint32_t b) {
    if (!a || !b || (a == 1 && b == 1))
        return 0;
    return std::uint64_t(a) + b - (a % 3 == b % 3 ? 3 : 2);
}
} // namespace eez::daily

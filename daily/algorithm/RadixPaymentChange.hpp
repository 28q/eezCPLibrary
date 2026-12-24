#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RadixPaymentChange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RadixPaymentChange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_radix_coin_actions_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_radix_coin_actions_detail
inline std::uint64_t minimum_radix_coin_actions(std::span<const std::uint32_t> digits,
                                                std::uint32_t base) {
    using namespace minimum_radix_coin_actions_detail;

    check(digits.size());
    if (base < 2)
        throw std::invalid_argument("base must be at least two");
    U none = 0, carry = 0;
    bool has = false;
    for (U d : digits) {
        if (d >= base)
            throw std::invalid_argument("invalid digit");
        U a = none + d, b = none + base - d;
        if (has) {
            a = std::min(a, carry + d + 1);
            b = std::min(b, carry + base - d - 1);
        }
        none = a;
        carry = b;
        has = true;
    }
    return has ? std::min(none, carry + 1) : 0;
}
} // namespace eez::daily

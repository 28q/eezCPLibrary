#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoPilePayment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoPilePayment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace two_pile_payments_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace two_pile_payments_detail
inline std::optional<std::uint64_t> two_pile_payments(std::span<const std::uint32_t> p,
                                                      std::uint32_t a, std::uint32_t b) {
    using namespace two_pile_payments_detail;

    check(p.size());
    if (p.size() != 2)
        return std::nullopt;
    U s = U(p[0]) + p[1], v = U(a) + b;
    if (!v)
        return s ? std::optional<std::uint64_t>{} : std::optional<std::uint64_t>{0};
    if (s % v)
        return std::nullopt;
    U t = s / v;
    if (a < b)
        std::swap(a, b);
    if (U(p[0]) < t * b)
        return std::nullopt;
    U extra = U(p[0]) - t * b;
    if (a == b) {
        if (extra)
            return std::nullopt;
    } else if (extra % (a - b) || extra / (a - b) > t)
        return std::nullopt;
    return t;
}
} // namespace eez::daily

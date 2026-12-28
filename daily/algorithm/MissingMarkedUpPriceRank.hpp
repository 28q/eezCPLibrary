#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MissingMarkedUpPriceRank.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MissingMarkedUpPriceRank.hpp.html
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t missing_marked_up_price_rank(std::uint32_t d, std::uint32_t t, std::uint64_t k) {
    using U = std::uint64_t;
    U p = U(d) + t;
    if (!k || !d || !t || p > std::numeric_limits<std::uint32_t>::max())
        throw std::invalid_argument("positive bounded scale");
    auto q = (k - 1) / t, r = (k - 1) % t + 1, tail = (p * r - 1) / t;
    if (q > (std::numeric_limits<U>::max() - tail) / p)
        throw std::overflow_error("rank");
    return q * p + tail;
}
} // namespace eez::daily

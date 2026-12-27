#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DisjointChangePaymentChoices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DisjointChangePaymentChoices.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t disjoint_change_payment_choices(std::span<const std::uint64_t> coins,
                                                     std::uint64_t price) {
    using U = std::uint64_t;
    if (coins.empty() || coins.size() > 64 || coins[0] != 1)
        throw std::invalid_argument("coin chain");
    std::array<U, 2> c{1, 0};
    for (std::size_t i = 1; i < coins.size(); ++i) {
        if (coins[i] <= coins[i - 1] || coins[i] % coins[i - 1])
            throw std::invalid_argument("non-divisible coin chain");
        U r = coins[i] / coins[i - 1], d = price / coins[i - 1] % r;
        std::array<U, 2> x{};
        for (unsigned carry = 0; carry < 2; ++carry) {
            auto s = d + carry;
            if (s < r)
                x[0] += c[carry];
            if (s)
                x[1] += c[carry];
        }
        c = x;
    }
    return c[0] + c[1];
}
} // namespace eez::daily

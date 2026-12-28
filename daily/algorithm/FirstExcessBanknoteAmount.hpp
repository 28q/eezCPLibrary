#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FirstExcessBanknoteAmount.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FirstExcessBanknoteAmount.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct ExcessBanknotePlan {
    std::uint64_t amount;
    std::vector<std::uint64_t> counts;
};
inline ExcessBanknotePlan first_excess_banknote_amount(std::span<const std::uint64_t> coins,
                                                       std::uint64_t cap) {
    using U = std::uint64_t;
    const auto mx = std::numeric_limits<U>::max();
    if (coins.empty() || coins.front() != 1)
        throw std::invalid_argument("unit coin required");
    for (std::size_t i = 1; i < coins.size(); ++i)
        if (coins[i] <= coins[i - 1] || coins[i] % coins[i - 1])
            throw std::invalid_argument("non-divisible coin chain");
    if (cap == mx)
        throw std::overflow_error("amount");
    U left = cap + 1;
    ExcessBanknotePlan z{0, std::vector<U>(coins.size())};
    for (std::size_t i = 0; i < coins.size(); ++i) {
        U use = i + 1 == coins.size() ? left : std::min(left, coins[i + 1] / coins[i] - 1);
        if (use > (mx - z.amount) / coins[i])
            throw std::overflow_error("amount");
        z.amount += use * coins[i];
        z.counts[i] = use;
        left -= use;
    }
    return z;
}
} // namespace eez::daily

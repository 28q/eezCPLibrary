#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CashLimitedWholeShareTrading.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CashLimitedWholeShareTrading.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t cash_limited_whole_share_trading(std::span<const std::uint32_t> p, std::uint64_t cash,
                                                      std::uint32_t cap) {
    using U = std::uint64_t;
    for (auto x : p)
        if (!x)
            throw std::invalid_argument("zero price");
    for (std::size_t i = 1; i < p.size(); ++i)
        if (p[i] > p[i - 1]) {
            auto g = std::min<U>(cap, cash / p[i - 1]) * (p[i] - p[i - 1]);
            if (g > std::numeric_limits<U>::max() - cash)
                throw std::overflow_error("cash");
            cash += g;
        }
    return cash;
}
} // namespace eez::daily

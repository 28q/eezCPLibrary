#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GreedyJewelStallPrices.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GreedyJewelStallPrices.hpp.html
#include <cstdint>
#include <optional>
#include <vector>

namespace eez::daily {
inline std::optional<std::vector<std::uint64_t>> greedy_jewel_stall_prices(std::uint64_t n, std::uint64_t k) {
    using V = std::vector<std::uint64_t>;
    if (!k)
        return V{};
    if (k == n)
        return V{1};
    if (k > n / 2 + n % 2)
        return std::nullopt;
    if (k == 1)
        return V{n};
    return V{n - k + 1, 1};
}
} // namespace eez::daily

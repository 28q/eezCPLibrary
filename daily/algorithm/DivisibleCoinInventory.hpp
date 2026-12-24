#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DivisibleCoinInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DivisibleCoinInventory.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace divisible_inventory_payment_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace divisible_inventory_payment_detail
inline std::optional<std::vector<std::uint32_t>>
divisible_inventory_payment(std::span<const std::uint32_t> d, std::span<const std::uint32_t> stock,
                            std::uint64_t target) {
    using namespace divisible_inventory_payment_detail;

    check(d.size());
    check(stock.size());
    if (d.size() != stock.size())
        throw std::invalid_argument("length mismatch");
    for (std::size_t i = 0; i < d.size(); ++i)
        if (!d[i] || (i && (d[i] <= d[i - 1] || d[i] % d[i - 1])))
            throw std::invalid_argument("denominations must form a divisibility chain");
    std::vector<std::uint32_t> use(d.size());
    for (std::size_t i = d.size(); i-- > 0;) {
        U take = std::min<U>(stock[i], target / d[i]);
        use[i] = static_cast<std::uint32_t>(take);
        target -= take * d[i];
    }
    if (target)
        return std::nullopt;
    return use;
}
} // namespace eez::daily

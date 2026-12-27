#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PeriodicStockConsumptionBounds.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PeriodicStockConsumptionBounds.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
struct StockConsumptionBounds {
    std::uint64_t free_use = 0, constant_use = 0;
    std::uint32_t interval_rate = 0;
};
inline StockConsumptionBounds periodic_stock_consumption_bounds(std::span<const std::uint32_t> a) {
    if (a.size() > 1000000)
        throw std::length_error("observation count");
    StockConsumptionBounds z;
    for (std::size_t i = 1; i < a.size(); ++i)
        if (a[i - 1] > a[i]) {
            auto drop = a[i - 1] - a[i];
            z.free_use += drop;
            z.interval_rate = std::max(z.interval_rate, drop);
        }
    for (std::size_t i = 1; i < a.size(); ++i)
        z.constant_use += std::min(a[i - 1], z.interval_rate);
    return z;
}
} // namespace eez::daily

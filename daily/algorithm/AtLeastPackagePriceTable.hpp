#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AtLeastPackagePriceTable.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AtLeastPackagePriceTable.hpp.html
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::optional<std::uint64_t>>
at_least_package_price_table(std::span<const std::pair<std::uint32_t, std::uint32_t>> offers,
                             unsigned limit) {
    if (limit > 1000000)
        throw std::length_error("demand table");
    for (auto [n, p] : offers) {
        (void)p;
        if (!n)
            throw std::invalid_argument("empty package");
    }
    std::vector<std::optional<std::uint64_t>> d(limit + 1);
    d[0] = 0;
    for (unsigned i = 1; i <= limit; ++i)
        for (auto [n, p] : offers) {
            auto j = i > n ? i - n : 0u;
            if (d[j]) {
                auto price = *d[j] + p;
                if (!d[i] || price < *d[i])
                    d[i] = price;
            }
        }
    return d;
}
} // namespace eez::daily

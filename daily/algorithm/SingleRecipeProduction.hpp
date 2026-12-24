#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SingleRecipeProduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SingleRecipeProduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace maximum_affordable_recipe_copies_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_affordable_recipe_copies_detail
inline std::optional<std::uint64_t>
maximum_affordable_recipe_copies(std::span<const std::uint32_t> recipe,
                                 std::span<const std::uint32_t> stock,
                                 std::span<const std::uint32_t> price, std::uint32_t budget) {
    using namespace maximum_affordable_recipe_copies_detail;

    check(recipe.size());
    check(stock.size());
    check(price.size());
    if (recipe.size() != stock.size() || recipe.size() != price.size())
        throw std::invalid_argument("different lengths");
    U bound = std::numeric_limits<U>::max();
    for (std::size_t i = 0; i < recipe.size(); ++i)
        if (recipe[i] && price[i])
            bound = std::min<U>(bound, (U(stock[i]) + budget / price[i]) / recipe[i]);
    if (bound == std::numeric_limits<U>::max())
        return std::nullopt;
    auto ok = [&](U t) {
        U left = budget;
        for (std::size_t i = 0; i < recipe.size(); ++i)
            if (recipe[i] && price[i]) {
                if (t > (U(stock[i]) + left / price[i]) / recipe[i])
                    return false;
                U used = t * recipe[i];
                if (used > stock[i])
                    left -= (used - stock[i]) * price[i];
            }
        return true;
    };
    U lo = 0, hi = bound + 1;
    while (lo + 1 < hi) {
        U m = (lo + hi) / 2;
        if (ok(m))
            lo = m;
        else
            hi = m;
    }
    return lo;
}
} // namespace eez::daily

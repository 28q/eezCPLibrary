#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReversibleTwoIngredientKits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReversibleTwoIngredientKits.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct TwoIngredientKits {
    std::uint64_t first, second;
};
inline TwoIngredientKits reversible_two_ingredient_kits(std::uint64_t red, std::uint64_t blue,
                                                        std::uint32_t a, std::uint32_t b) {
    using U = std::uint64_t;
    if (std::max(red, blue) > 1000000000000000000ULL || (!a && !b))
        throw std::invalid_argument("kit bounds");
    U base = std::min(a, b), d = std::max(a, b) - base;
    auto pack = [&](U t) -> std::optional<TwoIngredientKits> {
        if (base && t > std::min(red, blue) / base)
            return std::nullopt;
        if (!d)
            return TwoIngredientKits{t, 0};
        U x = std::min(t, (red - t * base) / d), y = t - x;
        if (y > (blue - t * base) / d)
            return std::nullopt;
        return a > b ? TwoIngredientKits{x, y} : TwoIngredientKits{y, x};
    };
    U lo = 0, hi = (red + blue) / (U(a) + b) + 1;
    while (hi - lo > 1) {
        auto m = (lo + hi) / 2;
        if (pack(m))
            lo = m;
        else
            hi = m;
    }
    return *pack(lo);
}
} // namespace eez::daily

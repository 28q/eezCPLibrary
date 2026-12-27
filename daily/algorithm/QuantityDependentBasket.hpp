#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuantityDependentBasket.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuantityDependentBasket.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct QuantityDependentBasketPlan {
    std::uint64_t cost;
    std::vector<std::size_t> items;
};
inline QuantityDependentBasketPlan
quantity_dependent_basket(std::span<const std::pair<std::uint32_t, std::uint32_t>> a, std::uint64_t budget) {
    using U = std::uint64_t;
    if (a.size() > 1000000)
        throw std::length_error("basket size");
    std::vector<std::pair<U, std::size_t>> prices(a.size());
    auto fit = [&](std::size_t k) -> std::optional<U> {
        for (std::size_t i = 0; i < a.size(); ++i)
            prices[i] = {a[i].first + U(k) * a[i].second, i};
        std::sort(prices.begin(), prices.end());
        U spent = 0;
        for (std::size_t i = 0; i < k; ++i) {
            if (prices[i].first > budget - spent)
                return std::nullopt;
            spent += prices[i].first;
        }
        return spent;
    };
    std::size_t l = 0, h = a.size() + 1;
    while (h - l > 1) {
        auto m = l + (h - l) / 2;
        if (fit(m))
            l = m;
        else
            h = m;
    }
    QuantityDependentBasketPlan z{*fit(l), {}};
    for (std::size_t i = 0; i < l; ++i)
        z.items.push_back(prices[i].second);
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PrefixHullPurchaseCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PrefixHullPurchaseCost.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct HullPurchaseOffer {
    std::int32_t left, right;
    std::uint32_t price;
};
struct HullPurchasePlan {
    std::uint64_t cost;
    std::size_t first, second;
};
inline std::vector<HullPurchasePlan> prefix_hull_purchase_cost(std::span<const HullPurchaseOffer> items) {
    using U = std::uint64_t;
    std::int32_t l = 0, r = 0;
    std::size_t a = 0, b = 0;
    std::optional<std::size_t> whole;
    std::vector<HullPurchasePlan> res;
    for (std::size_t i = 0; i < items.size(); ++i) {
        auto [x, y, c] = items[i];
        if (x > y)
            throw std::invalid_argument("backwards interval");
        if (!i || x < l) {
            l = x;
            a = i;
            whole.reset();
        }
        if (!i || y > r) {
            r = y;
            b = i;
            whole.reset();
        }
        if (x == l && c < items[a].price)
            a = i;
        if (y == r && c < items[b].price)
            b = i;
        if (x == l && y == r && (!whole || c < items[*whole].price))
            whole = i;
        HullPurchasePlan z{U(items[a].price) + items[b].price, a, b};
        if (whole && items[*whole].price <= z.cost)
            z = {items[*whole].price, *whole, *whole};
        res.push_back(z);
    }
    return res;
}
} // namespace eez::daily

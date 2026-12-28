#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PerPeriodPriceMenuInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PerPeriodPriceMenuInventory.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <set>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct PeriodPricingPlan {
    std::uint64_t revenue;
    std::vector<std::size_t> choice;
};
inline PeriodPricingPlan per_period_price_menu_inventory(
    unsigned stock, const std::vector<std::vector<std::pair<std::uint32_t, std::uint32_t>>> &menus) {
    using U = std::uint64_t;
    if (menus.empty())
        return {0, {}};
    if (stock > 1000000)
        throw std::length_error("inventory");
    std::size_t work = 0;
    for (const auto &v : menus) {
        if (v.empty())
            throw std::invalid_argument("empty price menu");
        if (v.size() > 50000000ULL / (stock + 1) - work)
            throw std::length_error("price trials");
        work += v.size();
        std::set<std::uint32_t> seen;
        for (auto [p, d] : v) {
            (void)d;
            if (!seen.insert(p).second)
                throw std::invalid_argument("duplicate price");
        }
    }
    if (menus.size() > 5000000ULL / (stock + 1))
        throw std::length_error("price states");
    std::vector<U> dp(stock + 1), next(stock + 1);
    std::vector<std::vector<std::size_t>> take(menus.size(), std::vector<std::size_t>(stock + 1));
    for (auto w = menus.size(); w-- > 0;) {
        for (unsigned i = 0; i <= stock; ++i) {
            U best = 0;
            std::size_t j = 0;
            for (std::size_t k = 0; k < menus[w].size(); ++k) {
                auto [p, d] = menus[w][k];
                auto x = std::min<std::uint32_t>(i, d);
                U t = U(x) * p + dp[i - x];
                if (t > best || (t == best && p < menus[w][j].first)) {
                    best = t;
                    j = k;
                }
            }
            next[i] = best;
            take[w][i] = j;
        }
        dp.swap(next);
    }
    PeriodPricingPlan z{dp[stock], {}};
    for (std::size_t w = 0; w < menus.size(); ++w) {
        auto j = take[w][stock];
        z.choice.push_back(j);
        stock -= std::min<std::uint32_t>(stock, menus[w][j].second);
    }
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneSharedGiftShop.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneSharedGiftShop.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SharedGiftShopPlan {
    std::int32_t threshold;
    std::vector<std::size_t> shop;
};
inline SharedGiftShopPlan one_shared_gift_shop(std::span<const std::vector<std::int32_t>> a) {
    if (a.empty() || a[0].size() < 2)
        throw std::invalid_argument("store and recipient counts");
    auto n = a[0].size();
    std::vector<std::size_t> best(n);
    std::int32_t shared = std::numeric_limits<std::int32_t>::min();
    std::size_t shop = 0, x = 0, y = 1;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i].size() != n)
            throw std::invalid_argument("rectangular table");
        std::size_t u = 0, v = 1;
        if (a[i][v] > a[i][u])
            std::swap(u, v);
        for (std::size_t j = 0; j < n; ++j) {
            if (a[i][j] > a[best[j]][j])
                best[j] = i;
            if (j < 2)
                continue;
            if (a[i][j] > a[i][u]) {
                v = u;
                u = j;
            } else if (a[i][j] > a[i][v])
                v = j;
        }
        if (!i || a[i][v] > shared) {
            shop = i;
            x = u;
            y = v;
            shared = a[i][v];
        }
    }
    auto ans = shared;
    for (std::size_t j = 0; j < n; ++j)
        ans = std::min(ans, a[best[j]][j]);
    best[x] = best[y] = shop;
    return {ans, std::move(best)};
}
} // namespace eez::daily

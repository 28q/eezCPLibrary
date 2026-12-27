#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReviewLimitedStorePrice.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReviewLimitedStorePrice.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct ReviewPricePlan {
    std::uint64_t revenue;
    std::uint32_t price;
    std::size_t customers, bad;
};
inline ReviewPricePlan
review_limited_store_price(std::span<const std::pair<std::uint32_t, std::uint32_t>> buyers,
                           std::size_t limit) {
    if (buyers.size() > 1000000)
        throw std::length_error("customer count");
    std::vector<std::uint32_t> a, b;
    for (auto [l, r] : buyers) {
        if (l > r)
            throw std::invalid_argument("threshold order");
        a.push_back(l);
        b.push_back(r);
    }
    std::sort(a.begin(), a.end());
    std::sort(b.begin(), b.end());
    ReviewPricePlan z{0, 0, b.size(), 0};
    auto test = [&](auto p) {
        auto n = static_cast<std::size_t>(b.end() - std::lower_bound(b.begin(), b.end(), p)),
             good = static_cast<std::size_t>(a.end() - std::lower_bound(a.begin(), a.end(), p));
        auto rev = std::uint64_t(p) * n;
        if (n - good <= limit && (rev > z.revenue || (rev == z.revenue && p < z.price)))
            z = {rev, p, n, n - good};
    };
    for (auto p : a)
        test(p);
    for (auto p : b)
        test(p);
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuadraticVendorBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuadraticVendorBudget.hpp.html
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct QuadraticPurchase {
    std::uint64_t units = 0, cost = 0;
    std::vector<std::uint64_t> counts;
};
inline QuadraticPurchase quadratic_vendor_budget(std::span<const std::uint32_t> p, std::uint64_t budget) {
    using U = std::uint64_t;
    if (budget > 1000000000000000000ULL)
        throw std::out_of_range("budget <=1e18");
    for (auto x : p)
        if (!x)
            throw std::invalid_argument("positive price");
    auto cost = [&](U t) {
        U sum = 0;
        for (auto x : p) {
            auto k = (t / x + 1) / 2;
            if (k && (budget - sum) / x / k < k)
                return budget + 1;
            sum += U(x) * k * k;
        }
        return sum;
    };
    U lo = 0, hi = budget + 1;
    while (hi - lo > 1) {
        U t = (hi + lo) / 2;
        if (cost(t) <= budget)
            lo = t;
        else
            hi = t;
    }
    QuadraticPurchase z;
    z.cost = cost(lo);
    for (auto x : p) {
        U k = (lo / x + 1) / 2;
        if ((2 * k + 1) * x == lo + 1 && budget - z.cost >= lo + 1) {
            z.cost += lo + 1;
            ++k;
        }
        z.units += k;
        z.counts.push_back(k);
    }
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SeparatedCurrencyPairPurchase.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SeparatedCurrencyPairPurchase.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CurrencyItem {
    std::size_t currency;
    std::uint32_t price, value;
};
struct CurrencyPair {
    std::uint64_t value;
    std::size_t first, second;
};
inline std::optional<CurrencyPair> separated_currency_pair_purchase(std::span<const CurrencyItem> a,
                                                                    std::span<const std::uint32_t> b) {
    std::vector<std::vector<std::size_t>> g(b.size());
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (a[i].currency >= b.size())
            throw std::out_of_range("currency");
        if (a[i].price <= b[a[i].currency])
            g[a[i].currency].push_back(i);
    }
    std::optional<std::size_t> other;
    std::optional<CurrencyPair> z;
    auto offer = [&](auto i, auto j) {
        auto v = std::uint64_t(a[i].value) + a[j].value;
        if (!z || z->value < v)
            z = CurrencyPair{v, i, j};
    };
    for (std::size_t j = 0; j < g.size(); ++j) {
        auto &p = g[j];
        if (p.empty())
            continue;
        std::sort(p.begin(), p.end(), [&](auto x, auto y) { return a[x].price < a[y].price; });
        std::vector<std::size_t> best;
        for (std::size_t i = 0; i < p.size(); ++i) {
            auto m = std::upper_bound(p.begin(), p.begin() + i, b[j] - a[p[i]].price,
                                      [&](auto cost, auto id) { return cost < a[id].price; });
            if (m != p.begin())
                offer(p[i], best[static_cast<std::size_t>(m - p.begin() - 1)]);
            best.push_back(i && a[best.back()].value >= a[p[i]].value ? best.back() : p[i]);
        }
        if (other)
            offer(*other, best.back());
        if (!other || a[*other].value < a[best.back()].value)
            other = best.back();
    }
    return z;
}
} // namespace eez::daily

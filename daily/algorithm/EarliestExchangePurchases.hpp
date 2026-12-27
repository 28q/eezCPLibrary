#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestExchangePurchases.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestExchangePurchases.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct EarliestExchangePlan {
    std::size_t day;
    std::uint64_t cost;
    std::vector<std::pair<std::size_t, std::size_t>> purchases;
};
inline std::optional<EarliestExchangePlan>
earliest_exchange_purchases(std::span<const std::vector<std::uint32_t>> rates,
                            std::span<const std::pair<std::size_t, std::uint32_t>> goods, std::size_t k,
                            std::uint64_t budget) {
    using U = std::uint64_t;
    if (!k)
        throw std::invalid_argument("nonzero count");
    if (rates.empty())
        return std::nullopt;
    auto d = rates.front().size();
    std::vector<std::vector<std::size_t>> p(rates.size());
    for (std::size_t c = 0; c < rates.size(); ++c) {
        if (rates[c].size() != d)
            throw std::invalid_argument("ragged rates");
        p[c].resize(d);
        for (std::size_t j = 0; j < d; ++j)
            p[c][j] = j && rates[c][p[c][j - 1]] <= rates[c][j] ? p[c][j - 1] : j;
    }
    for (auto [c, x] : goods) {
        (void)x;
        if (c >= rates.size())
            throw std::out_of_range("goods currency");
    }
    if (k > goods.size() || !d)
        return std::nullopt;
    auto plan = [&](std::size_t day) -> std::optional<EarliestExchangePlan> {
        std::vector<std::pair<U, std::size_t>> v;
        for (std::size_t i = 0; i < goods.size(); ++i) {
            auto [c, x] = goods[i];
            v.emplace_back(U(x) * rates[c][p[c][day]], i);
        }
        std::sort(v.begin(), v.end());
        EarliestExchangePlan z{day, 0, {}};
        for (std::size_t j = 0; j < k; ++j) {
            auto [val, i] = v[j];
            if (val > budget - z.cost)
                return std::nullopt;
            z.cost += val;
            z.purchases.emplace_back(i, p[goods[i].first][day]);
        }
        return z;
    };
    std::size_t l = 0, r = d;
    while (l < r) {
        auto m = l + (r - l) / 2;
        if (plan(m))
            r = m;
        else
            l = m + 1;
    }
    if (l == d)
        return std::nullopt;
    return plan(l);
}
} // namespace eez::daily

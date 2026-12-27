#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PreparationAndPrebuiltOffers.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PreparationAndPrebuiltOffers.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <iterator>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct PreparationOffersPlan {
    std::uint64_t time;
    std::optional<std::size_t> speed, stock;
};
inline PreparationOffersPlan preparation_and_prebuilt_offers(
    std::uint32_t n, std::uint32_t unit, std::span<const std::pair<std::uint32_t, std::uint32_t>> speed,
    std::span<const std::pair<std::uint32_t, std::uint32_t>> stock, std::uint32_t budget) {
    using U = std::uint32_t;
    std::vector<std::pair<U, std::size_t>> p;
    for (std::size_t i = 0; i < stock.size(); ++i)
        p.emplace_back(stock[i].first, i);
    std::sort(p.begin(), p.end());
    for (std::size_t i = 1; i < p.size(); ++i)
        if (stock[p[i - 1].second].second > stock[p[i].second].second)
            p[i].second = p[i - 1].second;
    PreparationOffersPlan z{std::uint64_t(n) * unit, {}, {}};
    for (std::size_t j = 0; j <= speed.size(); ++j) {
        auto [price, t] = j == speed.size() ? std::pair{0u, unit} : speed[j];
        if (price > budget)
            continue;
        auto it = std::upper_bound(p.begin(), p.end(), budget - price,
                                   [](U val, const auto &row) { return val < row.first; });
        U take = 0;
        std::optional<std::size_t> piece;
        if (it != p.begin()) {
            piece = std::prev(it)->second;
            take = std::min(n, stock[*piece].second);
        }
        auto time = std::uint64_t(n - take) * t;
        if (time < z.time)
            z = {time, j == speed.size() ? std::nullopt : std::optional<std::size_t>(j), piece};
    }
    return z;
}
} // namespace eez::daily

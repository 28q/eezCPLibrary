#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestTaggedStockDispatch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestTaggedStockDispatch.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <map>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct TaggedSaleItem {
    std::uint32_t price;
    std::vector<std::uint32_t> tags;
};
inline std::vector<std::optional<std::size_t>>
cheapest_tagged_stock_dispatch(std::span<const TaggedSaleItem> items, std::span<const std::uint32_t> wants) {
    using T = std::pair<std::uint32_t, std::size_t>;
    std::map<std::uint32_t, std::vector<T>> groups;
    for (std::size_t i = 0; i < items.size(); ++i)
        for (auto t : items[i].tags)
            groups[t].emplace_back(items[i].price, i);
    for (auto &[t, g] : groups) {
        (void)t;
        std::sort(g.begin(), g.end(), std::greater<>());
    }
    std::vector<bool> sold(items.size());
    std::vector<std::optional<std::size_t>> z;
    for (auto t : wants) {
        auto it = groups.find(t);
        if (it == groups.end()) {
            z.push_back(std::nullopt);
            continue;
        }
        auto &g = it->second;
        while (!g.empty() && sold[g.back().second])
            g.pop_back();
        if (g.empty()) {
            z.push_back(std::nullopt);
            continue;
        }
        auto i = g.back().second;
        g.pop_back();
        sold[i] = true;
        z.push_back(i);
    }
    return z;
}
} // namespace eez::daily

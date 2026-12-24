#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IntervalDemandBijection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IntervalDemandBijection.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace interval_item_bijection_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace interval_item_bijection_detail
inline std::optional<std::vector<std::size_t>>
interval_item_bijection(std::span<const std::uint32_t> low, std::span<const std::uint32_t> high,
                        std::span<const std::uint32_t> items) {
    using namespace interval_item_bijection_detail;

    check(low.size());
    check(high.size());
    check(items.size());
    if (low.size() != high.size() || low.size() != items.size())
        return std::nullopt;
    std::vector<std::size_t> order;
    std::map<std::pair<std::uint32_t, std::size_t>, bool> avail;
    for (std::size_t i = 0; i < low.size(); ++i) {
        if (low[i] > high[i])
            return std::nullopt;
        order.push_back(i);
        avail.emplace(std::pair{items[i], i}, true);
    }
    std::sort(order.begin(), order.end(),
              [&](auto i, auto j) { return high[i] != high[j] ? high[i] < high[j] : i < j; });
    std::vector<std::size_t> ans(order.size());
    for (auto i : order) {
        auto it = avail.lower_bound({low[i], 0});
        if (it == avail.end() || it->first.first > high[i])
            return std::nullopt;
        ans[i] = it->first.second;
        avail.erase(it);
    }
    return ans;
}
} // namespace eez::daily

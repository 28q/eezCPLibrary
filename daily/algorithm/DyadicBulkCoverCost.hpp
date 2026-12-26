#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBulkCoverCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBulkCoverCost.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> minimum_dyadic_cover_cost(std::span<const std::uint32_t> prices, std::uint32_t need) {
    if (prices.size()>32) throw std::length_error("at most 32 denominations");
    if (!need) return 0;
    if (prices.empty()) return std::nullopt;
    using U = std::uint64_t;
    std::vector<U> cost(prices.begin(),prices.end());
    for (std::size_t i=1; i<cost.size(); ++i) cost[i]=std::min(cost[i],2*cost[i-1]);
    U rem = need, paid=0, best=std::numeric_limits<U>::max();
    for (std::size_t i=cost.size(); i-->0;) {
        const U unit = U{1}<<i;
        paid+=(rem/unit)*cost[i]; rem%=unit;
        best=std::min(best,paid+(rem ? cost[i] : 0));
    }
    return best;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightPricedBuyerLots.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightPricedBuyerLots.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::vector<std::optional<std::size_t>>>
weight_priced_buyer_lots(std::span<const std::uint32_t> w,
                         std::span<const std::pair<std::uint32_t, std::uint32_t>> b) {
    using U = std::uint64_t;
    std::vector<std::size_t> p(w.size()), q(b.size());
    std::iota(p.begin(), p.end(), std::size_t{});
    std::iota(q.begin(), q.end(), std::size_t{});
    std::sort(p.begin(), p.end(), [&](auto i, auto j) { return w[i] > w[j]; });
    std::sort(q.begin(), q.end(), [&](auto i, auto j) { return b[i].second > b[j].second; });
    std::vector<std::optional<std::size_t>> who(w.size());
    U z = 0;
    std::size_t t = 0;
    for (auto j : q)
        for (unsigned i = 0; i < b[j].first && t < p.size(); ++i) {
            auto x = p[t++];
            auto d = U(w[x]) * b[j].second;
            if (d > std::numeric_limits<U>::max() - z)
                throw std::overflow_error("sale");
            z += d;
            who[x] = j;
        }
    return {z, who};
}
} // namespace eez::daily

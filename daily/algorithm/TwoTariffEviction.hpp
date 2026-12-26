#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoTariffEviction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoTariffEviction.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct EvictionItem { std::uint32_t space; unsigned cost; };
inline std::optional<std::uint64_t> minimum_two_tariff_eviction(std::span<const EvictionItem> items, std::uint64_t target) {
    if (items.size() >= std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many items");
    std::vector<std::uint64_t> p{0}, q{0};
    for (auto [space,cost] : items) {
        if (cost != 1 && cost != 2) throw std::invalid_argument("cost must be one or two");
        (cost == 1 ? p : q).push_back(space);
    }
    for (auto* a : {&p,&q}) {
        std::sort(a->begin()+1, a->end(), std::greater<>{});
        for (std::size_t i=1; i<a->size(); ++i) (*a)[i] += (*a)[i-1];
    }
    std::optional<std::uint64_t> best;
    for (std::size_t j=0; j<q.size(); ++j) {
        auto it = std::lower_bound(p.begin(),p.end(),target - std::min(target,q[j]));
        if (it == p.end()) continue;
        std::uint64_t c = static_cast<std::uint64_t>(it-p.begin()) + 2ULL*j;
        if (!best || c < *best) best = c;
    }
    return best;
}
} // namespace eez::daily

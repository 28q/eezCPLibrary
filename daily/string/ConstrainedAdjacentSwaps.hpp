#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/ConstrainedAdjacentSwaps.hpp
// https://28q.github.io/eezCPLibrary/daily/string/ConstrainedAdjacentSwaps.hpp.html
#include "AdjacentSwapStringDistance.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// Each listed pair is forbidden in both directions. Other distinct values may cross.
inline std::optional<AdjacentSwapStringDistance> constrained_adjacent_swaps(
    std::span<const std::int64_t> source,std::span<const std::int64_t> target,
    std::span<const std::pair<std::int64_t,std::int64_t>> forbidden) {
    const auto n=source.size();
    auto plan=adjacent_swap_distance(source,target);
    if (!plan || !n || forbidden.empty()) return plan;
    std::vector<std::int64_t> keys(source.begin(),source.end());
    std::sort(keys.begin(),keys.end());
    keys.erase(std::unique(keys.begin(),keys.end()),keys.end());
    auto id=[&](std::int64_t value) {
        const auto it=std::lower_bound(keys.begin(),keys.end(),value);
        return it==keys.end() || *it!=value?keys.size():std::size_t(it-keys.begin());
    };
    std::vector<std::vector<std::size_t>> blocked(keys.size());
    for (auto [x,y]:forbidden) {
        const auto a=id(x),b=id(y);
        if (a==b || a==keys.size() || b==keys.size()) continue;
        blocked[a].push_back(b); blocked[b].push_back(a);
    }
    for (auto& a:blocked) {
        std::sort(a.begin(),a.end());
        a.erase(std::unique(a.begin(),a.end()),a.end());
    }
    std::vector<std::size_t> target_position(n),largest(keys.size());
    for (std::size_t i=0;i<n;++i) target_position[plan->source_indices[i]]=i+1;
    for (std::size_t i=0;i<n;++i) {
        const auto a=id(source[i]),p=target_position[i];
        for (auto b:blocked[a]) if (largest[b]>p) return std::nullopt;
        largest[a]=std::max(largest[a],p);
    }
    return plan;
}

} // namespace eez::daily

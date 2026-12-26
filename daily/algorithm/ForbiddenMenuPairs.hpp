#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ForbiddenMenuPairs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ForbiddenMenuPairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct AllowedMenuPair { std::size_t left, right; std::uint64_t total; };
inline std::optional<AllowedMenuPair> best_allowed_menu_pair(std::span<const std::uint32_t> left, std::span<const std::uint32_t> right, std::span<const std::pair<std::size_t,std::size_t>> blocked) {
    std::vector<std::pair<std::size_t,std::size_t>> bad(blocked.begin(),blocked.end());
    for (auto [i,j] : bad) if (i>=left.size() || j>=right.size()) throw std::out_of_range("blocked pair");
    std::sort(bad.begin(),bad.end());
    std::vector<std::size_t> order(right.size());
    std::iota(order.begin(),order.end(),std::size_t{0});
    std::sort(order.begin(),order.end(),[&](auto i,auto j){return right[i]>right[j];});
    std::optional<AllowedMenuPair> best;
    for (std::size_t i=0; i<left.size(); ++i) for (auto j : order) {
        if (std::binary_search(bad.begin(),bad.end(),std::pair{i,j})) continue;
        const auto sum=std::uint64_t(left[i])+right[j];
        if (!best || sum>best->total) best=AllowedMenuPair{i,j,sum};
        break;
    }
    return best;
}
} // namespace eez::daily

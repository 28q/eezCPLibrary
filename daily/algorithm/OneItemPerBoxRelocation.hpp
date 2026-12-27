#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OneItemPerBoxRelocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OneItemPerBoxRelocation.hpp.html
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BoxRelocationPlan {
    std::uint64_t cost;
    std::vector<std::pair<std::size_t, std::size_t>> moves;
};
inline BoxRelocationPlan
one_item_per_box_relocation(std::span<const std::pair<std::size_t, std::uint32_t>> a) {
    auto n = a.size();
    if (n > 1000000)
        throw std::length_error("box count");
    std::vector<std::size_t> keep(n, n), empty;
    for (std::size_t i = 0; i < n; ++i) {
        auto [b, c] = a[i];
        if (b >= n)
            throw std::out_of_range("box");
        if (keep[b] == n || a[keep[b]].second < c)
            keep[b] = i;
    }
    for (std::size_t i = 0; i < n; ++i)
        if (keep[i] == n)
            empty.push_back(i);
    BoxRelocationPlan z{0, {}};
    for (std::size_t i = 0; i < n; ++i)
        if (keep[a[i].first] != i) {
            z.cost += a[i].second;
            z.moves.emplace_back(i, empty.back());
            empty.pop_back();
        }
    return z;
}
} // namespace eez::daily

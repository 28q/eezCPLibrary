#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/AdjacentSwapStringDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/string/AdjacentSwapStringDistance.hpp.html
#include "../algorithm/InversionCount.hpp"
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

struct AdjacentSwapStringDistance {
    std::uint64_t swaps;
    // For each target position, the matched original source index.
    std::vector<std::size_t> source_indices;
};

namespace adjacent_swap_string_detail {
struct Positions { std::vector<std::size_t> indices; std::size_t used = 0; };

template<class Lookup>
std::optional<AdjacentSwapStringDistance> solve(std::size_t n, Lookup lookup) {
    using U = std::uint64_t;
    constexpr auto max = std::numeric_limits<U>::max();
    static_assert(std::numeric_limits<std::size_t>::digits <= 64);
    if (n > 1) {
        const U a = n % 2 ? n : n / 2, b = n % 2 ? (n - 1) / 2 : n - 1;
        if (a > max / b) throw std::length_error("possible adjacent swap count exceeds uint64_t");
    }
    std::vector<std::size_t> order;
    order.reserve(n);
    for (std::size_t i = 0; i < n; ++i) {
        auto* p = lookup(i);
        if (!p || p->used == p->indices.size()) return std::nullopt;
        order.push_back(p->indices[p->used++]);
    }
    return AdjacentSwapStringDistance{inversion_count(order), std::move(order)};
}
} // namespace adjacent_swap_string_detail

inline std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::string_view from,
                                                                         std::string_view to) {
    if (from.size() != to.size()) return std::nullopt;
    std::array<adjacent_swap_string_detail::Positions, 256> positions;
    for (std::size_t i = 0; i < from.size(); ++i)
        positions[static_cast<unsigned char>(from[i])].indices.push_back(i);
    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i) {
        return &positions[static_cast<unsigned char>(to[i])];
    });
}

template<std::integral A, std::integral B, std::size_t E, std::size_t F>
    requires std::same_as<std::remove_cv_t<A>, std::remove_cv_t<B>>
std::optional<AdjacentSwapStringDistance> adjacent_swap_distance(std::span<A, E> from,
                                                                  std::span<B, F> to) {
    if (from.size() != to.size()) return std::nullopt;
    std::map<std::remove_cv_t<A>, adjacent_swap_string_detail::Positions> positions;
    for (std::size_t i = 0; i < from.size(); ++i) positions[from[i]].indices.push_back(i);
    return adjacent_swap_string_detail::solve(from.size(), [&](std::size_t i) {
        const auto p = positions.find(to[i]);
        return p == positions.end() ? nullptr : &p->second;
    });
}

} // namespace eez::daily

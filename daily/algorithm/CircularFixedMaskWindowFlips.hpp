#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularFixedMaskWindowFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularFixedMaskWindowFlips.hpp.html
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <optional>
#include <ranges>
#include <vector>

namespace eez::daily {
namespace circular_fixed_mask_detail {
// Fix the start at residue r to 0 and follow offsets +k until coming back.
// Return whether the final edge is consistent with the seed.
template<class Bit, class Visit>
bool walk(std::size_t n, std::size_t k, std::size_t r, Bit bit, Visit visit) {
    bool x = false;
    auto i = r;
    do {
        visit(i, x);
        i = i < n - k ? i + k : i - (n - k); // (i+k)%n without overflow
        x ^= bit(i) != bit(i ? i-1 : n-1);
    } while (i != r);
    return !x;
}

template<bool Witness, class P, class Q, class Emit>
std::optional<std::size_t> solve(const P& p, const Q& q, std::uint64_t mask,
                                 std::size_t k, Emit emit) {
    using A = std::ranges::range_value_t<P>;
    using B = std::ranges::range_value_t<Q>;
    static_assert(std::integral<A> && std::integral<B> && sizeof(A)<=8 && sizeof(B)<=8);
    const std::size_t n = p.size();
    if (n != q.size()) return std::nullopt;
    bool changed = false;
    for (std::size_t i = 0; i < n; ++i) {
        const auto delta = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);
        if (delta != 0 && delta != mask) return std::nullopt;
        changed |= delta != 0;
    }
    if (!changed) return 0; // covers empty, mask=0, k=0 and k>n (no legal move)
    if (!k || k > n) return std::nullopt;
    const auto bit = [&](std::size_t i) { return std::uint64_t(p[i]) != std::uint64_t(q[i]); };
    const auto g = std::gcd(n, k), len = n/g;
    const bool toggles = (k/g)%2 != 0;
    bool cover = false;
    std::size_t count = 0, cheapest = 0, penalty = len;
    for (std::size_t r = 0; r < g; ++r) {
        std::size_t ones = 0;
        if (!walk(n, k, r, bit, [&](std::size_t i, bool x) {
                ones += x;
                // Exactly the k starts covering position zero.
                if (x && (i == 0 || i > n-k)) cover = !cover;
            })) return std::nullopt;
        const auto zeros = len - ones;
        if (toggles && ones > zeros) cover = !cover;
        const auto lo = std::min(ones, zeros), gap = std::max(ones, zeros) - lo;
        count += lo;
        if (gap < penalty) { penalty = gap; cheapest = r; }
    }
    const bool repair = cover != bit(0);
    if (repair && !toggles) return std::nullopt;
    if (repair) count += penalty;
    if constexpr (Witness) {
        for (std::size_t r = 0; r < g; ++r) {
            std::size_t ones = 0;
            walk(n, k, r, bit, [&](std::size_t, bool x){ ones += x; });
            const bool invert = (ones > len - ones) != (repair && r == cheapest);
            walk(n, k, r, bit, [&](std::size_t i, bool x){ if (x != invert) emit(i); });
        }
    }
    return count;
}
} // namespace circular_fixed_mask_detail

// Each operation XORs the SAME mask over k consecutive cyclic cells. A plan is
// a minimum set of 0-based start indices, in unspecified order (moves commute).
template<class P, class Q>
std::optional<std::size_t> circular_fixed_mask_window_count(
        const P& p, const Q& q, std::uint64_t mask, std::size_t k) {
    return circular_fixed_mask_detail::solve<false>(p, q, mask, k, [](std::size_t){});
}
template<class P, class Q>
std::optional<std::vector<std::size_t>> circular_fixed_mask_window_plan(
        const P& p, const Q& q, std::uint64_t mask, std::size_t k) {
    std::vector<std::size_t> starts;
    if (!circular_fixed_mask_detail::solve<true>(p, q, mask, k,
            [&](std::size_t i){ starts.push_back(i); })) return std::nullopt;
    return starts;
}
} // namespace eez::daily

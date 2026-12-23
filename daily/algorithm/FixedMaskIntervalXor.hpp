#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FixedMaskIntervalXor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FixedMaskIntervalXor.hpp.html
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <ranges>
#include <type_traits>
#include <vector>

namespace eez::daily {

class FixedXorIntervals {
public:
    enum class Shape { all, prefix, suffix, fixed_length };
    static constexpr FixedXorIntervals all() { return {Shape::all, 0}; }
    static constexpr FixedXorIntervals prefix() { return {Shape::prefix, 0}; }
    static constexpr FixedXorIntervals suffix() { return {Shape::suffix, 0}; }
    static constexpr FixedXorIntervals fixed_length(std::size_t k) { return {Shape::fixed_length, k}; }
    constexpr Shape shape() const { return shape_; }
    constexpr std::size_t length() const { return length_; }
private:
    constexpr FixedXorIntervals(Shape s, std::size_t k) : shape_(s), length_(k) {}
    Shape shape_;
    std::size_t length_;
};

struct FixedMaskXorInterval {
    std::size_t left, right;  // [left, right)
};

namespace fixed_mask_interval_xor_detail {
template<class P, class Q, class Emit>
bool scan(const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed, Emit emit) {
    using A = std::ranges::range_value_t<P>;
    using B = std::ranges::range_value_t<Q>;
    static_assert(std::integral<A> && std::integral<B> && sizeof(A) <= sizeof(std::uint64_t)
                  && sizeof(B) <= sizeof(std::uint64_t));
    const std::size_t n = p.size();
    if (n != q.size()) return false;
    bool changed = false;
    for (std::size_t i = 0; i < n; ++i) {
        const auto d = std::uint64_t(p[i]) ^ std::uint64_t(q[i]);
        if (d && d != mask) return false;
        changed |= d != 0;
    }
    if (!changed) return true;

    const auto bit = [&](std::size_t i) { return std::uint64_t(p[i]) != std::uint64_t(q[i]); };
    using Shape = FixedXorIntervals::Shape;
    if (allowed.shape() == Shape::fixed_length) {
        const auto k = allowed.length();
        if (!k || k > n) return false;  // no nonempty interval of this length
        for (std::size_t r = 0; r < k; ++r) {
            bool start = false;
            for (std::size_t i = r;;) {
                // At boundary i, starts at i and ends from i-k jointly change coverage.
                start ^= bit(i) != (i && bit(i - 1));
                if (start) {
                    if (k > n - i) return false;
                    emit(i, i + k);
                }
                if (k >= n - i) break;
                i += k;
            }
        }
    } else {
        bool previous = false;
        std::size_t open = 0;
        for (std::size_t i = 0; i < n; ++i) {
            const bool b = bit(i);
            if (b != previous) {
                if (allowed.shape() == Shape::suffix) emit(i, n);
                else if (allowed.shape() == Shape::prefix) {
                    if (i) emit(0, i);
                } else if (b) open = i;
                else emit(open, i);
            }
            previous = b;
        }
        if (previous) {
            if (allowed.shape() == Shape::prefix) emit(0, n);
            if (allowed.shape() == Shape::all) emit(open, n);
        }
    }
    return true;
}
}  // namespace fixed_mask_interval_xor_detail

// Each move XORs exactly the same literal mask into all entries of one allowed
// nonempty interval. Different masks or index-dependent values are not supported.
template<class P, class Q>
std::optional<std::size_t> fixed_mask_interval_xor_count(
        const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed = FixedXorIntervals::all()) {
    std::size_t count = 0;
    if (!fixed_mask_interval_xor_detail::scan(p, q, mask, allowed,
            [&](std::size_t, std::size_t) { ++count; })) return std::nullopt;
    return count;
}

// Shortest witness. Its intervals commute and are not necessarily in starting-index order.
template<class P, class Q>
std::optional<std::vector<FixedMaskXorInterval>> fixed_mask_interval_xor_plan(
        const P& p, const Q& q, std::uint64_t mask, FixedXorIntervals allowed = FixedXorIntervals::all()) {
    std::vector<FixedMaskXorInterval> ranges;
    if (!fixed_mask_interval_xor_detail::scan(p, q, mask, allowed,
            [&](std::size_t l, std::size_t r) { ranges.push_back({l, r}); })) return std::nullopt;
    return ranges;
}

}  // namespace eez::daily

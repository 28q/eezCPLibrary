#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitRangeAdditionTransform.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitRangeAdditionTransform.hpp.html
#include <algorithm>
#include <array>
#include <concepts>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

namespace eez::daily {

enum class UnitRangeAdditionMode { signed_unit, increment_only };

// Total = hi * 2^64 + lo. Individual batch multiplicities fit in uint64_t.
struct UnitRangeAdditionCount {
    std::uint64_t hi = 0, lo = 0;
    bool operator==(const UnitRangeAdditionCount&) const = default;

    std::string decimal() const {
        if (!hi) return std::to_string(lo);
        std::array<std::uint32_t, 4> words{std::uint32_t(hi >> 32), std::uint32_t(hi),
                                           std::uint32_t(lo >> 32), std::uint32_t(lo)};
        std::string s;
        bool more;
        do {
            more = false;
            std::uint64_t rem = 0;
            for (auto& word : words) {
                const auto x = (rem << 32) | word;
                word = std::uint32_t(x / 10);
                rem = x % 10;
                more |= word != 0;
            }
            s.push_back(char('0' + rem));
        } while (more);
        std::reverse(s.begin(), s.end());
        return s;
    }
};

struct UnitRangeAdditionBatch {
    std::size_t left, right;    // [left, right)
    int delta;                 // +1 or -1
    std::uint64_t repeat;      // apply this unit operation repeat times
};

struct UnitRangeAdditionPlan {
    UnitRangeAdditionCount count;
    std::vector<UnitRangeAdditionBatch> batches;
};

namespace unit_range_addition_detail {
template<bool Witness, class P, class Q>
std::optional<UnitRangeAdditionPlan> solve(const P& p, const Q& q, UnitRangeAdditionMode mode) {
    using A = std::remove_cvref_t<decltype(p[0])>;
    using B = std::remove_cvref_t<decltype(q[0])>;
    static_assert(std::signed_integral<A> && std::signed_integral<B>
                  && std::numeric_limits<A>::digits <= 63 && std::numeric_limits<B>::digits <= 63);
    static_assert(std::numeric_limits<std::size_t>::digits <= 64);
    if (p.size() != q.size()) return std::nullopt;

    UnitRangeAdditionPlan result;
    std::vector<std::pair<std::size_t, std::uint64_t>> open;
    int sign = 0;
    std::uint64_t height = 0;
    auto boundary = [&](std::size_t i, int next_sign, std::uint64_t next) {
        const auto keep = sign == next_sign ? std::min(height, next) : std::uint64_t{0};
        if constexpr (Witness) {
            auto close = height - keep;
            while (close) {
                auto& [left, remaining] = open.back();
                const auto take = std::min(close, remaining);
                result.batches.push_back({left, i, sign, take});
                close -= take;
                remaining -= take;
                if (!remaining) open.pop_back();
            }
        }
        if (next > keep) {
            const auto start = next - keep;
            result.count.lo += start;
            result.count.hi += result.count.lo < start;
            if constexpr (Witness) open.emplace_back(i, start);
        }
        height = next;
        sign = next_sign;
    };

    for (std::size_t i = 0; i < p.size(); ++i) {
        const std::int64_t a = p[i], b = q[i];
        const int s = (b > a) - (b < a);
        if (s < 0 && mode == UnitRangeAdditionMode::increment_only) return std::nullopt;
        // Subtract in unsigned arithmetic only after choosing the larger signed value.
        const auto x = std::uint64_t(a), y = std::uint64_t(b);
        boundary(i, s, s < 0 ? x - y : y - x);
    }
    boundary(p.size(), 0, 0);
    return result;
}
}  // namespace unit_range_addition_detail

// Minimum number of +/-1 (or +1 only) operations on nonempty subarrays.
// A length mismatch or an unreachable goal returns nullopt. No witness allocated.
template<class P, class Q>
std::optional<UnitRangeAdditionCount> unit_range_addition_count(
        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit) {
    const auto plan = unit_range_addition_detail::solve<false>(p, q, mode);
    if (!plan) return std::nullopt;
    return plan->count;
}

// Compressed optimum; no coordinate is ever changed away from its target.
template<class P, class Q>
std::optional<UnitRangeAdditionPlan> unit_range_addition_plan(
        const P& p, const Q& q, UnitRangeAdditionMode mode = UnitRangeAdditionMode::signed_unit) {
    return unit_range_addition_detail::solve<true>(p, q, mode);
}

}  // namespace eez::daily

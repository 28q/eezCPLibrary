#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/QuotaUnionRetention.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/QuotaUnionRetention.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace maximum_retained_union_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_retained_union_detail
inline std::optional<std::uint64_t> maximum_retained_union(std::span<const std::uint32_t> p,
                                                           std::span<const std::uint32_t> q,
                                                           std::uint32_t a, std::uint32_t b) {
    using namespace maximum_retained_union_detail;

    check(p.size());
    check(q.size());
    if (a > p.size() || b > q.size())
        return std::nullopt;
    std::map<U, unsigned> tags;
    for (auto x : p)
        tags[x] |= 1;
    for (auto x : q)
        tags[x] |= 2;
    U count[4] = {};
    for (auto [x, t] : tags) {
        (void)x;
        ++count[t];
    }
    U exclusive = std::min<U>(a, count[1]) + std::min<U>(b, count[2]);
    return exclusive + std::min<U>(count[3], U(a) + b - exclusive);
}
} // namespace eez::daily

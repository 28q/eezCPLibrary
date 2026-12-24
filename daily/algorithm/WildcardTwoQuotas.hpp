#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WildcardTwoQuotas.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WildcardTwoQuotas.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_wildcard_quota_sum_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_wildcard_quota_sum_detail
inline std::optional<std::uint64_t> maximum_wildcard_quota_sum(std::span<const std::uint32_t> red,
                                                               std::span<const std::uint32_t> green,
                                                               std::span<const std::uint32_t> wild,
                                                               std::uint32_t r, std::uint32_t g) {
    using namespace maximum_wildcard_quota_sum_detail;

    check(red.size());
    check(green.size());
    check(wild.size());
    std::vector<std::uint32_t> v(wild.begin(), wild.end());
    auto add = [&](auto s, std::size_t count) {
        std::vector<std::uint32_t> a(s.begin(), s.end());
        std::sort(a.rbegin(), a.rend());
        auto n = std::min(a.size(), count);
        v.insert(v.end(), a.begin(), a.begin() + n);
    };
    add(red, r);
    add(green, g);
    U k = U(r) + g;
    if (v.size() < k)
        return std::nullopt;
    std::sort(v.rbegin(), v.rend());
    U sum = 0;
    for (U i = 0; i < k; ++i) {
        if (v[i] > std::numeric_limits<U>::max() - sum)
            throw std::overflow_error("selected value sum overflow");
        sum += v[i];
    }
    return sum;
}
} // namespace eez::daily

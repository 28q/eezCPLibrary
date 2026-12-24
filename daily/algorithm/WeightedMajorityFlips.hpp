#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightedMajorityFlips.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightedMajorityFlips.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_weighted_majority_flips_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_weighted_majority_flips_detail
inline std::optional<std::uint64_t>
minimum_weighted_majority_flips(std::span<const std::uint32_t> a, std::span<const std::uint32_t> b,
                                std::span<const std::uint32_t> w, std::size_t limit = 2000000) {
    using namespace minimum_weighted_majority_flips_detail;

    check(a.size());
    check(b.size());
    check(w.size());
    if (a.size() != b.size() || a.size() != w.size())
        throw std::invalid_argument("different lengths");
    U sum = 0;
    for (auto x : w)
        sum += x;
    if (sum > limit)
        throw std::length_error("weight DP limit");
    if (!sum)
        return std::nullopt;
    U goal = sum / 2 + 1, bad = std::numeric_limits<U>::max();
    std::vector<U> d(static_cast<std::size_t>(goal) + 1, bad);
    d[0] = 0;
    for (std::size_t i = 0; i < a.size(); ++i) {
        U c = a[i] > b[i] ? 0 : U(b[i] - a[i]) / 2 + 1;
        if (c > b[i])
            continue;
        for (U s = goal + 1; s-- > 0;)
            if (d[s] != bad) {
                U t = std::min(goal, s + w[i]);
                d[t] = std::min(d[t], d[s] + c);
            }
    }
    if (d[goal] == bad)
        return std::nullopt;
    return d[goal];
}
} // namespace eez::daily

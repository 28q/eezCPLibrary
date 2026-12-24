#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReusableAndThrownTools.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReusableAndThrownTools.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_swing_throw_attacks_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_swing_throw_attacks_detail
inline std::optional<std::uint64_t> minimum_swing_throw_attacks(std::span<const std::uint32_t> a,
                                                                std::span<const std::uint32_t> b,
                                                                std::uint64_t hp) {
    using namespace minimum_swing_throw_attacks_detail;

    check(a.size());
    check(b.size());
    if (a.size() != b.size())
        throw std::invalid_argument("length mismatch");
    if (!hp)
        return 0;
    U swing = a.empty() ? 0 : *std::max_element(a.begin(), a.end()), hits = 0;
    std::vector<std::uint32_t> t(b.begin(), b.end());
    std::sort(t.rbegin(), t.rend());
    for (U x : t) {
        if (x <= swing)
            break;
        ++hits;
        if (x >= hp)
            return hits;
        hp -= x;
    }
    if (!swing)
        return std::nullopt;
    return hits + hp / swing + (hp % swing != 0);
}
} // namespace eez::daily

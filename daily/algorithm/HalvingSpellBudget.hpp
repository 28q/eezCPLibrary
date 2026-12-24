#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HalvingSpellBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HalvingSpellBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::optional<std::uint64_t> minimum_bounded_spells(std::uint32_t hp, std::uint32_t c,
                                                           std::uint32_t d, std::uint32_t halves,
                                                           std::uint32_t strikes) {

    std::uint64_t h = hp;
    std::optional<std::uint64_t> ans;
    for (std::uint64_t t = 0;; ++t) {
        if (!h || (d && (h + d - 1) / d <= strikes)) {
            std::uint64_t moves = t + (h ? (h + d - 1) / d : 0);
            if (!ans || moves < *ans)
                ans = moves;
        }
        std::uint64_t next = h / 2 + c;
        if (t == halves || next >= h)
            break;
        h = next;
    }
    return ans;
}
} // namespace eez::daily

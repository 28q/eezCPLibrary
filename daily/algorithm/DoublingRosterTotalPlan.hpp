#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoublingRosterTotalPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoublingRosterTotalPlan.hpp.html
#include <algorithm>
#include <bit>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> doubling_roster_total_plan(std::uint32_t n) {
    if (!n)
        throw std::invalid_argument("positive total");
    auto d = std::bit_width(n) - 1;
    std::uint64_t rem = n - 1, v = 1;
    std::vector<std::uint32_t> z{1};
    for (unsigned k = d; k > 0; --k) {
        v = std::min(2 * v, rem / k);
        rem -= v;
        z.push_back(static_cast<std::uint32_t>(v));
    }
    return z;
}
} // namespace eez::daily

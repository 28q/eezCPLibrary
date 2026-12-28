#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IndependentSetupPaybackDay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IndependentSetupPaybackDay.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SetupPayback {
    std::uint64_t day;
    std::vector<std::size_t> lines;
};
inline std::optional<SetupPayback>
independent_setup_payback_day(std::span<const std::pair<std::uint32_t, std::uint32_t>> lines,
                              std::uint64_t goal) {
    using U = std::uint64_t;
    if (goal > 1000000000000000000ULL)
        throw std::out_of_range("target");
    if (!goal)
        return SetupPayback{0, {}};
    auto ceilq = [](U a, U b) { return a / b + (a % b != 0); };
    U h = std::numeric_limits<U>::max();
    for (auto [p, c] : lines)
        if (p)
            h = std::min(h, ceilq(goal + c, p));
    if (h == std::numeric_limits<U>::max())
        return std::nullopt;
    auto enough = [&](U d) {
        auto need = goal;
        for (auto [p, c] : lines)
            if (p && d > c / p) {
                if (d >= ceilq(need + c, p))
                    return true;
                need -= d * p - c;
            }
        return false;
    };
    U l = 1;
    while (l < h) {
        auto m = l + (h - l) / 2;
        if (enough(m))
            h = m;
        else
            l = m + 1;
    }
    SetupPayback z{l, {}};
    for (std::size_t i = 0; i < lines.size(); ++i) {
        auto [p, c] = lines[i];
        if (p && l > c / p)
            z.lines.push_back(i);
    }
    return z;
}
} // namespace eez::daily

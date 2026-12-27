#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SharedChargerSurvival.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SharedChargerSurvival.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t>
shared_charger_survival(std::span<const std::pair<std::uint64_t, std::uint32_t>> devices, unsigned steps) {
    using U = std::uint64_t;
    if (steps > 1000000)
        throw std::length_error("charger step limit");
    U hi = 0;
    for (auto [a, b] : devices) {
        U need = U(b) * steps;
        if (need > a)
            hi = std::max(hi, need - a);
    }
    if (!hi)
        return 0;
    auto ok = [&](U p) {
        std::vector<unsigned> deadlines(steps);
        unsigned jobs = 0;
        for (auto [avail, b] : devices) {
            U need = U(b) * steps;
            while (avail < need) {
                if (!p || ++jobs > steps)
                    return false;
                ++deadlines[avail / b];
                avail += p;
            }
        }
        unsigned count = 0;
        for (unsigned t = 0; t < steps; ++t) {
            count += deadlines[t];
            if (count > t + 1)
                return false;
        }
        return true;
    };
    if (!ok(hi))
        return std::nullopt;
    U lo = 0;
    while (hi - lo > 1) {
        auto m = (hi + lo) / 2;
        if (ok(m))
            hi = m;
        else
            lo = m;
    }
    return hi;
}
} // namespace eez::daily

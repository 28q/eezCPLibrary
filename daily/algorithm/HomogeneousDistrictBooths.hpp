#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HomogeneousDistrictBooths.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HomogeneousDistrictBooths.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::optional<std::uint32_t> homogeneous_district_booths(std::span<const std::uint32_t> p,
                                                                std::uint64_t b) {
    if (p.size() > 1000000)
        throw std::length_error("districts");
    if (p.empty()) {
        if (b)
            return std::nullopt;
        return 0;
    }
    if (b < p.size())
        return std::nullopt;
    auto hi = *std::max_element(p.begin(), p.end());
    unsigned lo = hi ? 1 : 0;
    while (lo < hi) {
        auto m = lo + (hi - lo) / 2;
        std::uint64_t need = 0;
        for (auto x : p)
            need += x ? (x - 1) / m + 1 : 1;
        if (need <= b)
            hi = m;
        else
            lo = m + 1;
    }
    return lo;
}
} // namespace eez::daily

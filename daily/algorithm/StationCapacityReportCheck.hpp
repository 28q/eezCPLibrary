#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StationCapacityReportCheck.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StationCapacityReportCheck.hpp.html
#include <array>
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>

namespace eez::daily {
inline std::optional<std::size_t>
station_capacity_report_check(std::uint64_t cap, std::span<const std::array<std::uint64_t, 3>> r) {
    std::uint64_t s = 0;
    for (std::size_t i = 0; i < r.size(); ++i) {
        auto [leave, enter, wait] = r[i];
        if (leave > s || enter > cap - (s - leave))
            return i;
        s = s - leave + enter;
        if ((wait && s < cap) || (i + 1 == r.size() && (s || wait)))
            return i;
    }
    return std::nullopt;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ReleasedTaskAttendance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ReleasedTaskAttendance.hpp.html
#include <algorithm>
#include <cstdint>
#include <optional>
#include <stdexcept>

namespace eez::daily {
inline std::optional<unsigned> released_task_attendance(unsigned days, std::uint64_t goal,
                                                        std::uint32_t lesson, std::uint32_t task,
                                                        std::uint32_t period = 7, std::uint32_t slots = 2) {
    using U = std::uint64_t;
    if (days > 1000000000 || !period)
        throw std::out_of_range("days or period");
    U unlocked = days ? 1 + (days - 1) / period : 0;
    auto enough = [&](U d) { return d * lesson + std::min(unlocked, d * slots) * task >= goal; };
    if (!enough(days))
        return std::nullopt;
    unsigned l = 0, r = days;
    while (l < r) {
        auto m = l + (r - l) / 2;
        if (enough(m))
            r = m;
        else
            l = m + 1;
    }
    return l;
}
} // namespace eez::daily

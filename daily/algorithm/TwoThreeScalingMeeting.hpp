#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoThreeScalingMeeting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoThreeScalingMeeting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
namespace multiply_two_three_meeting_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace multiply_two_three_meeting_detail
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
multiply_two_three_meeting(std::span<const std::uint32_t> p) {
    using namespace multiply_two_three_meeting_detail;

    check(p.size());
    U core = 0, sa = 0, sb = 0, ma = 0, mb = 0;
    for (U x : p) {
        if (!x)
            return std::nullopt;
        U a = 0, b = 0;
        while (x % 2 == 0) {
            x /= 2;
            ++a;
        }
        while (x % 3 == 0) {
            x /= 3;
            ++b;
        }
        if (core && x != core)
            return std::nullopt;
        core = x;
        ma = std::max(ma, a);
        mb = std::max(mb, b);
        sa += a;
        sb += b;
    }
    U target = core ? core : 1;
    for (U i = 0; i < ma; ++i)
        target *= 2;
    for (U i = 0; i < mb; ++i)
        target *= 3;
    return std::pair{target, U(p.size()) * (ma + mb) - sa - sb};
}
} // namespace eez::daily

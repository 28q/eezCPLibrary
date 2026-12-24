#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LastDigitAddMeeting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LastDigitAddMeeting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
namespace last_digit_add_meeting_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace last_digit_add_meeting_detail
inline std::optional<std::pair<std::uint64_t, std::uint64_t>>
last_digit_add_meeting(std::span<const std::uint32_t> a) {
    using namespace last_digit_add_meeting_detail;

    check(a.size());
    if (a.empty())
        return std::pair<U, U>{0, 0};
    U m = *std::max_element(a.begin(), a.end());
    auto steps = [](U x, U y) -> std::optional<std::uint64_t> {
        U c = 0;
        while (x < y) {
            U d = x % 10;
            if (!d)
                return std::nullopt;
            if (d == 2 || d == 4 || d == 8 || d == 6) {
                U jump = (y - x) / 20;
                if (jump) {
                    x += 20 * jump;
                    c += 4 * jump;
                    continue;
                }
            }
            x += d;
            ++c;
        }
        if (x != y)
            return std::nullopt;
        return c;
    };
    for (U y = m; y <= m + 30; ++y) {
        U sum = 0;
        bool ok = true;
        for (U x : a) {
            auto c = steps(x, y);
            if (!c) {
                ok = false;
                break;
            }
            sum += *c;
        }
        if (ok)
            return std::pair{y, sum};
    }
    return std::nullopt;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSessionAttendanceSplit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSessionAttendanceSplit.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoSessionAttendance {
    std::size_t first, second;
    std::vector<std::size_t> assigned;
};
inline std::optional<TwoSessionAttendance>
two_session_attendance_split(std::span<const std::vector<std::uint8_t>> a, std::size_t days, std::size_t k) {
    if (k > a.size() || days > 1000)
        throw std::out_of_range("attendance limits");
    for (const auto &r : a) {
        if (r.size() != days)
            throw std::invalid_argument("ragged attendance");
        for (auto x : r)
            if (x > 1)
                throw std::invalid_argument("nonbinary attendance");
    }
    for (std::size_t i = 0; i < days; ++i)
        for (std::size_t j = 0; j < days; ++j)
            if (i != j) {
                std::size_t one = 0, two = 0;
                bool ok = true;
                for (const auto &r : a) {
                    if (!r[i] && !r[j]) {
                        ok = false;
                        break;
                    }
                    one += !r[j];
                    two += !r[i];
                }
                if (ok && one <= k && two <= a.size() - k) {
                    TwoSessionAttendance z{i, j, {}};
                    auto extra = k - one;
                    for (const auto &r : a) {
                        if (!r[j])
                            z.assigned.push_back(i);
                        else if (r[i] && extra) {
                            --extra;
                            z.assigned.push_back(i);
                        } else
                            z.assigned.push_back(j);
                    }
                    return z;
                }
            }
    return std::nullopt;
}
} // namespace eez::daily

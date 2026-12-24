#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DigitLengthBagMeeting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DigitLengthBagMeeting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <iterator>

namespace eez::daily {
namespace digit_length_meeting_cost_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace digit_length_meeting_cost_detail
inline std::optional<std::uint64_t> digit_length_meeting_cost(std::span<const std::uint32_t> p,
                                                              std::span<const std::uint32_t> q) {
    using namespace digit_length_meeting_cost_detail;

    check(p.size());
    check(q.size());
    if (p.size() != q.size())
        return std::nullopt;
    std::map<U, std::int64_t> d;
    for (auto x : p) {
        if (!x)
            return std::nullopt;
        ++d[x];
    }
    for (auto x : q) {
        if (!x)
            return std::nullopt;
        --d[x];
    }
    U moves = 0;
    while (!d.empty()) {
        auto it = std::prev(d.end());
        auto n = it->second;
        U x = it->first;
        d.erase(it);
        if (!n || x == 1)
            continue;
        U digits = 0;
        while (x) {
            ++digits;
            x /= 10;
        }
        moves += U(n < 0 ? -n : n);
        d[digits] += n;
    }
    return moves;
}
} // namespace eez::daily

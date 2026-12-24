#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EarliestCalendarMarking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EarliestCalendarMarking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CalendarMarkAction {
    int index;
    bool mark;
}; // -1,false = idle
// Each day: decrement any positive counter, mark the day's named counter if it
// is zero and unmarked, or idle. Return the shortest prefix marking all counters.
inline std::optional<std::vector<CalendarMarkAction>>
earliest_calendar_marking(std::span<const int> p, std::span<const int> calendar) {
    if (p.size() > std::size_t(std::numeric_limits<int>::max()) ||
        calendar.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("calendar length");
    const int n = int(p.size()), m = int(calendar.size());
    for (int x : p)
        if (x < 0)
            return std::nullopt;
    for (int v : calendar)
        if (v < -1 || v >= n)
            return std::nullopt;
    auto check = [&](int end, std::vector<int> &latest) {
        latest.assign(n, -1);
        for (int i = 0; i < end; ++i)
            if (calendar[i] >= 0)
                latest[calendar[i]] = i;
        if (std::find(latest.begin(), latest.end(), -1) != latest.end())
            return false;
        std::int64_t credits = 0;
        for (int i = 0; i < end; ++i) {
            const int s = calendar[i];
            if (s >= 0 && latest[s] == i) {
                credits -= p[s];
                if (credits < 0)
                    return false;
            } else
                ++credits;
        }
        return true;
    };
    std::vector<int> latest;
    if (!check(m, latest))
        return std::nullopt;
    int lo = 0, hi = m;
    while (lo < hi) {
        int mid = lo + (hi - lo) / 2;
        if (check(mid, latest))
            hi = mid;
        else
            lo = mid + 1;
    }
    check(lo, latest);
    std::vector<int> order, rem(p.begin(), p.end());
    for (int i = 0; i < lo; ++i)
        if (calendar[i] >= 0 && latest[calendar[i]] == i)
            order.push_back(calendar[i]);
    std::vector<CalendarMarkAction> out(lo, {-1, false});
    std::size_t t = 0;
    for (int i = 0; i < lo; ++i) {
        const int s = calendar[i];
        if (s >= 0 && latest[s] == i) {
            out[i] = {s, true};
            continue;
        }
        while (t < order.size() && !rem[order[t]])
            ++t;
        if (t < order.size()) {
            const auto v = order[t];
            --rem[v];
            out[i] = {v, false};
        }
    }
    return out;
}
} // namespace eez::daily

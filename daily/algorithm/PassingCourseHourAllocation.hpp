#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassingCourseHourAllocation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PassingCourseHourAllocation.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct PassingCoursePlan {
    std::int64_t marks;
    std::vector<unsigned> hours;
};
inline std::optional<PassingCoursePlan>
passing_course_hour_allocation(std::span<const std::vector<std::int32_t>> grades, unsigned hours,
                               std::int32_t pass = 5) {
    using S = std::int64_t;
    if (grades.size() > 100 || hours > 500)
        throw std::length_error("course DP");
    const auto bad = std::numeric_limits<S>::min();
    std::vector<S> d(hours + 1, bad);
    d[0] = 0;
    std::vector<std::vector<unsigned>> back(grades.size(), std::vector<unsigned>(hours + 1));
    for (std::size_t i = 0; i < grades.size(); ++i) {
        std::vector<S> e(hours + 1, bad);
        for (unsigned t = 0; t <= hours; ++t)
            if (d[t] != bad)
                for (unsigned h = 1; h <= hours - t && h <= grades[i].size(); ++h) {
                    auto v = grades[i][h - 1];
                    if (v >= pass && d[t] + v > e[t + h]) {
                        e[t + h] = d[t] + v;
                        back[i][t + h] = h;
                    }
                }
        d.swap(e);
    }
    auto it = std::max_element(d.begin(), d.end());
    if (*it == bad)
        return std::nullopt;
    auto t = static_cast<unsigned>(it - d.begin());
    PassingCoursePlan z{*it, std::vector<unsigned>(grades.size())};
    for (auto i = grades.size(); i--;) {
        auto h = back[i][t];
        z.hours[i] = h;
        t -= h;
    }
    return z;
}
} // namespace eez::daily

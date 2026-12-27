#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ModalCourseBundles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ModalCourseBundles.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <map>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {
struct ModalCourseBundles {
    std::size_t frequency, people;
    std::vector<std::vector<std::int32_t>> bundles;
};
inline ModalCourseBundles modal_course_bundles(std::span<const std::vector<std::int32_t>> rosters) {
    std::map<std::vector<std::int32_t>, std::size_t> counts;
    std::size_t high = 0;
    for (auto row : rosters) {
        std::sort(row.begin(), row.end());
        row.erase(std::unique(row.begin(), row.end()), row.end());
        high = std::max(high, ++counts[std::move(row)]);
    }
    ModalCourseBundles z{high, 0, {}};
    for (const auto &[c, n] : counts)
        if (n == high) {
            z.people += n;
            z.bundles.push_back(c);
        }
    return z;
}
} // namespace eez::daily

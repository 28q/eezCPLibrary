#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/RunStretchPlan.hpp
// https://28q.github.io/eezCPLibrary/daily/string/RunStretchPlan.hpp.html
#include <algorithm>
#include <cstddef>
#include <optional>
#include <string_view>
#include <vector>

namespace eez::daily {

struct RunStretch { std::size_t original_index, copies; };
// Duplicate a byte of a run only when its current length is at least threshold.
// Indices refer to P, not to the expanding word. A threshold of zero is valid.
inline std::optional<std::vector<RunStretch>> run_stretch_plan(
        std::string_view p, std::string_view q, std::size_t threshold = 2) {
    std::vector<RunStretch> out;
    std::size_t i = 0, j = 0;
    while (i < p.size() && j < q.size()) {
        if (p[i] != q[j]) return std::nullopt;
        auto a = i, b = j;
        while (i < p.size() && p[i] == p[a]) ++i;
        while (j < q.size() && q[j] == q[b]) ++j;
        const auto n = i-a, m = j-b;
        if (m < n || (m > n && n < threshold)) return std::nullopt;
        if (m > n) out.push_back({a, m-n});
    }
    if (i != p.size() || j != q.size()) return std::nullopt;
    return out;
}
} // namespace eez::daily

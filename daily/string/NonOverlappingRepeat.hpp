#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/NonOverlappingRepeat.hpp
// https://28q.github.io/eezCPLibrary/daily/string/NonOverlappingRepeat.hpp.html
#include "SuffixIndex.hpp"
#include <algorithm>
#include <optional>
#include <stdexcept>

namespace eez::daily {
struct NonOverlappingRepeat {
    int first, second, length;
};

// On ties choose the lexicographically first word by index order; return
// its leftmost and rightmost occurrences. gap counts unused elements.
inline std::optional<NonOverlappingRepeat> longest_nonoverlapping_repeat(
    const SuffixIndex& index, int gap = 0) {
    if (gap < 0) throw std::invalid_argument("negative repeat gap");
    const int n = index.size();
    if (gap >= n) return std::nullopt;
    const auto sa = index.suffix_array(), lcp = index.adjacent_lcp();
    auto find = [&](int length) -> std::optional<NonOverlappingRepeat> {
        for (int l = 0; l < n; ) {
            int first = sa[l], last = sa[l], r = l;
            while (r < n - 1 && lcp[r] >= length) {
                ++r;
                first = std::min(first, sa[r]);
                last = std::max(last, sa[r]);
            }
            if (last - first >= length + gap) return NonOverlappingRepeat{first, last, length};
            l = r + 1;
        }
        return std::nullopt;
    };
    int low = 0, high = (n - gap) / 2 + 1;
    std::optional<NonOverlappingRepeat> result;
    while (high - low > 1) {
        const int mid = low + (high - low) / 2;
        if (auto candidate = find(mid)) {
            low = mid;
            result = candidate;
        } else {
            high = mid;
        }
    }
    return result;
}
} // namespace eez::daily

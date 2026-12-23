#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/string/BinaryPrefixReverseComplement.hpp
// https://28q.github.io/eezCPLibrary/daily/string/BinaryPrefixReverseComplement.hpp.html
#include <cstddef>
#include <optional>
#include <string_view>
#include <vector>

namespace eez::daily {

// Each returned length k reverses [0,k) and exchanges its 0s and 1s.
// All equal-length binary strings admit a plan; it need not be shortest.
inline std::optional<std::vector<std::size_t>> binary_prefix_reverse_complement_plan(
    std::string_view source, std::string_view target) {
    if (source.size() != target.size()
            || source.find_first_not_of("01") != std::string_view::npos
            || target.find_first_not_of("01") != std::string_view::npos)
        return std::nullopt;
    std::vector<std::size_t> plan;
    std::size_t l = 0, r = source.size();
    bool flipped = false;
    while (l < r) {
        const std::size_t k = r - l;
        const bool want = target[k - 1] == '1';
        const bool back = (source[flipped ? l : r - 1] == '1') != flipped;
        if (back == want) {
            if (flipped) ++l; else --r;
            continue;
        }
        // After the full flip the old front becomes the new back, complemented.
        const bool front = (source[flipped ? r - 1 : l] == '1') != flipped;
        if (front == want) plan.push_back(1);
        plan.push_back(k);
        // The old front is now fixed and never examined again. Its optional
        // 1-flip therefore needs no mutation of the stored source interval.
        if (flipped) --r; else ++l;
        flipped = !flipped;
    }
    return plan;
}
} // namespace eez::daily

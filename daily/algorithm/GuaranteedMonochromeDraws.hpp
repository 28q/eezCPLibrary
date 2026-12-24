#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GuaranteedMonochromeDraws.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/GuaranteedMonochromeDraws.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace guaranteed_monochrome_groups_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace guaranteed_monochrome_groups_detail
inline std::optional<std::uint64_t>
guaranteed_monochrome_groups(std::span<const std::uint32_t> stock, std::uint32_t h,
                             std::uint64_t k) {
    using namespace guaranteed_monochrome_groups_detail;

    check(stock.size());
    if (!h)
        throw std::invalid_argument("zero group size");
    if (!k)
        return 0;
    U total = 0, base = 0, full = 0;
    std::vector<U> last;
    for (U f : stock) {
        U q = f / h;
        total += q;
        base += std::min<U>(f, h - 1);
        if (q) {
            full += q - 1;
            last.push_back(f % h + 1);
        }
    }
    if (total < k)
        return std::nullopt;
    U t = k - 1, normal = std::min(t, full);
    base += normal * h;
    t -= normal;
    std::sort(last.rbegin(), last.rend());
    for (std::size_t i = 0; i < t; ++i)
        base += last[i];
    return base + 1;
}
} // namespace eez::daily

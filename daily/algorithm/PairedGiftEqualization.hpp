#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedGiftEqualization.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedGiftEqualization.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace paired_gift_equalization_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace paired_gift_equalization_detail
inline std::uint64_t paired_gift_equalization(std::span<const std::uint32_t> a,
                                              std::span<const std::uint32_t> b) {
    using namespace paired_gift_equalization_detail;

    check(a.size());
    check(b.size());
    if (a.size() != b.size())
        throw std::invalid_argument("different lengths");
    if (a.empty())
        return 0;
    auto x = *std::min_element(a.begin(), a.end()), y = *std::min_element(b.begin(), b.end());
    U t = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        t += std::max(a[i] - x, b[i] - y);
    return t;
}
} // namespace eez::daily

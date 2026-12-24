#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CheapestFreeBundles.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CheapestFreeBundles.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_bundle_receipt_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_bundle_receipt_detail
inline std::uint64_t minimum_bundle_receipt(std::span<const std::uint32_t> p, std::uint32_t k,
                                            std::uint32_t free_count) {
    using namespace minimum_bundle_receipt_detail;

    check(p.size());
    if (!k || free_count > k)
        throw std::invalid_argument("invalid bundle parameters");
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.rbegin(), a.rend());
    std::size_t bundled = a.size() / k * k;
    U cost = 0;
    for (std::size_t i = 0; i < a.size(); ++i)
        if (i >= bundled || i % k < k - free_count)
            cost += a[i];
    return cost;
}
} // namespace eez::daily

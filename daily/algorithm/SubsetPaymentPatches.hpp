#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SubsetPaymentPatches.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SubsetPaymentPatches.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_payment_patches_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_payment_patches_detail

inline std::vector<std::uint64_t> minimum_payment_patches(std::span<const std::uint32_t> p,
                                                          std::uint64_t target) {
    using namespace minimum_payment_patches_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    U reach = 0;
    std::size_t j = 0;
    std::vector<U> add;
    while (reach < target) {
        U x = reach + 1;
        if (j < a.size() && a[j] <= x)
            x = a[j++];
        else
            add.push_back(x);
        reach += std::min(x, target - reach);
    }
    return add;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BudgetedClassErasure.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BudgetedClassErasure.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace fewest_remaining_classes_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace fewest_remaining_classes_detail
inline std::uint64_t fewest_remaining_classes(std::span<const std::uint32_t> a,
                                              std::uint64_t budget) {
    using namespace fewest_remaining_classes_detail;

    check(a.size());
    std::map<std::uint32_t, std::size_t> f;
    for (auto x : a)
        ++f[x];
    U left = f.size();
    std::vector<std::size_t> sizes;
    for (auto [x, c] : f) {
        (void)x;
        sizes.push_back(c);
    }
    std::sort(sizes.begin(), sizes.end());
    for (U c : sizes) {
        if (budget < c)
            break;
        budget -= c;
        --left;
    }
    return left;
}
} // namespace eez::daily

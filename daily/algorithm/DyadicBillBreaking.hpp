#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DyadicBillBreaking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DyadicBillBreaking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_dyadic_bill_splits_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_dyadic_bill_splits_detail

inline std::optional<std::uint64_t> minimum_dyadic_bill_splits(std::span<const std::uint32_t> a,
                                                               std::uint64_t target) {
    using namespace minimum_dyadic_bill_splits_detail;
    check(a.size());
    U f[65] = {}, ans = 0;
    for (auto x : a) {
        if (!x || (x & (x - 1)))
            return std::nullopt;
        unsigned i = 0;
        while ((x >> i) != 1u)
            ++i;
        ++f[i];
    }
    for (unsigned i = 0; i < 64; ++i) {
        if ((target >> i) & 1u) {
            unsigned j = i;
            while (j < 64 && !f[j])
                ++j;
            if (j == 64)
                return std::nullopt;
            while (j > i) {
                --f[j];
                --j;
                f[j] += 2;
                ++ans;
            }
            --f[i];
        }
        f[i + 1] += f[i] / 2;
    }
    return ans;
}
} // namespace eez::daily

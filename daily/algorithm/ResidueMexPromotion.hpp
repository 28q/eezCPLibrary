#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ResidueMexPromotion.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ResidueMexPromotion.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace maximum_residue_preserving_mex_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_residue_preserving_mex_detail
inline std::uint64_t maximum_residue_preserving_mex(std::span<const std::uint32_t> a,
                                                    std::uint32_t h) {
    using namespace maximum_residue_preserving_mex_detail;

    check(a.size());
    if (!h)
        throw std::invalid_argument("positive step required");
    std::vector<std::uint32_t> f(std::min<std::size_t>(a.size(), h));
    for (auto x : a)
        if (x % h < f.size())
            ++f[x % h];
    for (U x = 0; x < a.size(); ++x) {
        auto r = x % h;
        if (!f[r])
            return x;
        --f[r];
    }
    return a.size();
}
} // namespace eez::daily

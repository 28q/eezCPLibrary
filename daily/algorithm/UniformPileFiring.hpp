#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformPileFiring.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformPileFiring.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace complete_pile_stabilization_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace complete_pile_stabilization_detail
inline std::pair<std::uint64_t, std::vector<std::uint32_t>>
complete_pile_stabilization(std::span<const std::uint32_t> a) {
    using namespace complete_pile_stabilization_detail;

    check(a.size());
    U n = a.size();
    if (!n)
        return {0, {}};
    U mod = n + 1;
    if (mod > std::numeric_limits<std::size_t>::max())
        throw std::length_error("residue table too large");
    std::vector<U> rem(static_cast<std::size_t>(mod));
    U c = 0;
    for (U x : a) {
        c += (x + 1) / mod;
        ++rem[(x + 1) % mod];
    }
    U best = std::numeric_limits<U>::max();
    for (U r = 0; r <= n; ++r) {
        if (r)
            c += rem[mod - r];
        U q = c > r ? c - r : 0;
        best = std::min(best, q * mod + r);
    }
    std::vector<std::uint32_t> out;
    out.reserve(a.size());
    for (U x : a)
        out.push_back(static_cast<std::uint32_t>((x + best) % mod));
    return {best, out};
}
} // namespace eez::daily

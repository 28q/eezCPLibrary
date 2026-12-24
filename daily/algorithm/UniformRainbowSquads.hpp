#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformRainbowSquads.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformRainbowSquads.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace maximum_uniform_rainbow_squads_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace maximum_uniform_rainbow_squads_detail
inline std::uint64_t maximum_uniform_rainbow_squads(std::span<const std::uint32_t> a) {
    using namespace maximum_uniform_rainbow_squads_detail;

    check(a.size());
    if (a.empty())
        return 0;
    std::map<U, U> f;
    U top = 0;
    for (auto x : a)
        top = std::max(top, ++f[x]);
    U d = f.size();
    return std::max(std::min(top, d - 1), std::min(top - 1, d));
}
} // namespace eez::daily

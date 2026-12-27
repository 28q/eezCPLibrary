#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/EqualNeighborCountSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/EqualNeighborCountSpectrum.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint64_t>
equal_neighbor_count_spectrum(std::span<const std::uint32_t> counts) {
    using U = std::uint64_t;
    U n = 0, m = 0, k = 0;
    for (auto x : counts) {
        if (x > std::numeric_limits<U>::max() - n)
            throw std::overflow_error("inventory");
        n += x;
        m = std::max<U>(m, x);
        k += x != 0;
    }
    auto other = n - m;
    return {m > other ? m - other - 1 : 0, n - k};
}
} // namespace eez::daily

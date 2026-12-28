#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DistinctColorGroupSpectrum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DistinctColorGroupSpectrum.hpp.html
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> distinct_color_group_spectrum(std::span<const std::uint32_t> counts,
                                                                std::uint32_t mod = 998244353) {
    if (!mod)
        throw std::invalid_argument("zero modulus");
    unsigned n = 0;
    for (auto f : counts) {
        if (f > 5000 - n)
            throw std::length_error("team DP");
        n += f;
    }
    std::vector<std::uint32_t> d(n + 1);
    d[0] = 1 % mod;
    unsigned t = 0;
    for (auto f : counts)
        for (unsigned s = 0; s < f; ++s) {
            ++t;
            for (unsigned j = t; j > 0; --j)
                d[j] =
                    static_cast<std::uint32_t>((d[j - 1] + std::uint64_t(d[j]) * (j > s ? j - s : 0)) % mod);
            d[0] = 0;
        }
    return d;
}
} // namespace eez::daily

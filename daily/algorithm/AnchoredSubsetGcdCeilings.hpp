#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/AnchoredSubsetGcdCeilings.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/AnchoredSubsetGcdCeilings.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::uint32_t> anchored_subset_gcd_ceilings(std::span<const std::uint32_t> a,
                                                               std::size_t k, unsigned limit = 1000000) {
    if (!k || k > a.size() || limit > 10000000)
        throw std::invalid_argument("allowed k and sieve cap");
    auto u = *std::max_element(a.begin(), a.end());
    if (u > limit)
        throw std::length_error("gcd value cap");
    std::vector<std::size_t> f(u + 1);
    for (auto x : a) {
        if (!x)
            throw std::invalid_argument("positive values");
        ++f[x];
    }
    std::vector<std::uint32_t> best(u + 1);
    for (unsigned d = 1; d <= u; ++d) {
        std::size_t c = 0;
        for (unsigned j = d; j <= u; j += d) {
            c += f[j];
            if (c >= k)
                break;
        }
        if (c >= k)
            for (unsigned j = d; j <= u; j += d)
                best[j] = d;
    }
    std::vector<std::uint32_t> out;
    out.reserve(a.size());
    for (auto x : a)
        out.push_back(best[x]);
    return out;
}
} // namespace eez::daily

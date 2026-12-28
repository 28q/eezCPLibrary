#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorMinSpanAllocations.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorMinSpanAllocations.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>
#include <string_view>
#include <utility>

namespace eez::daily {
inline std::pair<std::uint64_t, std::uint32_t>
tricolor_min_span_allocations(std::string_view s, std::uint32_t mod = 998244353) {
    if (!mod || s.size() > 3000000)
        throw std::invalid_argument("size or modulus");
    unsigned n = static_cast<unsigned>(s.size() / 3);
    std::array<unsigned, 3> c{};
    std::uint64_t sum = 0, ways = 1 % mod;
    for (char b : s) {
        unsigned i = b == 'R' ? 0 : b == 'G' ? 1 : b == 'B' ? 2 : 3;
        if (i == 3 || c[i] >= n)
            throw std::invalid_argument("unbalanced colors");
        unsigned x = c[i], y = c[(i + 1) % 3], z = c[(i + 2) % 3];
        if (y > z)
            std::swap(y, z);
        auto t = x < y ? y : x < z ? z : n;
        ways = ways * (t - x) % mod;
        ++c[i];
        sum += *std::max_element(c.begin(), c.end()) - *std::min_element(c.begin(), c.end());
    }
    if (c[0] != n || c[1] != n || c[2] != n)
        throw std::invalid_argument("unbalanced colors");
    return {sum, static_cast<std::uint32_t>(ways)};
}
} // namespace eez::daily

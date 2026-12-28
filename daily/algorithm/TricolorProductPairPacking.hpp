#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TricolorProductPairPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TricolorProductPairPacking.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <functional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t tricolor_product_pair_packing(std::array<std::vector<std::uint32_t>, 3> a) {
    using U = std::uint64_t;
    for (auto &b : a) {
        if (b.size() > 200)
            throw std::length_error("cubic DP");
        for (auto v : b)
            if (v > 1000000)
                throw std::invalid_argument("value");
        std::sort(b.begin(), b.end(), std::greater<>());
    }
    auto r = a[0].size(), g = a[1].size(), b = a[2].size();
    std::vector<U> d((r + 1) * (g + 1) * (b + 1));
    auto at = [&](auto i, auto j, auto k) -> U & { return d[(i * (g + 1) + j) * (b + 1) + k]; };
    for (auto i = r + 1; i--;)
        for (auto j = g + 1; j--;)
            for (auto k = b + 1; k--;) {
                auto &v = at(i, j, k);
                if (i < r && j < g)
                    v = std::max(v, U(a[0][i]) * a[1][j] + at(i + 1, j + 1, k));
                if (i < r && k < b)
                    v = std::max(v, U(a[0][i]) * a[2][k] + at(i + 1, j, k + 1));
                if (j < g && k < b)
                    v = std::max(v, U(a[1][j]) * a[2][k] + at(i, j + 1, k + 1));
            }
    return d[0];
}
} // namespace eez::daily

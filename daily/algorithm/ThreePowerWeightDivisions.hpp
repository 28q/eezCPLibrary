#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ThreePowerWeightDivisions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ThreePowerWeightDivisions.hpp.html
#include <algorithm>
#include <array>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct WeightDivisionPlan {
    unsigned added;
    std::array<unsigned, 3> initial, padding;
};
inline WeightDivisionPlan three_power_weight_divisions(std::span<const std::int32_t> weights) {
    if (weights.size() > 500000)
        throw std::length_error("weight classes");
    std::vector<std::int32_t> a(weights.begin(), weights.end());
    std::sort(a.begin(), a.end());
    unsigned n = static_cast<unsigned>(a.size());
    std::vector<unsigned> s{0};
    for (unsigned j = 0; j < n; ++j)
        if (j + 1 == n || a[j] != a[j + 1])
            s.push_back(j + 1);
    auto up = [](unsigned k) { return std::bit_ceil(std::max(k, 1u)); };
    WeightDivisionPlan z{std::numeric_limits<unsigned>::max(), {}, {}};
    for (unsigned cap = 1; cap <= up(n); cap *= 2) {
        std::size_t r = 0;
        for (std::size_t l = 0; l < s.size(); ++l) {
            r = std::max(r, l);
            while (r + 1 < s.size() && s[r + 1] - s[l] <= cap)
                ++r;
            std::array<unsigned, 3> v{s[l], s[r] - s[l], n - s[r]}, p{};
            unsigned sum = 0;
            for (unsigned h = 0; h < 3; ++h) {
                p[h] = up(v[h]) - v[h];
                sum += p[h];
            }
            if (sum < z.added)
                z = {sum, v, p};
        }
    }
    return z;
}
} // namespace eez::daily

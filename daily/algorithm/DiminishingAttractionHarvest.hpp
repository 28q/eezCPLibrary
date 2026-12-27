#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DiminishingAttractionHarvest.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DiminishingAttractionHarvest.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct DiminishingHarvest {
    std::uint64_t reward;
    std::vector<std::uint32_t> uses;
};
inline DiminishingHarvest diminishing_attraction_harvest(std::span<const std::uint32_t> v, std::uint64_t k) {
    using U = std::uint64_t;
    if (v.size() > 1000000)
        throw std::length_error("attraction count");
    U total = std::accumulate(v.begin(), v.end(), U(0));
    k = std::min(k, total);
    U l = 0, r = v.empty() ? 0 : *std::max_element(v.begin(), v.end());
    auto greater = [&](U x) {
        U n = 0;
        for (auto q : v)
            if (q > x)
                n += q - x;
        return n;
    };
    while (l < r) {
        U m = (l + r) / 2;
        if (greater(m) <= k)
            r = m;
        else
            l = m + 1;
    }
    U at = l, left = k - greater(at);
    DiminishingHarvest z{0, {}};
    for (U q : v) {
        U n = q > at ? q - at : 0;
        if (left && q >= at) {
            ++n;
            --left;
        }
        z.uses.push_back(static_cast<std::uint32_t>(n));
        U b = 2 * q - n + 1, a = n;
        if (a % 2)
            b /= 2;
        else
            a /= 2;
        U add = a * b;
        if (add > std::numeric_limits<U>::max() - z.reward)
            throw std::overflow_error("diminishing reward");
        z.reward += add;
    }
    return z;
}
} // namespace eez::daily

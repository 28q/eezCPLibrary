#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/VatUpgradePour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/VatUpgradePour.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_vat_actions_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_vat_actions_detail
inline std::uint64_t minimum_vat_actions(std::span<const std::uint32_t> buckets,
                                         std::span<const std::uint32_t> vat,
                                         std::size_t event_limit = 3000000) {
    using namespace minimum_vat_actions_detail;

    check(buckets.size());
    check(vat.size());
    if (buckets.size() != vat.size())
        throw std::invalid_argument("different lengths");
    U upgrades = 0;
    bool water = false;
    std::map<U, U> drops;
    std::size_t events = 0;
    for (std::size_t i = 0; i < vat.size(); ++i) {
        U v = vat[i], b = buckets[i];
        if (!v)
            continue;
        water = true;
        if (v <= b)
            continue;
        upgrades += v - b;
        U t = 1, old = v - b;
        while (old) {
            U z = (v - 1) / t;
            if (!z)
                break;
            t = (v - 1) / z + 1;
            U required = (v - 1) / t + 1, now = required > b ? required - b : 0;
            if (events == event_limit)
                throw std::length_error("quotient change limit");
            ++events;
            drops[t] += old - now;
            old = now;
        }
    }
    if (!water)
        return 0;
    U best = upgrades + 1;
    for (auto [t, d] : drops) {
        upgrades -= d;
        best = std::min(best, t + upgrades);
    }
    return best;
}
} // namespace eez::daily

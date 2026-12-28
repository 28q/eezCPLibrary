#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TeamSizeConsentSplits.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TeamSizeConsentSplits.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

#include "../math/PrimeCombinatorics.hpp"

namespace eez::daily {
inline std::vector<std::uint32_t>
team_size_consent_splits(std::span<const std::pair<unsigned, unsigned>> intervals) {
    if (intervals.size() > 200000)
        throw std::length_error("consent count");
    unsigned n = static_cast<unsigned>(intervals.size());
    std::vector<int> a(n + 2), b(n + 2), both(n + 2);
    auto add = [](auto &d, unsigned l, unsigned r) {
        if (l <= r) {
            ++d[l];
            --d[r + 1];
        }
    };
    for (auto [l, r] : intervals) {
        if (l > r || r > n)
            throw std::invalid_argument("team size interval");
        add(a, l, r);
        add(b, n - r, n - l);
        add(both, std::max(l, n - r), std::min(r, n - l));
    }
    PrimeCombinatorics c(998244353, n);
    std::vector<std::uint32_t> out(n + 1);
    int na = 0, nb = 0, k = 0;
    for (unsigned s = 0; s <= n; ++s) {
        na += a[s];
        nb += b[s];
        k += both[s];
        if (s && s < n && na + nb - k == int(n) && int(s) >= na - k)
            out[s] = c.choose(static_cast<unsigned>(k), static_cast<unsigned>(int(s) - na + k));
    }
    return out;
}
} // namespace eez::daily

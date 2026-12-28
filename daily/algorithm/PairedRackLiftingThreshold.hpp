#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairedRackLiftingThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairedRackLiftingThreshold.hpp.html
#include <algorithm>
#include <cstdint>
#include <map>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint32_t paired_rack_lifting_threshold(const std::vector<std::vector<std::uint32_t>> &r) {
    std::map<std::uint32_t, unsigned> f;
    std::uint32_t hi = 0;
    for (auto &v : r)
        for (auto x : v) {
            if (!x || ++f[x] > 2)
                throw std::invalid_argument("weight multiplicity");
            hi = std::max(hi, x);
        }
    for (auto [x, c] : f) {
        (void)x;
        if (c != 2)
            throw std::invalid_argument("weight multiplicity");
    }
    auto good = [&](auto t) {
        for (auto &v : r) {
            std::uint32_t prev = 0;
            for (auto x : v)
                if (x > t) {
                    if (!prev)
                        prev = x;
                    else if (prev != x)
                        return false;
                    else
                        prev = 0;
                }
            if (prev)
                return false;
        }
        return true;
    };
    std::uint32_t lo = 0;
    while (lo < hi) {
        auto m = lo + (hi - lo) / 2;
        if (good(m))
            hi = m;
        else
            lo = m + 1;
    }
    return lo;
}
} // namespace eez::daily

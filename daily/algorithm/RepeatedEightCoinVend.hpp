#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RepeatedEightCoinVend.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RepeatedEightCoinVend.hpp.html
#include <algorithm>
#include <optional>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<unsigned> repeated_eight_coin_vend(unsigned count, unsigned ones, unsigned fives,
                                                        unsigned tens) {
    if (count > 150 || ones > 500 || fives > 100 || tens > 50)
        throw std::out_of_range("vend limits");
    unsigned value = ones + 5 * fives + 10 * tens;
    if (value < 8 * count)
        return std::nullopt;
    unsigned nf = fives + count + 1, nt = tens + 1, inf = 1000000;
    std::vector<unsigned> d(nf * nt, inf), e(d);
    d[fives * nt + tens] = 0;
    for (unsigned t = 0; t < count; ++t) {
        std::fill(e.begin(), e.end(), inf);
        for (unsigned f = 0; f < nf; ++f)
            for (unsigned h = 0; h < nt; ++h)
                if (d[f * nt + h] < inf) {
                    unsigned w = value - 8 * t - 5 * f - 10 * h;
                    auto set = [&](unsigned ff, unsigned hh, unsigned cost) {
                        auto &v = e[ff * nt + hh];
                        v = std::min(v, d[f * nt + h] + cost);
                    };
                    if (w >= 8)
                        set(f, h, 8);
                    if (f && w >= 3)
                        set(f - 1, h, 4);
                    if (f >= 2)
                        set(f - 2, h, 2);
                    if (h) {
                        set(f, h - 1, 1);
                        if (w >= 3)
                            set(f + 1, h - 1, 4);
                    }
                }
        d.swap(e);
    }
    auto ans = *std::min_element(d.begin(), d.end());
    if (ans == inf)
        return std::nullopt;
    return ans;
}
} // namespace eez::daily

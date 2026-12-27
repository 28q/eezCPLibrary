#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoAndThreePointLine.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoAndThreePointLine.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct BasketballPointLine {
    unsigned threshold;
    std::int64_t first, second;
};
inline BasketballPointLine two_and_three_point_line(std::span<const unsigned> a,
                                                    std::span<const unsigned> b) {
    using S = std::int64_t;
    if (a.size() > 1000000 || b.size() > 1000000)
        throw std::length_error("shot count");
    std::vector<std::pair<unsigned, unsigned>> e;
    S x = 3 * S(a.size()), y = 3 * S(b.size());
    for (auto v : a) {
        if (v)
            e.emplace_back(v, 0);
        else
            --x;
    }
    for (auto v : b) {
        if (v)
            e.emplace_back(v, 1);
        else
            --y;
    }
    BasketballPointLine z{0, x, y};
    std::sort(e.begin(), e.end());
    for (std::size_t i = 0; i < e.size();) {
        auto t = e[i].first;
        do {
            if (e[i].second)
                --y;
            else
                --x;
            ++i;
        } while (i < e.size() && e[i].first == t);
        if (std::pair{x - y, x} > std::pair{z.first - z.second, z.first})
            z = {t, x, y};
    }
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NonnegativeRatingProjectSelection.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NonnegativeRatingProjectSelection.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline unsigned
nonnegative_rating_project_selection(std::span<const std::pair<std::uint32_t, std::int32_t>> a,
                                     std::uint32_t initial) {
    using I = std::int64_t;
    using T = std::pair<I, I>;
    if (a.size() > 5000)
        throw std::length_error("quadratic negative-project DP");
    std::vector<T> pos, neg;
    for (auto [x, y] : a)
        if (y >= 0)
            pos.emplace_back(x, y);
        else
            neg.emplace_back(std::max<I>(x, -I(y)), y);
    std::sort(pos.begin(), pos.end());
    std::sort(neg.begin(), neg.end(), [](T x, T y) { return x.first + x.second > y.first + y.second; });
    I current = initial;
    unsigned used = 0;
    for (auto [r, b] : pos) {
        if (r > current)
            break;
        current += b;
        ++used;
    }
    std::vector<I> d(neg.size() + 1, -1);
    d[0] = current;
    unsigned k = 0;
    for (auto [r, b] : neg) {
        for (unsigned i = k + 1; i > 0; --i)
            if (d[i - 1] >= r)
                d[i] = std::max(d[i], d[i - 1] + b);
        if (d[k + 1] >= 0)
            ++k;
    }
    return used + k;
}
} // namespace eez::daily

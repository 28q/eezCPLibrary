#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/StrengthLimitedTurtleStack.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/StrengthLimitedTurtleStack.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::size_t strength_limited_turtle_stack(std::span<const std::pair<std::uint32_t, std::uint32_t>> a) {
    using U = std::uint64_t;
    if (a.size() > 10000)
        throw std::length_error("stack size");
    std::vector<std::pair<unsigned, unsigned>> p(a.begin(), a.end());
    std::sort(p.begin(), p.end(), [](auto x, auto y) { return x.second < y.second; });
    std::vector<U> d(a.size() + 1, std::numeric_limits<U>::max());
    d[0] = 0;
    std::size_t h = 0;
    for (auto [w, s] : p) {
        auto old = h;
        for (std::size_t j = old + 1; j--;)
            if (d[j] <= s && w <= s - d[j]) {
                d[j + 1] = std::min(d[j + 1], d[j] + w);
                h = std::max(h, j + 1);
            }
    }
    return h;
}
} // namespace eez::daily

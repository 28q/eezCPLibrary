#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SpareChopstickTripleCost.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SpareChopstickTripleCost.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> spare_chopstick_triple_cost(std::span<const std::uint32_t> lengths,
                                                                unsigned sets) {
    using U = std::uint64_t;
    if (lengths.size() > 5000)
        throw std::length_error("chopsticks");
    std::vector<std::uint32_t> a(lengths.begin(), lengths.end());
    for (auto x : a)
        if (x > 1000000)
            throw std::out_of_range("length");
    if (sets > a.size() / 3)
        return std::nullopt;
    std::sort(a.begin(), a.end(), std::greater<>());
    auto inf = std::numeric_limits<U>::max();
    std::vector<U> old(sets + 1, inf), d(sets + 1, inf);
    d[0] = old[0] = 0;
    for (unsigned i = 1; i <= a.size(); ++i) {
        auto next = d;
        for (unsigned j = 1; j <= sets && 3 * j <= i; ++j)
            if (old[j - 1] != inf) {
                U gap = a[i - 2] - a[i - 1];
                next[j] = std::min(next[j], old[j - 1] + gap * gap);
            }
        old.swap(d);
        d.swap(next);
    }
    return d[sets];
}
} // namespace eez::daily

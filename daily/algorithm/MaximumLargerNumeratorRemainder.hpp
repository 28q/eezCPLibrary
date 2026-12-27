#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MaximumLargerNumeratorRemainder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MaximumLargerNumeratorRemainder.hpp.html
#include <algorithm>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct LargerNumeratorRemainder {
    unsigned remainder, numerator, denominator;
};
inline std::optional<LargerNumeratorRemainder>
maximum_larger_numerator_remainder(std::span<const unsigned> a) {
    if (a.empty())
        return std::nullopt;
    unsigned v = *std::max_element(a.begin(), a.end());
    if (v > 1000000)
        throw std::out_of_range("value limit");
    std::vector<unsigned> prev(v + 1);
    for (auto x : a) {
        if (!x)
            throw std::invalid_argument("positive value");
        prev[x] = x;
    }
    for (unsigned i = 1; i <= v; ++i)
        if (!prev[i])
            prev[i] = prev[i - 1];
    LargerNumeratorRemainder z{0, a.front(), a.front()};
    for (unsigned d = 1; d <= v; ++d)
        if (prev[d] == d) {
            for (unsigned top = 2 * d; top <= v + d; top += d) {
                auto x = prev[std::min(v, top - 1)];
                if (x >= top - d && x % d > z.remainder)
                    z = {x % d, x, d};
            }
        }
    return z;
}
} // namespace eez::daily

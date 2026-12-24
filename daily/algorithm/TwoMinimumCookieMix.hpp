#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoMinimumCookieMix.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoMinimumCookieMix.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_cookie_mixes_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_cookie_mixes_detail
inline std::optional<std::uint64_t> minimum_cookie_mixes(std::span<const std::uint32_t> p,
                                                         std::uint32_t threshold) {
    using namespace minimum_cookie_mixes_detail;

    check(p.size());
    std::vector<U> a;
    for (auto x : p)
        a.push_back(std::min(x, threshold));
    auto cmp = [](U x, U y) { return x > y; };
    std::make_heap(a.begin(), a.end(), cmp);
    U moves = 0;
    auto pop = [&]() {
        std::pop_heap(a.begin(), a.end(), cmp);
        U x = a.back();
        a.pop_back();
        return x;
    };
    while (!a.empty() && a.front() < threshold) {
        if (a.size() < 2)
            return std::nullopt;
        U x = pop(), y = pop();
        a.push_back(std::min<U>(threshold, x + 2 * y));
        std::push_heap(a.begin(), a.end(), cmp);
        ++moves;
    }
    return moves;
}
} // namespace eez::daily

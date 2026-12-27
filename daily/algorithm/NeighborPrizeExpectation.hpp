#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NeighborPrizeExpectation.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NeighborPrizeExpectation.hpp.html
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
inline long double neighbor_prize_expectation(std::span<const std::pair<std::uint32_t, std::uint32_t>> a,
                                              std::uint32_t k) {
    if (!k)
        throw std::invalid_argument("nonzero divisor");
    auto pr = [&](auto p) {
        auto [l, h] = p;
        if (!l || h < l)
            throw std::invalid_argument("positive interval");
        return static_cast<long double>(h / k - (l - 1) / k) / (std::uint64_t(h) - l + 1);
    };
    if (a.empty())
        return 0;
    if (a.size() == 1)
        return pr(a[0]);
    auto prev = pr(a.back());
    long double z = 0;
    for (auto v : a) {
        auto p = pr(v);
        z += p + prev - p * prev;
        prev = p;
    }
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlexibleDayFarePasses.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FlexibleDayFarePasses.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct FlexibleFarePlan {
    std::uint64_t cost;
    std::size_t booklets;
    std::vector<std::size_t> covered;
};
inline FlexibleFarePlan flexible_day_fare_passes(std::span<const std::uint32_t> fares, std::size_t d,
                                                 std::uint64_t price) {
    if (!d || fares.size() > 1000000)
        throw std::invalid_argument("positive pass size, <=1e6 days");
    std::vector<std::size_t> ix(fares.size());
    std::iota(ix.begin(), ix.end(), std::size_t(0));
    std::sort(ix.begin(), ix.end(), [&](auto i, auto j) { return fares[i] > fares[j]; });
    FlexibleFarePlan z{0, 0, {}};
    for (std::size_t i = 0; i < ix.size();) {
        std::size_t end = i + std::min(d, ix.size() - i);
        std::uint64_t sum = 0;
        for (auto j = i; j < end; ++j)
            sum += fares[ix[j]];
        if (sum > price) {
            z.cost += price;
            ++z.booklets;
            z.covered.insert(z.covered.end(), ix.begin() + i, ix.begin() + end);
        } else
            z.cost += sum;
        i = end;
    }
    return z;
}
} // namespace eez::daily

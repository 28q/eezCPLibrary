#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BagSeparationThreshold.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BagSeparationThreshold.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::pair<std::uint64_t, std::int32_t> bag_separation_threshold(std::span<const std::int32_t> up,
                                                                       std::span<const std::int32_t> down) {
    if (up.size() > 1000000 || down.size() > 1000000)
        throw std::length_error("bag size");
    if (down.empty())
        return {0, up.empty() ? 0 : *std::min_element(up.begin(), up.end())};
    if (up.empty())
        return {0, *std::max_element(down.begin(), down.end())};
    std::vector<std::int32_t> v(up.begin(), up.end());
    v.insert(v.end(), down.begin(), down.end());
    std::sort(v.begin(), v.end());
    auto t = v[down.size() - 1];
    std::uint64_t cost = 0;
    for (auto x : up)
        if (x < t)
            cost += std::int64_t(t) - x;
    for (auto x : down)
        if (x > t)
            cost += std::int64_t(x) - t;
    return {cost, t};
}
} // namespace eez::daily

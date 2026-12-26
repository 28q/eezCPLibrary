#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwappableBatteryRuntime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwappableBatteryRuntime.hpp.html
#include <algorithm>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint64_t synchronized_battery_minutes(std::span<const std::uint32_t> capacity, std::uint32_t devices) {
    if (!devices) throw std::invalid_argument("positive device count required");
    if (capacity.size() > std::numeric_limits<std::uint32_t>::max()) throw std::length_error("too many batteries");
    std::uint64_t sum = 0;
    for (auto x : capacity) sum += x;
    std::uint64_t lo = 0, hi = sum / devices;
    while (lo < hi) {
        const auto mid = lo + (hi-lo+1)/2;
        std::uint64_t usable = 0;
        for (auto x : capacity) usable += std::min<std::uint64_t>(x, mid);
        if (usable >= mid * devices) lo = mid; else hi = mid - 1;
    }
    return lo;
}
} // namespace eez::daily

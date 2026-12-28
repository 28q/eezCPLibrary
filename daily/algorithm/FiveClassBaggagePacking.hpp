#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FiveClassBaggagePacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FiveClassBaggagePacking.hpp.html
#include <algorithm>
#include <array>
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
inline bool five_class_baggage_packing(std::array<std::uint64_t, 5> items,
                                       std::array<std::uint64_t, 5> carriers) {
    using U = std::uint64_t;
    std::array<U, 6> a{}, b{};
    U weight = 0, capacity = 0;
    for (unsigned j = 1; j <= 5; ++j) {
        a[j] = items[j - 1];
        b[j] = carriers[j - 1];
        if (a[j] > 10000000000000000ULL || b[j] > 10000000000000000ULL)
            throw std::out_of_range("inventory");
        weight += j * a[j];
        capacity += j * b[j];
    }
    if (weight > capacity)
        return false;
    auto place = [&](unsigned x, unsigned c) {
        U t = std::min(a[x], b[c]);
        a[x] -= t;
        b[c] -= t;
        b[c - x] += t;
    };
    place(5, 5);
    if (a[5])
        return false;
    place(4, 4);
    place(4, 5);
    if (a[4])
        return false;
    place(3, 3);
    place(3, 5);
    place(3, 4);
    if (a[3])
        return false;
    U slots = 0;
    for (unsigned j = 2; j <= 5; ++j)
        slots += (j / 2) * b[j];
    return a[2] <= slots;
}
} // namespace eez::daily

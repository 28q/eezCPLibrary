#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoSeatPacking.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoSeatPacking.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_two_seat_containers_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_two_seat_containers_detail

inline std::optional<std::uint64_t> minimum_two_seat_containers(std::span<const std::uint32_t> p,
                                                                std::uint64_t cap) {
    using namespace minimum_two_seat_containers_detail;
    check(p.size());
    std::vector<std::uint32_t> a(p.begin(), p.end());
    std::sort(a.begin(), a.end());
    if (!a.empty() && a.back() > cap)
        return std::nullopt;
    U num = 0;
    std::size_t l = 0, r = a.size();
    while (l < r) {
        --r;
        ++num;
        if (l < r && U(a[l]) + a[r] <= cap)
            ++l;
    }
    return num;
}
} // namespace eez::daily

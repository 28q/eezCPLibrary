#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CounterRemainderJobs.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CounterRemainderJobs.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_counter_remainder_time_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_counter_remainder_time_detail
inline std::uint64_t minimum_counter_remainder_time(std::span<const std::uint32_t> a,
                                                    std::uint32_t k) {
    using namespace minimum_counter_remainder_time_detail;

    check(a.size());
    if (!k)
        throw std::invalid_argument("zero modulus");
    std::map<U, U> used;
    U end = 0;
    for (U x : a)
        if (x % k) {
            U r = k - x % k;
            end = std::max(end, r + k * used[r] + 1);
            ++used[r];
        }
    return end;
}
} // namespace eez::daily

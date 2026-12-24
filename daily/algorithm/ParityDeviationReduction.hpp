#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParityDeviationReduction.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParityDeviationReduction.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace minimum_parity_deviation_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_parity_deviation_detail
inline std::uint64_t minimum_parity_deviation(std::span<const std::uint32_t> p) {
    using namespace minimum_parity_deviation_detail;

    check(p.size());
    if (p.empty())
        return 0;
    std::vector<U> a;
    U lo = std::numeric_limits<U>::max(), answer = lo;
    for (U x : p) {
        if (!x)
            throw std::invalid_argument("positive values required");
        U y = (x % 2) ? 2 * x : x;
        a.push_back(y);
        lo = std::min(lo, y);
    }
    std::make_heap(a.begin(), a.end());
    for (;;) {
        U hi = a.front();
        answer = std::min(answer, hi - lo);
        if (hi % 2)
            break;
        std::pop_heap(a.begin(), a.end());
        a.back() = hi / 2;
        lo = std::min(lo, a.back());
        std::push_heap(a.begin(), a.end());
    }
    return answer;
}
} // namespace eez::daily

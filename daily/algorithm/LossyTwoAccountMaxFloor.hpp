#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LossyTwoAccountMaxFloor.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LossyTwoAccountMaxFloor.hpp.html
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>

namespace eez::daily {
inline std::uint32_t lossy_two_account_max_floor(std::span<const std::uint32_t> x, std::uint32_t a,
                                                 std::uint32_t b) {
    using U = std::uint64_t;
    if (x.empty() || x.size() > 1000000 || !a || a > b)
        throw std::invalid_argument("accounts or transfer");
    U lo = *std::min_element(x.begin(), x.end()), hi = *std::max_element(x.begin(), x.end());
    while (lo < hi) {
        U mid = lo + (hi - lo + 1) / 2, need = 0, give = 0;
        for (auto v : x)
            if (v < mid)
                need += (mid - v + a - 1) / a;
            else
                give += (v - mid) / b;
        if (need <= give)
            lo = mid;
        else
            hi = mid - 1;
    }
    return static_cast<std::uint32_t>(lo);
}
} // namespace eez::daily

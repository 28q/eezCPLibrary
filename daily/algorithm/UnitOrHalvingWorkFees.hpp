#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnitOrHalvingWorkFees.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnitOrHalvingWorkFees.hpp.html
#include <cstdint>
#include <stdexcept>

namespace eez::daily {
struct WorkFeePlan {
    std::uint64_t cost, units, halves;
};
inline WorkFeePlan unit_or_halving_work_fees(std::uint64_t n, std::uint64_t m, std::uint32_t unit,
                                             std::uint32_t half) {
    if (m > n || n > 1000000000000ULL || unit > 1000000 || half > 1000000)
        throw std::out_of_range("work fee domain");
    WorkFeePlan z{0, 0, 0};
    while (n > m && n / 2 >= m) {
        auto k = n - n / 2;
        if (k * unit <= half) {
            z.cost += k * unit;
            z.units += k;
        } else {
            z.cost += half;
            ++z.halves;
        }
        n /= 2;
    }
    z.cost += (n - m) * unit;
    z.units += n - m;
    return z;
}
} // namespace eez::daily

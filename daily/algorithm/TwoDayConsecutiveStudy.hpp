#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoDayConsecutiveStudy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoDayConsecutiveStudy.hpp.html
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct TwoDayStudyPlan {
    std::vector<std::uint32_t> first, second;
};
inline TwoDayStudyPlan two_day_consecutive_study(std::uint32_t a, std::uint32_t b) {
    if (a > 1000000000 || b > 1000000000)
        throw std::out_of_range("daily budget <=1e9");
    using U = std::uint64_t;
    std::uint32_t k = 0;
    U total = 0;
    while (total + k + 1 <= U(a) + b)
        total += ++k;
    U left = std::min<U>(total, a);
    TwoDayStudyPlan z;
    for (auto i = k; i; --i) {
        if (i <= left) {
            left -= i;
            z.first.push_back(i);
        } else
            z.second.push_back(i);
    }
    return z;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SalaryBandMedianBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SalaryBandMedianBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <functional>
#include <optional>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint32_t>
salary_band_median_budget(std::vector<std::pair<std::uint32_t, std::uint32_t>> a, std::uint64_t budget) {
    using U = std::uint64_t;
    if (!(a.size() % 2) || a.size() > 1000000)
        throw std::invalid_argument("odd headcount");
    std::sort(a.begin(), a.end(), std::greater<>());
    U base = 0, lo = 0, hi = 0;
    for (auto [l, r] : a) {
        if (l > r)
            throw std::invalid_argument("band");
        base += l;
        hi = std::max<U>(hi, r);
    }
    if (base > budget)
        return std::nullopt;
    while (lo < hi) {
        auto m = lo + (hi - lo + 1) / 2, s = base;
        std::size_t need = a.size() / 2 + 1;
        for (auto [l, r] : a)
            if (r >= m && need) {
                s += m > l ? m - l : 0;
                --need;
            }
        if (!need && s <= budget)
            lo = m;
        else
            hi = m - 1;
    }
    return static_cast<std::uint32_t>(lo);
}
} // namespace eez::daily

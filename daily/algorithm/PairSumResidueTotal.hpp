#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PairSumResidueTotal.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PairSumResidueTotal.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t pair_sum_residue_total(std::span<const std::uint64_t> a, std::uint32_t m) {
    if (!m || m > 100000000 || a.size() > 300000)
        throw std::invalid_argument("pair sum limits");
    if (a.size() < 2)
        return 0;
    std::vector<std::uint32_t> r;
    std::uint64_t sum = 0, wraps = 0;
    for (auto x : a) {
        auto y = static_cast<std::uint32_t>(x % m);
        r.push_back(y);
        sum += y;
    }
    std::sort(r.begin(), r.end());
    auto j = r.size();
    for (std::size_t i = 0; i < r.size(); ++i) {
        while (j && r[j - 1] + r[i] >= m)
            --j;
        wraps += r.size() - std::max(i + 1, j);
    }
    return (r.size() - 1) * sum - wraps * m;
}
} // namespace eez::daily

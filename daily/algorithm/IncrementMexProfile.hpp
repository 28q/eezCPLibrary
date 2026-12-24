#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IncrementMexProfile.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IncrementMexProfile.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace increment_mex_costs_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace increment_mex_costs_detail

inline std::vector<std::optional<std::uint64_t>>
increment_mex_costs(std::span<const std::uint32_t> p) {
    using namespace increment_mex_costs_detail;
    check(p.size());
    auto n = p.size();
    if (n == std::numeric_limits<std::size_t>::max())
        throw std::length_error("MEX output too large");
    std::vector<std::uint32_t> f(n + 1);
    for (auto x : p)
        if (x <= n)
            ++f[x];
    std::vector<std::optional<std::uint64_t>> ans(n + 1);
    std::vector<std::size_t> extra;
    U cost = 0;
    for (std::size_t k = 0; k <= n; ++k) {
        ans[k] = cost + f[k];
        if (k == n)
            break;
        if (f[k]) {
            for (std::uint32_t t = 1; t < f[k]; ++t)
                extra.push_back(k);
        } else {
            if (extra.empty())
                break;
            cost += k - extra.back();
            extra.pop_back();
        }
    }
    return ans;
}
} // namespace eez::daily

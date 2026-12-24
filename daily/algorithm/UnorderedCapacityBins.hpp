#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UnorderedCapacityBins.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UnorderedCapacityBins.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
namespace minimum_capacity_bin_count_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_capacity_bin_count_detail
inline std::optional<std::uint64_t> minimum_capacity_bin_count(std::span<const std::uint32_t> a,
                                                               std::uint64_t cap) {
    using namespace minimum_capacity_bin_count_detail;

    check(a.size());
    if (a.size() > 22)
        throw std::length_error("at most 22 items");
    if (a.empty())
        return 0;
    for (auto x : a)
        if (x > cap)
            return std::nullopt;
    using State = std::pair<std::uint32_t, U>;
    unsigned full = (1u << a.size()) - 1;
    std::vector<State> d(full + 1, {100, 0});
    d[0] = {1, 0};
    for (unsigned m = 0; m < full; ++m)
        for (unsigned i = 0; i < a.size(); ++i)
            if (!(m >> i & 1)) {
                auto [trips, last] = d[m];
                State next =
                    last <= cap - a[i] ? State{trips, last + a[i]} : State{trips + 1, a[i]};
                d[m | 1u << i] = std::min(d[m | 1u << i], next);
            }
    return d[full].first;
}
} // namespace eez::daily

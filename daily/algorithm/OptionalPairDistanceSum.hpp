#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OptionalPairDistanceSum.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OptionalPairDistanceSum.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::optional<std::uint64_t> optional_pair_distance_sum(std::span<const std::int32_t> a,
                                                               std::size_t k) {
    if (a.size() > 1000000)
        throw std::length_error("person limit");
    if (k > a.size() || (a.size() - k) % 2)
        return std::nullopt;
    if (k == a.size())
        return 0;
    std::vector<std::int32_t> p(a.begin(), a.end());
    std::sort(p.begin(), p.end());
    using S = std::int64_t;
    constexpr S inf = std::numeric_limits<S>::max() / 4;
    std::vector<S> d(k + 1, inf);
    d[0] = 0;
    for (std::size_t i = 0; i < p.size(); ++i) {
        for (std::size_t j = std::min(k, i + 1) + 1; j--;) {
            S take = d[j] == inf ? inf : d[j] + ((i - j) % 2 ? S(p[i]) : -S(p[i]));
            d[j] = j ? std::min(take, d[j - 1]) : take;
        }
    }
    return static_cast<std::uint64_t>(d[k]);
}
} // namespace eez::daily

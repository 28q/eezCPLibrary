#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DoubleIntervalConsensusSplit.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DoubleIntervalConsensusSplit.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::int64_t double_interval_consensus_split(std::vector<std::pair<std::int32_t, std::int32_t>> a) {
    using T = std::pair<std::int32_t, std::int32_t>;
    using I = std::int64_t;
    auto n = a.size();
    if (n < 2)
        throw std::invalid_argument("two nonempty groups");
    for (auto [l, r] : a)
        if (l > r)
            throw std::invalid_argument("empty interval");
    std::sort(a.begin(), a.end());
    auto meet = [](T u, T v) { return T{std::max(u.first, v.first), std::min(u.second, v.second)}; };
    auto len = [](T u) { return std::max<I>(0, I(u.second) - u.first + 1); };
    T all{std::numeric_limits<std::int32_t>::min(), std::numeric_limits<std::int32_t>::max()};
    std::vector<T> s(n + 1, all);
    for (auto i = n; i--;)
        s[i] = meet(a[i], s[i + 1]);
    T pre = all;
    I best = 0;
    for (std::size_t i = 0; i < n; ++i) {
        best = std::max(best, len(a[i]) + len(meet(pre, s[i + 1])));
        if (i)
            best = std::max(best, len(pre) + len(s[i]));
        pre = meet(pre, a[i]);
    }
    return best;
}
} // namespace eez::daily

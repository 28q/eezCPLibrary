#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrangeHeapDays.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrangeHeapDays.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace minimum_orange_heap_days_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace minimum_orange_heap_days_detail
inline std::uint64_t minimum_orange_heap_days(std::span<const std::uint32_t> a) {
    using namespace minimum_orange_heap_days_detail;

    check(a.size());
    std::map<U, U> memo{{0, 0}, {1, 1}};
    auto get = [&](auto &&self, U x) -> U {
        auto it = memo.find(x);
        if (it != memo.end())
            return it->second;
        U v = 1 + std::min(x % 2 + self(self, x / 2), x % 3 + self(self, x / 3));
        memo.emplace(x, v);
        return v;
    };
    U sum = 0;
    for (U x : a)
        sum += get(get, x);
    return sum;
}
} // namespace eez::daily

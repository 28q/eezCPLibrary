#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FairSingleExchange.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FairSingleExchange.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <span>
#include <stdexcept>

namespace eez::daily {
namespace fair_sum_exchange_count_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace fair_sum_exchange_count_detail
inline std::uint64_t fair_sum_exchange_count(std::span<const std::uint32_t> p,
                                             std::span<const std::uint32_t> q) {
    using namespace fair_sum_exchange_count_detail;

    check(p.size());
    check(q.size());
    U a = 0, b = 0;
    for (auto x : p)
        a += x;
    for (auto x : q)
        b += x;
    if (a < b) {
        std::swap(a, b);
        std::swap(p, q);
    }
    U d = a - b;
    if (d % 2)
        return 0;
    d /= 2;
    std::map<U, U> f;
    for (U y : q)
        ++f[y];
    U answer = 0;
    for (U x : p)
        if (x >= d) {
            auto it = f.find(x - d);
            if (it != f.end())
                answer += it->second;
        }
    return answer;
}
} // namespace eez::daily

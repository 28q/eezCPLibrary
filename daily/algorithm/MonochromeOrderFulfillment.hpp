#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MonochromeOrderFulfillment.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MonochromeOrderFulfillment.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
namespace monochrome_orders_possible_detail {
using U = std::uint64_t;
inline void check(std::size_t n) {
    if (n > std::numeric_limits<std::uint32_t>::max())
        throw std::length_error("label or item count exceeds UINT32_MAX");
}
} // namespace monochrome_orders_possible_detail
inline bool monochrome_orders_possible(std::span<const std::uint32_t> stock,
                                       std::span<const std::uint32_t> orders) {
    using namespace monochrome_orders_possible_detail;

    check(stock.size());
    check(orders.size());
    std::vector<std::uint32_t> q;
    for (auto x : orders)
        if (x)
            q.push_back(x);
    if (q.size() > 16)
        throw std::length_error("at most 16 positive orders");
    if (q.empty())
        return true;
    std::vector<std::uint32_t> a(stock.begin(), stock.end());
    std::sort(a.rbegin(), a.rend());
    if (a.size() > q.size())
        a.resize(q.size());
    unsigned full = (1u << q.size()) - 1;
    std::vector<U> need(full + 1);
    for (unsigned m = 0; m <= full; ++m)
        for (unsigned j = 0; j < q.size(); ++j)
            if (m >> j & 1)
                need[m] += q[j];
    std::vector<unsigned char> ok(full + 1);
    ok[0] = 1;
    for (U x : a) {
        for (unsigned m = full; m; --m) {
            if (ok[m])
                continue;
            for (unsigned t = m; t; t = (t - 1) & m)
                if (need[t] <= x && ok[m ^ t]) {
                    ok[m] = 1;
                    break;
                }
        }
        if (ok[full])
            return true;
    }
    return false;
}
} // namespace eez::daily

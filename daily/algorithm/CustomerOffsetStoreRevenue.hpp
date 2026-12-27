#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CustomerOffsetStoreRevenue.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CustomerOffsetStoreRevenue.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <iterator>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct CustomerOffsetRevenue {
    std::uint64_t revenue, price;
    unsigned buyers;
};
inline std::vector<CustomerOffsetRevenue>
customer_offset_store_revenue(std::span<const std::uint32_t> customers,
                              std::span<const std::uint32_t> items) {
    using S = std::int64_t;
    if (customers.size() > 200000)
        throw std::length_error("buyers");
    std::vector<std::uint32_t> b(customers.begin(), customers.end());
    std::sort(b.begin(), b.end(), std::greater<>());
    struct Line {
        S start, base;
        unsigned n;
    };
    std::vector<Line> lines;
    for (unsigned j = 1; j <= b.size(); ++j) {
        if (j < b.size() && b[j] == b[j - 1])
            continue;
        S c = S(j) * b[j - 1], at = 0;
        while (!lines.empty()) {
            const auto &last = lines.back();
            S num = last.base - c, den = j - last.n;
            at = num / den + (num % den > 0);
            if (at > last.start)
                break;
            lines.pop_back();
        }
        lines.push_back({lines.empty() ? std::numeric_limits<S>::min() : at, c, j});
    }
    std::vector<CustomerOffsetRevenue> z;
    for (auto x : items) {
        if (lines.empty()) {
            z.push_back({0, 0, 0});
            continue;
        }
        auto it = std::prev(std::upper_bound(lines.begin(), lines.end(), S(x),
                                             [](S k, const Line &l) { return k < l.start; }));
        auto price = std::uint64_t(x) + b[it->n - 1];
        z.push_back({price * it->n, price, it->n});
    }
    return z;
}
} // namespace eez::daily

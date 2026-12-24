#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OrderedPairGcdInventory.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OrderedPairGcdInventory.hpp.html
#include <cstddef>
#include <cstdint>
#include <map>
#include <numeric>
#include <optional>
#include <span>
#include <vector>

namespace eez::daily {
// Recover the unique descending source bag, including zeros. The target is the
// full ordered-pair gcd table with its diagonal, flattened in any order.
inline std::optional<std::vector<std::uint32_t>>
recover_ordered_gcd_bag(std::span<const std::uint32_t> table) {
    auto isqrt = [](std::size_t v) {
        std::size_t lo = 0, hi = v;
        while (lo < hi) {
            const std::size_t m = lo + (hi - lo) / 2 + 1;
            if (m > v / m)
                hi = m - 1;
            else
                lo = m;
        }
        return lo;
    };
    const std::size_t n = isqrt(table.size());
    if (n * n != table.size())
        return std::nullopt;
    std::map<std::uint32_t, std::size_t> left;
    std::size_t zeros = 0;
    for (auto v : table) {
        if (v == 0)
            ++zeros;
        else
            ++left[v];
    }
    const std::size_t z = isqrt(zeros);
    if (z * z != zeros)
        return std::nullopt;
    auto take = [&](std::uint32_t v, std::size_t c) {
        auto it = left.find(v);
        if (it == left.end() || it->second < c)
            return false;
        it->second -= c;
        if (!it->second)
            left.erase(it);
        return true;
    };
    std::vector<std::uint32_t> p;
    p.reserve(n);
    while (p.size() < n - z) {
        if (left.empty())
            return std::nullopt;
        const auto x = left.rbegin()->first;
        if (!take(x, 1 + 2 * z))
            return std::nullopt;
        for (const auto y : p)
            if (!take(std::gcd(x, y), 2))
                return std::nullopt;
        p.push_back(x);
    }
    if (!left.empty())
        return std::nullopt;
    p.resize(n, 0);
    return p;
}
} // namespace eez::daily

#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniversalTriangleCopies.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniversalTriangleCopies.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
inline std::vector<std::pair<std::size_t, std::size_t>>
universal_triangle_copies(std::span<const std::uint32_t> a) {
    std::vector<std::pair<std::uint32_t, std::size_t>> p;
    for (std::size_t i = 0; i < a.size(); ++i) {
        if (!a[i])
            throw std::invalid_argument("positive side");
        p.emplace_back(a[i], i);
    }
    if (p.size() < 3)
        return {};
    std::sort(p.begin(), p.end());
    std::size_t l = 0, b = 0, e = 0;
    for (std::size_t r = 0; r < p.size(); ++r) {
        while (r - l >= 2 && std::uint64_t(p[l].first) + p[l + 1].first <= p[r].first)
            ++l;
        if (r + 1 - l > e - b) {
            b = l;
            e = r + 1;
        }
    }
    std::vector<std::pair<std::size_t, std::size_t>> z;
    for (std::size_t i = 0; i < p.size(); ++i)
        if (i < b || i >= e)
            z.emplace_back(p[i].second, p[e - 1].second);
    return z;
}
} // namespace eez::daily

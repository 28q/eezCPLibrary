#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CallerStepCircleElimination.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CallerStepCircleElimination.hpp.html
#include "../data-structure/FenwickTree.hpp"
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::vector<std::size_t> caller_step_circle_elimination(std::span<const std::uint64_t> a,
                                                               std::size_t start = 0) {
    auto n = a.size();
    if (!n || n > 1000000 || start >= n)
        throw std::invalid_argument("circle");
    for (auto x : a)
        if (!x)
            throw std::invalid_argument("zero step");
    FenwickTree<int> alive(std::vector<int>(n, 1));
    std::vector<std::size_t> z;
    auto r = start;
    for (auto m = n; m > 1; --m) {
        auto i = alive.lower_bound(static_cast<int>(r + 1));
        auto at = (r + (a[i] - 1) % m) % m;
        auto j = alive.lower_bound(static_cast<int>(at + 1));
        alive.add(j, -1);
        z.push_back(j);
        r = at % (m - 1);
    }
    z.push_back(alive.lower_bound(1));
    return z;
}
} // namespace eez::daily

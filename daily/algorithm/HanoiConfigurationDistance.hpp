#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/HanoiConfigurationDistance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/HanoiConfigurationDistance.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// Classical 3 pegs. Lists are peg IDs in disk order from smallest to largest.
inline std::uint64_t hanoi_configuration_distance(std::span<const int> p, std::span<const int> q) {
    using namespace transport_detail;
    check(p.size() == q.size());
    for (int v : p)
        check(v >= 0 && v < 3);
    for (int v : q)
        check(v >= 0 && v < 3);
    auto k = p.size();
    while (k && p[k - 1] == q[k - 1])
        --k;
    if (!k)
        return 0;
    if (k > 63)
        throw std::length_error("at most 63 varying disks");
    --k;
    int a = p[k], b = q[k], c = 3 - a - b;
    auto tower = [&](std::span<const int> s, int target) {
        U cost = 0;
        for (std::size_t i = k; i--;)
            if (s[i] != target) {
                cost += U(1) << i;
                target = 3 - s[i] - target;
            }
        return cost;
    };
    U direct = tower(p, c) + 1 + tower(q, c);
    U via = tower(p, b) + (U(1) << k) + 1 + tower(q, a);
    return std::min(direct, via);
}
} // namespace eez::daily

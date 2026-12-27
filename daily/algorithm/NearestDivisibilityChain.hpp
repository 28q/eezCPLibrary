#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/NearestDivisibilityChain.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/NearestDivisibilityChain.hpp.html
#include <algorithm>
#include <array>
#include <stdexcept>

namespace eez::daily {
struct DivisibilityChainPlan {
    unsigned changes;
    std::array<unsigned, 3> values;
};
inline DivisibilityChainPlan nearest_divisibility_chain(unsigned a, unsigned b, unsigned c) {
    if (!a || !b || !c || std::max({a, b, c}) > 100000)
        throw std::out_of_range("positive values <=100000");
    unsigned u = a + b - 2;
    DivisibilityChainPlan z{u, {1, 1, c}};
    auto gap = [](unsigned x, unsigned y) { return x > y ? x - y : y - x; };
    for (unsigned x = 1; x <= a + u; ++x)
        for (unsigned y = x; y <= b + u; y += x) {
            auto k = std::max(1U, c / y);
            for (auto h : {k, k + 1}) {
                unsigned v = h * y, cost = gap(x, a) + gap(y, b) + gap(v, c);
                if (cost < z.changes)
                    z = {cost, {x, y, v}};
            }
        }
    return z;
}
} // namespace eez::daily

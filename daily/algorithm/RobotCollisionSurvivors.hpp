#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RobotCollisionSurvivors.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RobotCollisionSurvivors.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
namespace eez::daily {
// Unit speed: smaller health disappears, winner loses one, equal health destroys both.
inline std::vector<std::uint32_t> robot_collision_survivors(std::span<const std::int32_t> p,
                                                            std::span<const int> right,
                                                            std::span<const std::uint32_t> health) {
    using namespace transport_detail;
    int n = size(p.size());
    check(p.size() == right.size() && p.size() == health.size());
    bits(right);
    std::vector<int> order(n), stack;
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return p[a] < p[b]; });
    std::vector<std::uint32_t> h(health.begin(), health.end());
    for (int i = 0; i < n; ++i) {
        int v = order[i];
        check(h[v] > 0 && (!i || p[order[i - 1]] != p[v]));
        if (right[v]) {
            stack.push_back(v);
            continue;
        }
        while (h[v] && !stack.empty()) {
            int u = stack.back();
            if (h[u] < h[v]) {
                h[u] = 0;
                --h[v];
                stack.pop_back();
            } else if (h[u] == h[v]) {
                h[u] = h[v] = 0;
                stack.pop_back();
            } else {
                --h[u];
                h[v] = 0;
            }
        }
    }
    return h;
}
} // namespace eez::daily

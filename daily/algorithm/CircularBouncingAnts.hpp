#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBouncingAnts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBouncingAnts.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
namespace eez::daily {
// Equal unit speeds on a circle; head-on collisions reverse both ants.
inline std::vector<std::uint32_t> circular_bouncing_ants(std::uint32_t circumference,
                                                         std::span<const std::uint32_t> p,
                                                         std::span<const int> clockwise,
                                                         std::uint64_t time) {
    using namespace transport_detail;
    check(circumference > 0 && p.size() == clockwise.size());
    bits(clockwise);
    int n = size(p.size());
    if (!n)
        return {};
    std::vector<int> order(n);
    std::iota(order.begin(), order.end(), 0);
    std::sort(order.begin(), order.end(), [&](int a, int b) { return p[a] < p[b]; });
    std::int64_t off = 0, full = (time / circumference) % U(n), rem = time % circumference,
                 L = circumference;
    std::vector<std::uint32_t> ghost, answer(n);
    for (int k = 0; k < n; ++k) {
        int i = order[k];
        check(p[i] < circumference && (!k || p[order[k - 1]] != p[i]));
        std::int64_t z = p[i];
        if (clockwise[i]) {
            z += rem;
            off += full + (z >= L);
            if (z >= L)
                z -= L;
        } else {
            z -= rem;
            off -= full + (z < 0);
            if (z < 0)
                z += L;
        }
        off %= n;
        ghost.push_back(static_cast<std::uint32_t>(z));
    }
    std::sort(ghost.begin(), ghost.end());
    if (off < 0)
        off += n;
    for (int k = 0; k < n; ++k)
        answer[order[k]] = ghost[(k + off) % n];
    return answer;
}
} // namespace eez::daily

#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FallingAntExitOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/FallingAntExitOrder.hpp.html
#include "detail/TransportTree.hpp"
#include <numeric>
#include <tuple>
namespace eez::daily {
struct FallingAntExit {
    std::uint32_t time;
    int ant;
    bool right;
};
// Equal speeds; head-on contact reverses both ants. Return identified departures.
inline std::vector<FallingAntExit> falling_ant_exit_order(std::uint32_t length,
                                                          std::span<const std::uint32_t> pos,
                                                          std::span<const int> right) {
    using namespace transport_detail;
    check(pos.size() == right.size());
    bits(right);
    int n = size(pos.size());
    std::vector<int> ids(n);
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int u, int v) { return pos[u] < pos[v]; });
    std::vector<std::pair<std::uint32_t, bool>> events;
    for (int i = 0; i < n; ++i) {
        int v = ids[i];
        check(pos[v] > 0 && pos[v] < length && (!i || pos[ids[i - 1]] < pos[v]));
        events.emplace_back(right[v] ? length - pos[v] : pos[v], bool(right[v]));
    }
    std::sort(events.begin(), events.end());
    int lo = 0, hi = n;
    std::vector<FallingAntExit> out;
    for (auto [t, r] : events)
        out.push_back({t, r ? ids[--hi] : ids[lo++], r});
    return out;
}
} // namespace eez::daily

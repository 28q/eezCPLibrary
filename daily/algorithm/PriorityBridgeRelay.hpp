#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityBridgeRelay.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityBridgeRelay.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <tuple>
namespace eez::daily {
struct BridgeCarrier {
    std::uint32_t outward, pickup, inward, unload;
};
struct BridgeRelayPlan {
    std::uint64_t final_arrival;
    std::vector<std::pair<int, bool>> crossings;
};
// One bridge, right-bank waiters first, then largest (outward+inward, worker ID).
inline std::optional<BridgeRelayPlan> priority_bridge_relay(int boxes,
                                                            std::span<const BridgeCarrier> workers) {
    using namespace transport_detail;
    check(boxes >= 0);
    int k = size(workers.size());
    if (boxes && !k)
        return std::nullopt;
    using E = std::pair<U, int>;
    std::priority_queue<E> left, right;
    std::priority_queue<E, std::vector<E>, std::greater<E>> back_left, loaded;
    auto priority = [&](int v) { return E{U(workers[v].outward) + workers[v].inward, v}; };
    for (int i = 0; i < k; ++i)
        left.push(priority(i));
    BridgeRelayPlan ans{0, {}};
    auto &t = ans.final_arrival;
    int free = boxes, returned = 0;
    while (returned < boxes) {
        while (!loaded.empty() && loaded.top().first <= t) {
            right.push(priority(loaded.top().second));
            loaded.pop();
        }
        while (!back_left.empty() && back_left.top().first <= t) {
            left.push(priority(back_left.top().second));
            back_left.pop();
        }
        if (!right.empty()) {
            int v = right.top().second;
            right.pop();
            t = add(t, workers[v].inward);
            ++returned;
            ans.crossings.emplace_back(v, true);
            if (free)
                back_left.emplace(add(t, workers[v].unload), v);
        } else if (free && !left.empty()) {
            int v = left.top().second;
            left.pop();
            --free;
            t = add(t, workers[v].outward);
            ans.crossings.emplace_back(v, false);
            loaded.emplace(add(t, workers[v].pickup), v);
        } else {
            U next = std::numeric_limits<U>::max();
            if (free && !back_left.empty())
                next = back_left.top().first;
            if (!loaded.empty())
                next = std::min(next, loaded.top().first);
            t = next;
        }
    }
    return ans;
}
} // namespace eez::daily

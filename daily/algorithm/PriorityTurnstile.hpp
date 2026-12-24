#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PriorityTurnstile.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/PriorityTurnstile.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
namespace eez::daily {
inline std::vector<std::uint64_t> priority_turnstile(std::span<const std::uint64_t> arrive,
                                                     std::span<const int> direction,
                                                     int idle_priority = 1) {
    using namespace transport_detail;
    check(arrive.size() == direction.size() && (idle_priority == 0 || idle_priority == 1));
    bits(direction);
    int n = size(arrive.size());
    std::vector<int> order(n);
    for (int i = 0; i < n; ++i)
        order[i] = i;
    std::stable_sort(order.begin(), order.end(), [&](int a, int b) { return arrive[a] < arrive[b]; });
    std::deque<int> wait[2];
    std::vector<U> out(n);
    int i = 0, pref = idle_priority;
    U time = 0;
    for (int k = 0; k < n; ++k) {
        if (wait[0].empty() && wait[1].empty() && i < n && time < arrive[order[i]]) {
            time = arrive[order[i]];
            pref = idle_priority;
        }
        while (i < n && arrive[order[i]] <= time) {
            int id = order[i++];
            wait[direction[id]].push_back(id);
        }
        int b = wait[pref].empty() ? 1 - pref : pref;
        int id = wait[b].front();
        wait[b].pop_front();
        out[id] = time;
        pref = b;
        if (k + 1 < n)
            time = add(time, 1);
    }
    return out;
}
} // namespace eez::daily

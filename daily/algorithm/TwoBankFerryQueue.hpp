#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TwoBankFerryQueue.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TwoBankFerryQueue.hpp.html
#include "detail/TransportTree.hpp"
#include <utility>
namespace eez::daily {
// Cars given in input order; stable FIFO on each bank, ties keep original order.
inline std::vector<std::uint64_t>
two_bank_ferry_queue(std::span<const std::pair<std::uint64_t, int>> arrival, int capacity,
                     std::uint64_t crossing) {
    using namespace transport_detail;
    check(capacity > 0 && crossing > 0);
    int n = size(arrival.size());
    std::vector<int> queue[2];
    for (int i = 0; i < n; ++i) {
        auto [t, b] = arrival[i];
        (void)t;
        check(b == 0 || b == 1);
        queue[b].push_back(i);
    }
    for (auto &q : queue)
        std::stable_sort(q.begin(), q.end(),
                         [&](int l, int r) { return arrival[l].first < arrival[r].first; });
    std::vector<U> finish(n);
    int at[] = {0, 0};
    int side = 0;
    U tm = 0;
    while (std::size_t(at[0]) < queue[0].size() || std::size_t(at[1]) < queue[1].size()) {
        U next = ~U(0);
        for (int b : {0, 1})
            if (std::size_t(at[b]) < queue[b].size())
                next = std::min(next, arrival[queue[b][at[b]]].first);
        tm = std::max(tm, next);
        U end = add(tm, crossing);
        for (int k = 0; k < capacity && std::size_t(at[side]) < queue[side].size() &&
                        arrival[queue[side][at[side]]].first <= tm;
             ++k)
            finish[queue[side][at[side]++]] = end;
        side ^= 1;
        tm = end;
    }
    return finish;
}
} // namespace eez::daily

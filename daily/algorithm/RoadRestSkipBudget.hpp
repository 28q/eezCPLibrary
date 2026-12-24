#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRestSkipBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRestSkipBudget.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// After each leg except the last, departures occur on a tick multiple of period unless that rest is
// skipped.
inline std::optional<int> road_rest_skip_budget(std::span<const std::uint32_t> travel_ticks,
                                                std::uint32_t period, std::uint64_t deadline_ticks) {
    using namespace transport_detail;
    check(period > 0);
    int n = size(travel_ticks.size());
    if (!n)
        return 0;
    const U inf = std::numeric_limits<U>::max();
    std::vector<U> cur(n, inf), next(n, inf);
    cur[0] = 0;
    for (int j = 0; j < n; ++j) {
        std::fill(next.begin(), next.end(), inf);
        for (int k = 0; k <= j; ++k)
            if (cur[k] != inf) {
                U t = cur[k] + travel_ticks[j];
                if (j + 1 < n) {
                    next[k + 1] = std::min(next[k + 1], t);
                    auto rem = t % period;
                    if (rem)
                        t += period - rem;
                }
                next[k] = std::min(next[k], t);
            }
        cur.swap(next);
    }
    for (int k = 0; k < n; ++k)
        if (cur[k] <= deadline_ticks)
            return k;
    return std::nullopt;
}
} // namespace eez::daily

#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadLaneChanges.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadLaneChanges.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Obstacles as forbidden lane masks, any sideways jump into an open lane at the CURRENT column.
inline std::optional<int> road_lane_changes(std::span<const int> blocked, int lanes, int start_lane) {
    using namespace transport_detail;
    check(lanes > 0 && lanes <= 30 && 0 <= start_lane && start_lane < lanes && !blocked.empty());
    for (int x : blocked)
        check(x >= 0 && unsigned(x) < (1u << lanes));
    if (blocked.front() >> start_lane & 1)
        return std::nullopt;
    int inf = std::numeric_limits<int>::max();
    std::vector<int> dp(lanes, inf);
    dp[start_lane] = 0;
    for (int mask : blocked) {
        for (int j = 0; j < lanes; ++j)
            if (mask >> j & 1)
                dp[j] = inf;
        int best = *std::min_element(dp.begin(), dp.end());
        if (best == inf)
            return std::nullopt;
        for (int j = 0; j < lanes; ++j)
            if (!(mask >> j & 1))
                dp[j] = std::min(dp[j], best + 1);
    }
    return *std::min_element(dp.begin(), dp.end());
}
} // namespace eez::daily

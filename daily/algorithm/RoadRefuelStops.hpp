#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoadRefuelStops.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoadRefuelStops.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <queue>
#include <tuple>
namespace eez::daily {
// Unlimited tank, one unit of fuel per distance. Every used station transfers its entire supply once.
inline std::optional<std::vector<int>>
road_refuel_stops(std::uint32_t goal, std::uint32_t initial,
                  std::span<const std::pair<std::uint32_t, std::uint32_t>> stations) {
    using namespace transport_detail;
    int n = size(stations.size());
    std::vector<std::tuple<unsigned, unsigned, int>> s;
    for (int i = 0; i < n; ++i) {
        auto [p, f] = stations[i];
        check(p <= goal);
        s.emplace_back(p, f, i);
    }
    std::sort(s.begin(), s.end());
    std::priority_queue<std::pair<unsigned, int>> pool;
    U reach = initial;
    std::size_t j = 0;
    std::vector<int> ans;
    while (reach < goal) {
        while (j < s.size() && std::get<0>(s[j]) <= reach) {
            auto [p, f, id] = s[j++];
            (void)p;
            if (f)
                pool.emplace(f, id);
        }
        if (pool.empty())
            return std::nullopt;
        auto [fuel, id] = pool.top();
        pool.pop();
        reach += fuel;
        ans.push_back(id);
    }
    std::sort(ans.begin(), ans.end(), [&](int u, int v) {
        return std::pair{stations[u].first, u} < std::pair{stations[v].first, v};
    });
    return ans;
}
} // namespace eez::daily

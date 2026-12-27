#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PricedRoadFuel.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PricedRoadFuel.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <tuple>
namespace eez::daily {
struct RoadFuelBuy {
    std::uint64_t cost;
    std::vector<std::pair<int, std::uint32_t>> at_station;
};
// Buy any nonnegative amount at given unit prices, subject to a tank cap and 1 fuel per road unit.
inline std::optional<RoadFuelBuy>
priced_road_fuel(std::uint32_t goal, std::uint32_t cap, std::uint32_t initial,
                 std::span<const std::pair<std::uint32_t, std::uint32_t>> stations) {
    using namespace transport_detail;
    check(initial <= cap);
    int n = size(stations.size());
    using S = std::tuple<std::uint32_t, std::uint32_t, int>;
    std::vector<S> all, s;
    for (int i = 0; i < n; ++i) {
        auto [x, c] = stations[i];
        check(x <= goal);
        if (x < goal)
            all.emplace_back(x, c, i);
    }
    std::sort(all.begin(), all.end());
    for (auto row : all)
        if (s.empty() || std::get<0>(s.back()) != std::get<0>(row))
            s.push_back(row);
    s.emplace_back(goal, 0, -1);
    if (std::get<0>(s[0]) > initial)
        return std::nullopt;
    std::uint32_t fuel = initial - std::get<0>(s[0]);
    std::vector<std::size_t> next(s.size()), stack{s.size() - 1};
    for (std::size_t i = s.size() - 1; i--;) {
        while (std::get<1>(s[stack.back()]) > std::get<1>(s[i]))
            stack.pop_back();
        next[i] = stack.back();
        stack.push_back(i);
    }
    RoadFuelBuy ans{0, {}};
    for (std::size_t i = 0; i + 1 < s.size(); ++i) {
        auto [x, c, id] = s[i];
        auto gap = std::get<0>(s[i + 1]) - x;
        if (gap > cap)
            return std::nullopt;
        auto target = std::min(cap, std::get<0>(s[next[i]]) - x);
        if (fuel < target) {
            auto buy = target - fuel;
            ans.cost += U(buy) * c;
            ans.at_station.emplace_back(id, buy);
            fuel = target;
        }
        fuel -= gap;
    }
    return ans;
}
} // namespace eez::daily

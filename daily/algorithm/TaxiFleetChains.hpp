#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TaxiFleetChains.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/TaxiFleetChains.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/DAGPathCover.hpp"
namespace eez::daily {
struct TaxiAppointment {
    std::int32_t begin, end, pick_x, pick_y, drop_x, drop_y;
};
// Bookings are fixed in time. Between one drop and the next pickup a taxi travels at unit Manhattan
// speed.
inline std::vector<std::vector<int>> taxi_fleet_chains(std::span<const TaxiAppointment> rides) {
    using I = std::int64_t;
    using namespace transport_detail;
    int n = size(rides.size());
    std::vector<std::pair<int, int>> edges;
    auto d = [](I a, I b) { return std::max(a - b, b - a); };
    for (int i = 0; i < n; ++i) {
        auto r = rides[i];
        check(r.begin < r.end && d(r.pick_x, r.drop_x) + d(r.pick_y, r.drop_y) <= I(r.end) - r.begin);
        for (int j = 0; j < n; ++j) {
            auto s = rides[j];
            if (I(r.end) + d(r.drop_x, s.pick_x) + d(r.drop_y, s.pick_y) <= s.begin)
                edges.emplace_back(i, j);
        }
    }
    size(edges.size());
    return minimum_dag_path_cover(n, edges).paths;
}
} // namespace eez::daily

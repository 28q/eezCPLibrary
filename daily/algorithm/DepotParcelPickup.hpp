#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DepotParcelPickup.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DepotParcelPickup.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
struct DepotParcelPlan {
    std::uint64_t distance;
    std::vector<std::vector<int>> trips;
};
// Deliver at most K parcels on each run from 0; only the final run may end away from 0.
inline std::optional<DepotParcelPlan> depot_parcel_delivery(std::span<const std::int32_t> addresses,
                                                            int capacity) {
    using namespace transport_detail;
    check(capacity >= 0);
    const int n = size(addresses.size());
    std::vector<std::pair<U, int>> a[2];
    DepotParcelPlan ans{0, {}};
    for (int i = 0; i < n; ++i)
        if (addresses[i]) {
            std::int64_t x = addresses[i];
            a[x > 0].emplace_back(U(x > 0 ? x : -x), i);
        }
    if (!capacity)
        return a[0].empty() && a[1].empty() ? std::optional{ans} : std::nullopt;
    U longest = 0;
    std::size_t open = 0;
    for (auto &side : a) {
        std::sort(side.rbegin(), side.rend());
        for (std::size_t i = 0; i < side.size();) {
            const U far = side[i].first;
            if (far > longest) {
                longest = far;
                open = ans.trips.size();
            }
            ans.distance += 2 * far;
            auto &run = ans.trips.emplace_back();
            auto end = std::min(side.size(), i + std::size_t(capacity));
            while (i < end)
                run.push_back(side[i++].second);
            std::reverse(run.begin(), run.end());
        }
    }
    if (longest) {
        ans.distance -= longest;
        std::swap(ans.trips[open], ans.trips.back());
    }
    return ans;
}
} // namespace eez::daily

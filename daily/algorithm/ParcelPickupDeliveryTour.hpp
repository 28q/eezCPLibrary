#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParcelPickupDeliveryTour.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParcelPickupDeliveryTour.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
struct ParcelTour {
    std::uint64_t distance;
    std::vector<std::pair<int, bool>> visits;
};
// Distinct requests (pickup,drop), unit size; even equal-coordinate service events are explicit.
inline std::optional<ParcelTour>
parcel_pickup_delivery_tour(std::span<const std::pair<std::int32_t, std::int32_t>> parcels,
                            std::int32_t start, std::int32_t goal, int capacity) {
    using namespace transport_detail;
    check(capacity >= 0);
    if (parcels.size() > 10)
        throw std::length_error("parcel tour: ten parcels maximum");
    int n = int(parcels.size());
    auto dist = [](std::int64_t x, std::int64_t y) { return U(std::max(x - y, y - x)); };
    if (!n)
        return ParcelTour{dist(start, goal), {}};
    if (!capacity)
        return std::nullopt;
    std::vector<int> pow{1};
    std::vector<std::int32_t> x(2 * n + 1);
    for (int i = 0; i < n; ++i) {
        pow.push_back(3 * pow.back());
        x[i] = parcels[i].first;
        x[i + n] = parcels[i].second;
    }
    x.back() = start;
    const int masks = pow.back(), cols = 2 * n + 1;
    const U inf = std::numeric_limits<U>::max();
    std::vector<U> dp(masks * cols, inf);
    std::vector<unsigned char> prev(masks * cols);
    dp[2 * n] = 0;
    for (int m = 0; m < masks - 1; ++m) {
        int load = 0;
        for (int i = 0; i < n; ++i)
            load += m / pow[i] % 3 == 1;
        for (int i = 0; i < n; ++i) {
            int d = m / pow[i] % 3;
            if (d == 2 || (d == 0 && load >= capacity))
                continue;
            int v = i + d * n, to = (m + pow[i]) * cols + v;
            for (int j = 0; j < cols; ++j)
                if (dp[m * cols + j] != inf) {
                    U cost = dp[m * cols + j] + dist(x[j], x[v]);
                    if (cost < dp[to]) {
                        dp[to] = cost;
                        prev[to] = static_cast<unsigned char>(j);
                    }
                }
        }
    }
    U best = inf;
    int last = 0, m = masks - 1;
    for (int j = 0; j < 2 * n; ++j)
        if (dp[m * cols + j] != inf) {
            U cost = dp[m * cols + j] + dist(x[j], goal);
            if (cost < best) {
                best = cost;
                last = j;
            }
        }
    ParcelTour ans{best, {}};
    while (m) {
        int i = last % n;
        ans.visits.emplace_back(i, last >= n);
        int j = prev[m * cols + last];
        m -= pow[i];
        last = j;
    }
    std::reverse(ans.visits.begin(), ans.visits.end());
    return ans;
}
} // namespace eez::daily

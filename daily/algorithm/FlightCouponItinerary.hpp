#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/FlightCouponItinerary.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/FlightCouponItinerary.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
// Smallest lexicographic vertex itinerary that consumes every directed coupon exactly once.
inline std::optional<std::vector<int>>
flight_coupon_itinerary(int n, int start, std::span<const std::pair<int, int>> flights) {
    using namespace transport_detail;
    check(n > 0 && start >= 0 && start < n);
    int m = size(flights.size());
    std::vector<std::vector<int>> g(n);
    std::vector<std::int64_t> d(n);
    for (auto [u, v] : flights) {
        check(u >= 0 && u < n && v >= 0 && v < n);
        g[u].push_back(v);
        ++d[u];
        --d[v];
    }
    int ends = 0;
    for (int i = 0; i < n; ++i) {
        if (d[i] == -1)
            ++ends;
        else if (d[i] != 0 && (i != start || d[i] != 1))
            return std::nullopt;
    }
    if (ends > 1)
        return std::nullopt;
    for (auto &v : g)
        std::sort(v.rbegin(), v.rend());
    std::vector<int> stack{start}, ans;
    while (!stack.empty()) {
        int v = stack.back();
        if (g[v].empty()) {
            ans.push_back(v);
            stack.pop_back();
        } else {
            int u = g[v].back();
            g[v].pop_back();
            stack.push_back(u);
        }
    }
    if (ans.size() != std::size_t(m) + 1)
        return std::nullopt;
    std::reverse(ans.begin(), ans.end());
    return ans;
}
} // namespace eez::daily

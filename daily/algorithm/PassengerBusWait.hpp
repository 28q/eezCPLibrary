#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/PassengerBusWait.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/PassengerBusWait.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>
namespace eez::daily {
struct PassengerBuses {
    std::uint32_t wait;
    std::vector<std::vector<int>> groups;
};
// One-use buses; each leaves once at the last assigned passenger's arrival time.
inline std::optional<PassengerBuses> passenger_bus_wait(std::span<const std::uint32_t> arrivals,
                                                        int buses, int seats) {
    using namespace transport_detail;
    check(buses >= 0 && seats >= 0);
    int n = size(arrivals.size());
    if (!n)
        return PassengerBuses{0, {}};
    if (std::int64_t(buses) * seats < n)
        return std::nullopt;
    std::vector<std::pair<std::uint32_t, int>> a;
    for (int i = 0; i < n; ++i)
        a.emplace_back(arrivals[i], i);
    std::sort(a.begin(), a.end());
    auto fit = [&](std::int64_t limit, PassengerBuses *plan) {
        int i = 0, used = 0;
        while (i < n) {
            if (++used > buses)
                return false;
            int l = i;
            auto first = a[i].first;
            if (plan)
                plan->groups.emplace_back();
            while (i < n && i - l < seats && a[i].first - first <= limit) {
                if (plan)
                    plan->groups.back().push_back(a[i].second);
                ++i;
            }
        }
        return true;
    };
    std::int64_t lo = -1, hi = a.back().first - a.front().first;
    while (hi - lo > 1) {
        auto mid = lo + (hi - lo) / 2;
        if (fit(mid, nullptr))
            hi = mid;
        else
            lo = mid;
    }
    PassengerBuses ans{static_cast<std::uint32_t>(hi), {}};
    fit(hi, &ans);
    return ans;
}
} // namespace eez::daily

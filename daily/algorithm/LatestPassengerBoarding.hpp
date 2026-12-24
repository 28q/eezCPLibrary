#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LatestPassengerBoarding.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/LatestPassengerBoarding.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <set>
namespace eez::daily {
// Distinct existing passenger arrivals; buses have identical positive capacity.
inline std::optional<std::int64_t> latest_passenger_boarding(std::vector<int> departures,
                                                             std::vector<int> passengers, int capacity,
                                                             int earliest = 0) {
    using namespace transport_detail;
    check(capacity > 0);
    std::sort(departures.begin(), departures.end());
    std::sort(passengers.begin(), passengers.end());
    check(std::adjacent_find(passengers.begin(), passengers.end()) == passengers.end());
    if (departures.empty())
        return std::nullopt;
    std::size_t i = 0;
    int used = 0;
    for (int t : departures) {
        used = 0;
        while (i < passengers.size() && passengers[i] <= t && used < capacity) {
            ++i;
            ++used;
        }
    }
    std::int64_t ans = used == capacity ? std::int64_t(passengers[i - 1]) - 1 : departures.back();
    while (i && passengers[i - 1] > ans)
        --i;
    while (i && passengers[i - 1] == ans) {
        --i;
        --ans;
    }
    if (ans < earliest)
        return std::nullopt;
    return ans;
}
} // namespace eez::daily

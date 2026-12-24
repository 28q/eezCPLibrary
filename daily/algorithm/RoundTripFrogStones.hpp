#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RoundTripFrogStones.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RoundTripFrogStones.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct RoundTripFrogPlan {
    std::uint64_t max_jump;
    std::vector<int> itinerary;
};
// Travel between both endpoints and return; an interior stone can be visited only once.
inline RoundTripFrogPlan round_trip_frog_stones(std::span<const std::int32_t> x) {
    using namespace transport_detail;
    int n = size(x.size());
    check(n > 0);
    for (int i = 1; i < n; ++i)
        check(x[i - 1] < x[i]);
    RoundTripFrogPlan ans{0, {0}};
    if (n == 1)
        return ans;
    for (std::size_t i = 2; i + 1 < x.size(); i += 2)
        ans.itinerary.push_back(int(i));
    ans.itinerary.push_back(n - 1);
    for (int i = (n - 2) % 2 == 1 ? n - 2 : n - 3; i >= 1; i -= 2)
        ans.itinerary.push_back(i);
    ans.itinerary.push_back(0);
    for (std::size_t j = 1; j < ans.itinerary.size(); ++j) {
        auto d = std::int64_t(x[ans.itinerary[j]]) - x[ans.itinerary[j - 1]];
        ans.max_jump = std::max(ans.max_jump, U(std::max(d, -d)));
    }
    return ans;
}
} // namespace eez::daily

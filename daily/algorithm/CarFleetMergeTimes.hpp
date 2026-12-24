#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CarFleetMergeTimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CarFleetMergeTimes.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <numeric>
namespace eez::daily {
struct FleetContact {
    std::uint64_t numerator, denominator;
};
// A rear car catching the fleet ahead joins it at the lead speed. Sorted starting positions.
inline std::vector<std::optional<FleetContact>>
car_fleet_merge_times(std::span<const std::int32_t> pos, std::span<const std::uint32_t> speed) {
    using namespace transport_detail;
    check(pos.size() == speed.size());
    int n = size(pos.size());
    for (int i = 1; i < n; ++i)
        check(pos[i - 1] < pos[i]);
    std::vector<std::optional<FleetContact>> ans(n);
    std::vector<int> hull;
    for (int i = n; i--;) {
        while (!hull.empty()) {
            int j = hull.back();
            if (speed[i] > speed[j]) {
                U dx = U(std::int64_t(pos[j]) - pos[i]), dv = U(speed[i]) - speed[j];
                if (!ans[j] || dx * ans[j]->denominator <= dv * ans[j]->numerator) {
                    U g = std::gcd(dx, dv);
                    ans[i] = FleetContact{dx / g, dv / g};
                    break;
                }
            }
            hull.pop_back();
        }
        hull.push_back(i);
    }
    return ans;
}
} // namespace eez::daily

#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SunChargeWalk.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/SunChargeWalk.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct SunChargePlan {
    int reached;
    std::vector<bool> use_battery;
};
inline SunChargePlan sun_charge_walk(std::span<const int> sun, std::uint64_t battery,
                                     std::uint64_t maxcharge) {
    using namespace transport_detail;
    bits(sun);
    size(sun.size());
    U acc = maxcharge;
    SunChargePlan ans{0, {}};
    for (int bright : sun) {
        bool b = false;
        if (bright && battery && acc < maxcharge) {
            b = true;
            --battery;
            ++acc;
        } else if (acc)
            --acc;
        else if (battery) {
            b = true;
            --battery;
        } else
            break;
        ans.use_battery.push_back(b);
        ++ans.reached;
    }
    return ans;
}
} // namespace eez::daily

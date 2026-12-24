#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RaceCarCommands.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/RaceCarCommands.hpp.html
#include "detail/TransportTree.hpp"
#include <string>
#include <bit>
#include <functional>
namespace eez::daily {
// From (0,+1), A advances by speed and doubles it; R stays and resets speed to +/-1 opposite its sign.
inline std::string race_car_commands(int target, int bound = 200000) {
    using namespace transport_detail;
    check(target >= 0 && bound >= 0);
    if (target > bound || target > 2000000)
        throw std::length_error("race car target");
    struct Cell {
        int cost = 0, m = -2;
    };
    std::vector<Cell> dp(target + 1);
    for (int t = 1; t <= target; ++t) {
        int k = std::bit_width(unsigned(t)), full = (1 << k) - 1;
        if (full == t) {
            dp[t] = {k, -2};
            continue;
        }
        dp[t] = {k + 1 + dp[full - t].cost, -1};
        for (int m = 0; m < k - 1; ++m) {
            int rem = t - ((1 << (k - 1)) - (1 << m));
            int cost = k - 1 + 1 + m + 1 + dp[rem].cost;
            if (cost < dp[t].cost)
                dp[t] = {cost, m};
        }
    }
    std::string ans;
    int t = target;
    while (t) {
        int k = std::bit_width(unsigned(t)), m = dp[t].m;
        if (m == -2) {
            ans.append(k, 'A');
            break;
        }
        if (m == -1) {
            ans.append(k, 'A');
            ans += 'R';
            t = (1 << k) - 1 - t;
        } else {
            ans.append(k - 1, 'A');
            ans += 'R';
            ans.append(m, 'A');
            ans += 'R';
            t -= (1 << (k - 1)) - (1 << m);
        }
    }
    return ans;
}
} // namespace eez::daily

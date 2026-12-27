#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BusyRobotCommands.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/BusyRobotCommands.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
// At each request, accept its destination only if stopped. All requests score if crossed before the
// next.
inline std::vector<bool> busy_robot_commands(std::span<const std::uint64_t> time,
                                             std::span<const int> target, int origin = 0) {
    using namespace transport_detail;
    using I = std::int64_t;
    check(time.size() == target.size());
    for (std::size_t i = 1; i < time.size(); ++i)
        check(time[i - 1] < time[i]);
    int from = origin, to = origin;
    U since = 0;
    auto pos = [&](U now) {
        I d = I(to) - from;
        U dt = std::min(now - since, U(d < 0 ? -d : d));
        return I(from) + (d < 0 ? -I(dt) : I(dt));
    };
    std::vector<bool> out;
    for (std::size_t i = 0; i < time.size(); ++i) {
        I prev = pos(time[i]);
        if (prev == to) {
            from = to;
            to = target[i];
            since = time[i];
        }
        I end = i + 1 < time.size() ? pos(time[i + 1]) : to;
        out.push_back(std::min(prev, end) <= target[i] && target[i] <= std::max(prev, end));
    }
    return out;
}
} // namespace eez::daily

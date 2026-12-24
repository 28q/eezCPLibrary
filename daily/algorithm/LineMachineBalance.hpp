#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/LineMachineBalance.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/LineMachineBalance.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// One item per nonempty vertex may be sent to one neighbor per synchronous step.
inline std::optional<std::int64_t> line_machine_balance(std::span<const std::uint32_t> stock) {
    using I = std::int64_t;
    const int n = transport_detail::size(stock.size());
    if (!n)
        return 0;
    I total = 0;
    for (auto x : stock)
        total += x;
    if (total % n)
        return std::nullopt;
    const I mean = total / n;
    I net = 0, steps = 0;
    for (auto x : stock) {
        I surplus = I(x) - mean;
        net += surplus;
        steps = std::max({steps, surplus, net, -net});
    }
    return steps;
}
} // namespace eez::daily

#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/WeightLimitedBridgeQueue.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/WeightLimitedBridgeQueue.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>
namespace eez::daily {
inline std::optional<std::vector<std::uint64_t>>
weight_limited_bridge_queue(std::span<const std::uint32_t> weights, std::uint32_t duration,
                            std::uint64_t load_limit) {
    using namespace transport_detail;
    check(duration > 0);
    std::deque<std::pair<U, std::uint32_t>> on;
    std::vector<U> out;
    U total = 0, enter = 0;
    for (auto w : weights) {
        if (w > load_limit)
            return std::nullopt;
        if (!out.empty())
            enter = add(enter, 1);
        for (;;) {
            while (!on.empty() && on.front().first <= enter) {
                total -= on.front().second;
                on.pop_front();
            }
            if (total <= load_limit - w)
                break;
            enter = on.front().first;
        }
        U end = add(enter, duration);
        on.emplace_back(end, w);
        total += w;
        out.push_back(end);
    }
    return out;
}
} // namespace eez::daily

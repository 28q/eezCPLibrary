#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/TwoMachineFlowShop.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/TwoMachineFlowShop.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct FlowShopJob { std::uint64_t first, second; };

struct TwoMachineFlowShopResult {
    std::uint64_t makespan;
    std::vector<std::size_t> order;
    std::vector<std::uint64_t> first_finish, second_finish; // indexed by original job ID
};

inline TwoMachineFlowShopResult two_machine_flow_shop(std::span<const FlowShopJob> jobs) {
    TwoMachineFlowShopResult ans{0, {}, std::vector<std::uint64_t>(jobs.size()),
                               std::vector<std::uint64_t>(jobs.size())};
    for (std::size_t i = 0; i < jobs.size(); ++i) ans.order.push_back(i);
    std::sort(ans.order.begin(), ans.order.end(), [&](std::size_t i, std::size_t j) {
        const auto a = jobs[i], b = jobs[j];
        const bool early_a = a.first <= a.second, early_b = b.first <= b.second;
        if (early_a != early_b) return early_a;
        const auto x = early_a ? a.first : a.second, y = early_b ? b.first : b.second;
        if (x == y) return i < j;
        return early_a ? x < y : x > y;
    });
    const auto add = [](std::uint64_t x, std::uint64_t y) {
        if (x > std::numeric_limits<std::uint64_t>::max() - y)
            throw std::overflow_error("flow shop makespan");
        return x + y;
    };
    std::uint64_t first = 0, second = 0;
    for (auto i : ans.order) {
        first = add(first, jobs[i].first);
        second = add(std::max(first, second), jobs[i].second);
        ans.first_finish[i] = first;
        ans.second_finish[i] = second;
    }
    ans.makespan = second;
    return ans;
}

} // namespace eez::daily

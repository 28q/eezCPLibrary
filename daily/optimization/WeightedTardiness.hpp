#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/WeightedTardiness.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/WeightedTardiness.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {

struct TardinessJob { std::uint64_t duration, due, weight; };
struct WeightedTardinessResult {
    std::uint64_t cost;
    std::vector<std::size_t> order;
};

inline WeightedTardinessResult weighted_tardiness(std::span<const TardinessJob> jobs) {
    using U = std::uint64_t;
    constexpr auto max = std::numeric_limits<U>::max();
    if (jobs.size() > 20) throw std::length_error("weighted tardiness job count");
    U total = 0;
    for (auto j : jobs) {
        if (j.duration > max-total) throw std::overflow_error("weighted tardiness duration");
        total += j.duration;
    }
    const auto count = std::size_t{1} << jobs.size();
    std::vector<U> time(count);
    std::vector<std::optional<U>> dp(count);
    std::vector<std::uint8_t> last(count);
    dp[0] = 0;
    for (std::size_t s=1;s<count;++s) {
        const auto bit = s & (std::size_t{0}-s);
        time[s] = time[s^bit] + jobs[std::countr_zero(bit)].duration;
        for (auto t=s;t;t&=t-1) {
            const auto i = std::countr_zero(t);
            const auto prev = s ^ (std::size_t{1} << i);
            if (!dp[prev]) continue;
            const auto j = jobs[i];
            const auto late = time[s] > j.due ? time[s]-j.due : 0;
            if (j.weight && late > (max-*dp[prev])/j.weight) continue;
            const auto cost = *dp[prev] + late*j.weight;
            if (!dp[s] || cost < *dp[s]) {
                dp[s] = cost;
                last[s] = static_cast<std::uint8_t>(i);
            }
        }
    }
    if (!dp.back()) throw std::overflow_error("weighted tardiness cost");
    WeightedTardinessResult result{*dp.back(),{}};
    for (auto s=count-1;s;) {
        const auto i = last[s];
        result.order.push_back(i);
        s ^= std::size_t{1} << i;
    }
    std::reverse(result.order.begin(),result.order.end());
    return result;
}
} // namespace eez::daily

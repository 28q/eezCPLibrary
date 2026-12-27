#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RecurringToyPlaytime.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RecurringToyPlaytime.hpp.html
#include <cstddef>
#include <cstdint>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>

namespace eez::daily {
struct RecurringToyPlan {
    std::size_t removed;
    std::optional<std::uint64_t> duration;
};
inline RecurringToyPlan
recurring_toy_playtime(std::span<const std::pair<std::uint32_t, std::uint32_t>> toys) {
    using U = std::uint64_t;
    if (toys.empty() || toys.size() > 1000000)
        throw std::invalid_argument("nonempty bounded toy list");
    U sum = 0;
    for (auto x : toys) {
        if (!x.first)
            throw std::invalid_argument("positive play time");
        sum += x.first;
    }
    U repeat = 0;
    std::size_t removed = 0;
    RecurringToyPlan best{0, sum};
    std::priority_queue<std::pair<U, std::uint32_t>> h;
    for (auto [e, r] : toys) {
        h.emplace(U(e) + r, e);
        repeat += e;
        while (!h.empty() && h.top().first > sum) {
            U t = h.top().second;
            h.pop();
            sum -= t;
            repeat -= t;
            ++removed;
        }
        U total = sum + repeat;
        if (total > *best.duration)
            best = {removed, total};
    }
    if (!h.empty())
        return {removed, std::nullopt};
    return best;
}
} // namespace eez::daily

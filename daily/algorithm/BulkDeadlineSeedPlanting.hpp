#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/BulkDeadlineSeedPlanting.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/BulkDeadlineSeedPlanting.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct SeasonalSeedStock {
    std::uint32_t quantity, growth, value;
};
struct SeedPlantingPlan {
    std::uint64_t revenue;
    std::vector<std::uint32_t> planted;
};
inline SeedPlantingPlan bulk_deadline_seed_planting(std::uint32_t days, std::uint32_t slots,
                                                    std::span<const SeasonalSeedStock> seed) {
    using U = std::uint64_t;
    using P = std::pair<std::uint32_t, std::size_t>;
    std::vector<P> events;
    for (std::size_t i = 0; i < seed.size(); ++i)
        if (seed[i].growth < days && seed[i].quantity && seed[i].value)
            events.emplace_back(days - seed[i].growth, i);
    std::sort(events.rbegin(), events.rend());
    std::priority_queue<P> h;
    SeedPlantingPlan z{0, std::vector<std::uint32_t>(seed.size())};
    for (std::size_t i = 0; i < events.size();) {
        auto end = events[i].first;
        do {
            auto j = events[i++].second;
            h.emplace(seed[j].value, j);
        } while (i < events.size() && events[i].first == end);
        U room = U(end - (i < events.size() ? events[i].first : 0)) * slots;
        while (room && !h.empty()) {
            auto [value, j] = h.top();
            U take = std::min<U>(room, seed[j].quantity - z.planted[j]), gain = take * value;
            if (gain > std::numeric_limits<U>::max() - z.revenue)
                throw std::overflow_error("seed revenue");
            z.revenue += gain;
            room -= take;
            z.planted[j] += static_cast<std::uint32_t>(take);
            if (z.planted[j] == seed[j].quantity)
                h.pop();
        }
    }
    return z;
}
} // namespace eez::daily

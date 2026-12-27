#pragma once // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CompleteTaskBonusBudget.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CompleteTaskBonusBudget.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
inline std::uint64_t complete_task_bonus_budget(unsigned n, std::span<const std::uint32_t> times,
                                                std::uint64_t budget, std::uint32_t bonus = 1) {
    using U = std::uint64_t;
    if (n > 10000 || times.empty() || times.size() > 1000)
        throw std::out_of_range("task dimensions");
    std::vector<unsigned> t(times.begin(), times.end());
    std::sort(t.begin(), t.end());
    if (!t.front())
        throw std::invalid_argument("positive duration");
    U sum = std::accumulate(t.begin(), t.end(), U{}), best = 0;
    for (unsigned f = 0; f <= n && U(f) * sum <= budget; ++f) {
        U left = budget - U(f) * sum, score = U(f) * (t.size() + U(bonus));
        for (std::size_t i = 0; i + 1 < t.size(); ++i) {
            auto count = std::min<U>(n - f, left / t[i]);
            score += count;
            left -= count * t[i];
        }
        best = std::max(best, score);
    }
    return best;
}
} // namespace eez::daily

#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CircularBarnEnergy.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CircularBarnEnergy.hpp.html
#include "detail/TransportTree.hpp"
#include <deque>
#include <optional>
namespace eez::daily {
struct CircularBarnPlan {
    struct Load {
        int from, to;
        std::uint32_t count;
    };
    std::uint64_t energy = 0;
    std::vector<Load> assignments;
};
// Clockwise-only assignment; moving one individually charged token d stops costs d squared.
inline std::optional<CircularBarnPlan> circular_barn_energy(std::span<const std::uint32_t> p,
                                                            std::span<const std::uint32_t> q) {
    using namespace transport_detail;
    using I = std::int64_t;
    check(p.size() == q.size());
    int n = size(p.size());
    I balance = 0, low = 0;
    int cut = 0;
    for (int i = 0; i < n; ++i) {
        balance += I(p[i]) - q[i];
        if (balance < low) {
            low = balance;
            cut = i + 1;
        }
    }
    if (balance != 0)
        return std::nullopt;
    if (cut == n)
        cut = 0;
    CircularBarnPlan ans;
    std::deque<std::pair<int, std::uint32_t>> fifo;
    for (int k = 0, i = cut; k < n; ++k, i = i + 1 == n ? 0 : i + 1) {
        if (p[i])
            fifo.emplace_back(i, p[i]);
        auto need = q[i];
        while (need) {
            auto &[j, left] = fifo.front();
            auto x = std::min(left, need);
            U d = i >= j ? i - j : U(n) - j + i, cost = d * d;
            if (cost && x > (std::numeric_limits<U>::max() - ans.energy) / cost)
                throw std::overflow_error("barn energy");
            ans.energy += U(x) * cost;
            ans.assignments.push_back({j, i, x});
            left -= x;
            need -= x;
            if (!left)
                fifo.pop_front();
        }
    }
    return ans;
}
} // namespace eez::daily

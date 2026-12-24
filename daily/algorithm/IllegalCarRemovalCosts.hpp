#pragma once // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/IllegalCarRemovalCosts.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/IllegalCarRemovalCosts.hpp.html
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <vector>

namespace eez::daily {
struct IllegalRemovalPlan {
    std::int64_t cost;
    std::size_t prefix, suffix;
    std::vector<std::size_t> inside;
};
// Remove a first / last item at fixed prices or any marked interior item at its price.
inline std::optional<IllegalRemovalPlan> illegal_car_removal_costs(std::span<const int> marked,
                                                                   int front, int back,
                                                                   std::span<const int> inner) {
    if (front < 0 || back < 0 || marked.size() != inner.size())
        return std::nullopt;
    if (marked.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("car length");
    const int n = int(marked.size());
    std::int64_t sum = 0, best_left = 0, left_total = 0, right_total = 0;
    for (int i = 0; i < n; ++i) {
        if ((marked[i] != 0 && marked[i] != 1) || inner[i] < 0)
            return std::nullopt;
        right_total += marked[i] ? std::min(back, inner[i]) : back;
    }
    std::int64_t answer = right_total;
    int l = 0, win_l = 0, win_r = 0;
    for (int r = 1; r <= n; ++r) {
        const int m = marked[r - 1];
        sum += m ? inner[r - 1] : 0;
        left_total += m ? std::min(front, inner[r - 1]) : front;
        right_total -= m ? std::min(back, inner[r - 1]) : back;
        const auto term = left_total - sum;
        if (term < best_left) {
            best_left = term;
            l = r;
        }
        const auto c = best_left + sum + right_total;
        if (c < answer) {
            answer = c;
            win_l = l;
            win_r = r;
        }
    }
    IllegalRemovalPlan out{answer, std::size_t(win_l), std::size_t(n - win_r), {}};
    // First remove every ID in inside at its individual price, then trim all
    // surviving items of the original prefix/suffix spans from those ends.
    for (int i = 0; i < n; ++i)
        if (marked[i]) {
            if ((i < win_l && inner[i] < front) || (i >= win_r && inner[i] < back) ||
                (win_l <= i && i < win_r))
                out.inside.push_back(std::size_t(i));
        }
    return out;
}
} // namespace eez::daily

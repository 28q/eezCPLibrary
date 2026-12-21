#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/ParallelBinarySearch.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/ParallelBinarySearch.hpp.html
#include <algorithm>
#include <limits>
#include <numeric>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Prefix t has exactly t applied updates; first true is in [0, updates], or updates+1.
template<class Reset, class Apply, class Pred>
std::vector<int> parallel_binary_search(int updates, int queries, Reset reset, Apply apply, Pred pred) {
    if (updates < 0 || updates == std::numeric_limits<int>::max() || queries < 0)
        throw std::invalid_argument("parallel binary search dimensions");
    std::vector<int> lo(queries, -1), hi(queries, updates + 1);
    std::vector<std::pair<int, int>> order;
    order.reserve(queries);
    for (;;) {
        order.clear();
        for (int q = 0; q < queries; ++q) {
            if (lo[q] + 1 >= hi[q]) continue;
            const int t = std::midpoint(lo[q], hi[q]);
            order.emplace_back(t, q);
        }
        if (order.empty()) return hi;
        std::sort(order.begin(), order.end());
        reset();
        int done = 0;
        for (auto [t, q] : order) {
            while (done < t) apply(done++);
            (pred(q) ? hi[q] : lo[q]) = t;
        }
    }
}
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/dp/DivideConquerDP.hpp
// https://28q.github.io/eezCPLibrary/daily/dp/DivideConquerDP.hpp.html
#include <cstddef>
#include <stdexcept>
#include <vector>

namespace eez::daily {

// Returns the leftmost minimum column of each row.
// The leftmost minima must be nondecreasing in row order.
template<class Value>
std::vector<int> monotone_row_minima(int rows, int cols, Value value) {
    if (rows < 0 || cols < 0 || (rows && !cols))
        throw std::invalid_argument("monotone row minima dimensions");
    std::vector<int> opt(rows);
    const auto visit = [&](auto&& self, int top, int bottom, int lo, int hi) -> void {
        if (top == bottom) return;
        const int mid = top + (bottom - top) / 2;
        int best = lo;
        auto cost = value(mid, lo);
        for (int k = lo + 1; k < hi; ++k) {
            auto candidate = value(mid, k);
            if (candidate < cost) {
                cost = candidate;
                best = k;
            }
        }
        opt[mid] = best;
        self(self, top, mid, lo, best + 1);
        self(self, mid + 1, bottom, best, hi);
    };
    visit(visit, 0, rows, 0, cols);
    return opt;
}
} // namespace eez::daily

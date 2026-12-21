#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MoOrder.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MoOrder.hpp.html
#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <numeric>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

inline std::vector<std::size_t> mo_order(int n, std::span<const std::pair<int,int>> ranges) {
    assert(n >= 0);
    std::vector<std::size_t> order(ranges.size());
    if (order.empty()) return order;
    for (auto [l, r] : ranges) {
        assert(0 <= l && l <= r && r <= n);
        (void)l; (void)r;
    }
    std::iota(order.begin(), order.end(), std::size_t{0});
    const int width = std::max(1, int(n / std::sqrt(static_cast<long double>(ranges.size()))));
    std::sort(order.begin(), order.end(), [&](auto a, auto b) {
        const auto [l, r] = ranges[a];
        const auto [x, y] = ranges[b];
        const int block = l / width;
        if (block != x / width) return block < x / width;
        return block % 2 ? r > y : r < y;
    });
    return order;
}

template<class State>
void run_mo(int n, std::span<const std::pair<int,int>> ranges, State& state) {
    int l = 0, r = 0;
    for (auto i : mo_order(n, ranges)) {
        const auto [ql, qr] = ranges[i];
        while (l > ql) state.add_left(--l);
        while (r < qr) state.add_right(r++);
        while (l < ql) state.remove_left(l++);
        while (r > qr) state.remove_right(--r);
        state.answer(i);
    }
    while (l < r) state.remove_left(l++);
}

} // namespace eez::daily

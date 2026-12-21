#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RollbackMo.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/RollbackMo.hpp.html

#include <algorithm>
#include <cassert>
#include <cmath>
#include <cstddef>
#include <span>

#include <utility>
#include <vector>

namespace eez::daily {

// State starts empty. answer(id) records the answer without changing the
// represented sequence; those outputs must survive rollback.
template<class State>
void rollback_mo(int n, std::span<const std::pair<int,int>> ranges, State& state) {
    assert(n >= 0);
    if (ranges.empty()) return;
    const int width = std::max(1, int(n / std::sqrt(ranges.size())));
    struct Query { int l, r, block; std::size_t id; };
    std::vector<Query> pending;
    pending.reserve(ranges.size());
    const auto empty = state.snapshot();
    for (std::size_t id = 0; id < ranges.size(); ++id) {
        const auto [l, r] = ranges[id];
        assert(0 <= l && l <= r && r <= n);
        if (l == r || l / width == (r-1) / width) {
            for (int i = l; i < r; ++i) state.add_right(i);
            state.answer(id);
            state.rollback(empty);
        } else {
            pending.push_back({l, r, l / width, id});
        }
    }
    std::sort(pending.begin(), pending.end(), [](const Query& a, const Query& b) {
        if (a.block != b.block) return a.block < b.block;
        if (a.r != b.r) return a.r < b.r;
        return a.id < b.id;
    });
    int block = -1, boundary = 0, right = 0;
    for (const auto& q : pending) {
        if (q.block != block) {
            state.rollback(empty);
            block = q.block;
            // A crossing query guarantees that boundary <= n.
            boundary = right = (block + 1) * width;
        }
        while (right < q.r) state.add_right(right++);
        const auto suffix = state.snapshot();
        for (int i = boundary; i > q.l;) state.add_left(--i);
        state.answer(q.id);
        state.rollback(suffix);
    }
    state.rollback(empty);
}

} // namespace eez::daily

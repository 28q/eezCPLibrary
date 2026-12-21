#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineLifetimes.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineLifetimes.hpp.html

#include <cassert>
#include <cstddef>
#include <span>
#include <vector>

namespace eez::daily {

struct Lifetime { int begin, end, id; };

// At each time t, calls answer(t) with all begin <= t < end events applied
// to the initial state. Overlapping occurrences of the same ID apply twice.
// Application order is unspecified; answers must be independent of it.
// State supplies snapshot(), apply(id), rollback(token), answer(t).
// Outputs written by answer() must survive rollback.
template<class State>
void run_lifetimes(int times, std::span<const Lifetime> events, State& state) {
    assert(times >= 0);
    std::size_t size = 1;
    while (size < std::size_t(times)) size *= 2;
    if (times == 0) return;
    std::vector<std::vector<int>> buckets(2 * size);
    for (auto [begin, end, id] : events) {
        assert(0 <= begin && begin <= end && end <= times);
        auto l = size + begin, r = size + end;
        for (; l < r; l /= 2, r /= 2) {
            if (l % 2) buckets[l++].push_back(id);
            if (r % 2) buckets[--r].push_back(id);
        }
    }
    auto visit = [&](auto&& self, std::size_t i, std::size_t l, std::size_t r) -> void {
        if (l >= std::size_t(times)) return;
        const auto saved = state.snapshot();
        for (int id : buckets[i]) state.apply(id);
        if (r-l == 1) state.answer(int(l));
        else {
            auto m = l+(r-l)/2;
            self(self, 2*i, l, m);
            self(self, 2*i+1, m, r);
        }
        state.rollback(saved);
    };
    visit(visit, 1, 0, size);
}

} // namespace eez::daily

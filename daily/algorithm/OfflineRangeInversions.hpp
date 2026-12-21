#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/OfflineRangeInversions.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/OfflineRangeInversions.hpp.html
#include "MoOrder.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <climits>
#include <functional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Compare = std::less<>>
std::vector<long long> offline_range_inversions(
    std::span<const T> a, std::span<const std::pair<int, int>> queries, Compare less = {}) {
    if (a.size() > INT_MAX || queries.size() > INT_MAX) throw std::length_error("offline inversions");
    const int n = static_cast<int>(a.size());
    for (auto [l, r] : queries)
        if (l < 0 || l > r || r > n) throw std::out_of_range("offline inversions query");
    if (queries.empty()) return {};
    std::vector<T> keys(a.begin(), a.end());
    std::sort(keys.begin(), keys.end(), less);
    keys.erase(std::unique(keys.begin(), keys.end(), [&](const T& x, const T& y) {
        return !less(x, y) && !less(y, x);
    }), keys.end());
    std::vector<std::size_t> ranks;
    for (const auto& x : a) ranks.push_back(static_cast<std::size_t>(
        std::lower_bound(keys.begin(), keys.end(), x, less) - keys.begin()));
    struct State {
        const std::vector<std::size_t>& rank;
        FenwickTree<int> freq;
        std::vector<long long> ans;
        long long inversions = 0;
        int width = 0;
        void add_left(int i) { inversions += freq.prefix_sum(rank[i]); freq.add(rank[i], 1); ++width; }
        void add_right(int i) { inversions += width - freq.prefix_sum(rank[i] + 1); freq.add(rank[i], 1); ++width; }
        void remove_left(int i) { inversions -= freq.prefix_sum(rank[i]); freq.add(rank[i], -1); --width; }
        void remove_right(int i) { inversions -= width - freq.prefix_sum(rank[i] + 1); freq.add(rank[i], -1); --width; }
        void answer(std::size_t i) { ans[i] = inversions; }
    } state{ranks, FenwickTree<int>(keys.size()), std::vector<long long>(queries.size())};
    run_mo(n, queries, state);
    return std::move(state.ans);
}

} // namespace eez::daily

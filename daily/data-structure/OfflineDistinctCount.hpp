#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/data-structure/OfflineDistinctCount.hpp
// https://28q.github.io/eezCPLibrary/daily/data-structure/OfflineDistinctCount.hpp.html
#include "FenwickTree.hpp"
#include <cassert>
#include <cstddef>
#include <functional>
#include <map>
#include <utility>
#include <vector>

namespace eez::daily {

template<class T, class Compare = std::less<T>>
std::vector<std::size_t> offline_distinct_count(
    const std::vector<T>& a,
    const std::vector<std::pair<std::size_t, std::size_t>>& queries,
    Compare compare = Compare{}) {
    const auto n = a.size();
    const auto end = queries.size();
    std::vector<std::size_t> head(n + 1, end), next(end);
    for (std::size_t i = 0; i < queries.size(); ++i) {
        const auto [l, r] = queries[i];
        assert(l <= r && r <= n);
        next[i] = head[r];
        head[r] = i;
    }

    FenwickTree<std::size_t> latest(n);
    std::map<T, std::size_t, Compare> pos(std::move(compare));
    std::vector<std::size_t> answer(queries.size());
    for (std::size_t i = 0; i < n; ++i) {
        auto [it, fresh] = pos.try_emplace(a[i], i);
        if (!fresh) {
            latest.set(it->second, 0);
            it->second = i;
        }
        latest.add(i, 1);
        for (auto id = head[i + 1]; id != end; id = next[id])
            answer[id] = latest.sum(queries[id].first, i + 1);
    }
    return answer; // Queries ending at zero are empty and initialized to zero.
}

} // namespace eez::daily

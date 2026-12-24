#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/RiverStoneRemovals.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/RiverStoneRemovals.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct RiverRemovalPlan {
    int min_gap;
    std::vector<int> removed;
};
inline RiverRemovalPlan river_stone_removals(int length, std::span<const int> stones, int budget) {
    using namespace transport_detail;
    check(length > 0 && budget >= 0);
    int n = size(stones.size());
    std::vector<std::pair<int, int>> v;
    for (int i = 0; i < n; ++i) {
        check(0 < stones[i] && stones[i] < length);
        v.emplace_back(stones[i], i);
    }
    std::sort(v.begin(), v.end());
    for (int i = 1; i < n; ++i)
        check(v[i - 1].first != v[i].first);
    auto run = [&](int gap, std::vector<int> *out) {
        int used = 0, last = 0, id = -1;
        for (auto [x, i] : v)
            if (x - last < gap) {
                ++used;
                if (out)
                    out->push_back(i);
            } else {
                last = x;
                id = i;
            }
        if (length - last < gap) {
            ++used;
            if (out)
                out->push_back(id);
        }
        return used <= budget;
    };
    std::int64_t lo = 0, hi = std::int64_t(length) + 1;
    while (hi - lo > 1) {
        int mid = int((lo + hi) / 2);
        if (run(mid, nullptr))
            lo = mid;
        else
            hi = mid;
    }
    std::vector<int> ans;
    run(int(lo), &ans);
    return {int(lo), std::move(ans)};
}
} // namespace eez::daily

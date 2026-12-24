#pragma once // eez CP Library:
             // https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/MomentumFrogRoute.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/MomentumFrogRoute.hpp.html
#include "detail/TransportTree.hpp"
#include <map>
#include <optional>
namespace eez::daily {
// First jump is 1; each next jump is previous distance + (-1,0,1) and remains positive.
inline std::optional<std::vector<int>> momentum_frog_route(std::span<const std::int32_t> stones) {
    using namespace transport_detail;
    int n = size(stones.size());
    check(n > 0 && stones[0] == 0);
    std::map<std::int64_t, int> index;
    for (int i = 0; i < n; ++i) {
        check(i == 0 || stones[i - 1] < stones[i]);
        index.emplace(stones[i], i);
    }
    if (n == 1)
        return std::vector<int>{0};
    struct State {
        int pos, step, prev;
    };
    std::vector<State> queue{{0, 0, -1}};
    std::vector<std::map<int, int>> seen(n);
    for (std::size_t i = 0; i < queue.size(); ++i) {
        auto s = queue[i];
        if (s.pos == n - 1) {
            std::vector<int> ans;
            for (int j = size(i); j != -1; j = queue[j].prev)
                ans.push_back(queue[j].pos);
            std::reverse(ans.begin(), ans.end());
            return ans;
        }
        for (int delta = -1; delta <= 1; ++delta) {
            auto k = std::int64_t(s.step) + delta;
            if (k <= 0)
                continue;
            auto it = index.find(std::int64_t(stones[s.pos]) + k);
            if (it == index.end())
                continue;
            if (seen[it->second].emplace(static_cast<int>(k), 0).second)
                queue.push_back({it->second, static_cast<int>(k), size(i)});
        }
    }
    return std::nullopt;
}
} // namespace eez::daily

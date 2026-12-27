#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeGateRace.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeGateRace.hpp.html
#include "detail/TransportTree.hpp"
namespace eez::daily {
struct TreeGateReward {
    std::int64_t reward_twice;
    std::vector<int> path;
};
inline TreeGateReward tree_gate_race(std::span<const int> parent, std::span<const int> reward,
                                     int rival) {
    using namespace transport_detail;
    Tree t(parent);
    check(reward.size() == parent.size() && rival >= 0 && rival < t.n);
    std::vector<int> when(t.n, -1);
    int tm = 0;
    for (int u = rival; u >= 0; u = parent[u])
        when[u] = tm++;
    std::vector<std::int64_t> sum(t.n);
    int best = -1;
    for (int u : t.order) {
        int d = t.depth[u];
        std::int64_t gain = when[u] < 0 || d < when[u] ? 2 * std::int64_t(reward[u])
                            : d == when[u]             ? reward[u]
                                                       : 0;
        sum[u] = (u == t.root ? 0 : sum[parent[u]]) + gain;
        if (t.child[u].empty() && (best < 0 || sum[u] > sum[best]))
            best = u;
    }
    TreeGateReward ans{sum[best], {}};
    for (int u = best; u >= 0; u = parent[u])
        ans.path.push_back(u);
    std::reverse(ans.path.begin(), ans.path.end());
    return ans;
}
} // namespace eez::daily

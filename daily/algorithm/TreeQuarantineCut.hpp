#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuarantineCut.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuarantineCut.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
struct QuarantineCut {
    std::uint64_t cost;
    std::vector<int> detached;
};
inline std::optional<QuarantineCut> tree_quarantine_cut(std::span<const int> parent,
                                                        std::span<const std::uint32_t> edge,
                                                        std::span<const int> infected) {
    using namespace transport_detail;
    Tree t(parent);
    check(parent.size() == edge.size() && parent.size() == infected.size());
    bits(infected);
    if (infected[t.root])
        return std::nullopt;
    std::vector<U> dp(t.n);
    std::vector<bool> cut(t.n);
    for (auto it = t.order.rbegin(); it != t.order.rend(); ++it) {
        int v = *it;
        if (v != t.root && (infected[v] || dp[v] > edge[v])) {
            cut[v] = true;
            dp[v] = edge[v];
        }
        if (v != t.root)
            dp[parent[v]] += dp[v];
    }
    QuarantineCut ans{dp[t.root], {}};
    std::vector<int> q{t.root};
    for (std::size_t i = 0; i < q.size(); ++i)
        for (int u : t.child[q[i]]) {
            if (cut[u])
                ans.detached.push_back(u);
            else
                q.push_back(u);
        }
    return ans;
}
} // namespace eez::daily

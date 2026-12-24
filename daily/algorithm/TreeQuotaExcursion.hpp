#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/TreeQuotaExcursion.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/TreeQuotaExcursion.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
namespace eez::daily {
// Return to the supplied root after actually visiting at least quota marked vertices.
inline std::optional<std::uint64_t> tree_quota_excursion(std::span<const int> parent,
                                                         std::span<const std::uint32_t> edge,
                                                         std::span<const int> mark, int quota,
                                                         std::size_t budget = 20000000) {
    using namespace transport_detail;
    check(parent.size() == edge.size() && edge.size() == mark.size() && quota >= 0);
    bits(mark);
    Tree t(parent);
    if (std::count(mark.begin(), mark.end(), 1) < quota)
        return std::nullopt;
    if (quota == 0)
        return U(0);
    if (std::size_t(t.n) > budget / (std::size_t(quota) + 1))
        throw std::length_error("tree quota budget");
    constexpr U inf = ~U(0);
    std::vector<std::vector<U>> dp(t.n);
    for (auto it = t.order.rbegin(); it != t.order.rend(); ++it) {
        int v = *it;
        auto &cur = dp[v];
        cur = {0};
        if (mark[v])
            cur.push_back(0);
        for (int u : t.child[v]) {
            auto &sub = dp[u];
            std::size_t k = std::min(std::size_t(quota), cur.size() - 1 + sub.size() - 1);
            auto next = cur;
            next.resize(k + 1, inf);
            for (std::size_t i = 0; i < cur.size(); ++i)
                if (cur[i] != inf)
                    for (std::size_t j = 1; j < sub.size(); ++j)
                        if (sub[j] != inf) {
                            auto &x = next[std::min(k, i + j)];
                            x = std::min(x, cur[i] + sub[j] + 2 * U(edge[u]));
                        }
            cur.swap(next);
            std::vector<U>().swap(sub);
        }
    }
    return dp[t.root][quota];
}
} // namespace eez::daily

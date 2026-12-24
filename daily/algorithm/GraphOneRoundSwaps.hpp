#pragma once
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/GraphOneRoundSwaps.hpp |
// https://28q.github.io/eezCPLibrary/daily/algorithm/GraphOneRoundSwaps.hpp.html
#include "detail/TransportTree.hpp"
#include "../graph/BipartiteMatching.hpp"
#include <optional>
namespace eez::daily {
inline std::optional<std::vector<int>>
graph_one_round_swaps(std::span<const int> p, std::span<const int> q,
                      std::span<const std::pair<int, int>> edges) {
    using namespace transport_detail;
    check(p.size() == q.size());
    int n = size(p.size());
    int m = size(edges.size());
    std::vector<int> idx(n, -1);
    int l = 0, r = 0;
    for (int i = 0; i < n; ++i)
        if (p[i] != q[i])
            idx[i] = p[i] < q[i] ? l++ : r++;
    std::vector<std::pair<int, int>> e;
    std::vector<int> eid;
    for (int i = 0; i < m; ++i) {
        auto [a, b] = edges[i];
        check(a >= 0 && a < n && b >= 0 && b < n);
        if (p[a] == q[a] || p[a] != q[b] || q[a] != p[b])
            continue;
        if (p[a] > q[a])
            std::swap(a, b);
        e.emplace_back(idx[a], idx[b]);
        eid.push_back(i);
    }
    if (l != r)
        return std::nullopt;
    auto match = bipartite_matching(l, r, e);
    if (int(match.edge_ids.size()) != l)
        return std::nullopt;
    for (auto &id : match.edge_ids)
        id = eid[id];
    return match.edge_ids;
}
} // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/PosetChainDecomposition.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/PosetChainDecomposition.hpp.html
#include "BipartiteMatching.hpp"
#include "DAGReachability.hpp"
#include <cstddef>
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

struct PosetChains {
    std::vector<std::vector<int>> chains;
    std::vector<int> maximum_antichain;
};

// A chain only requires comparability; missing direct arcs are allowed.
inline PosetChains decompose_reachability_poset(
    int n,std::span<const std::pair<int,int>> edges) {
    const DAGReachability reach(n,edges);
    std::vector<std::pair<int,int>> strict;
    for (int u=0;u<n;++u) for (int v=0;v<n;++v)
        if (u!=v && reach.reachable(u,v)) strict.emplace_back(u,v);
    const auto match=bipartite_matching(n,n,strict);
    std::vector<bool> covered(n);
    for (int u:match.left_cover) covered[u]=true;
    for (int u:match.right_cover) covered[u]=true;
    PosetChains out;
    for (int u=0;u<n;++u) {
        if (!covered[u]) out.maximum_antichain.push_back(u);
        if (match.right_edge[u]!=-1) continue;
        auto& chain=out.chains.emplace_back();
        for (int v=u;v!=-1;) {
            chain.push_back(v);
            const auto e=match.left_edge[v];
            v=e==-1 ? -1 : strict[e].second;
        }
    }
    return out;
}
}  // namespace eez::daily

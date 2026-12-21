#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/optimization/BottleneckAssignment.hpp
// https://28q.github.io/eezCPLibrary/daily/optimization/BottleneckAssignment.hpp.html
#include "../graph/BipartiteMatching.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct BottleneckAssignmentEdge { int row,column;std::int64_t cost; };
struct BottleneckAssignmentResult {
    std::optional<std::int64_t> maximum_cost;
    std::vector<std::size_t> edge;
};

inline std::optional<BottleneckAssignmentResult> bottleneck_assignment(
    int rows,int cols,std::span<const BottleneckAssignmentEdge> edges) {
    if (rows<0 || cols<0) throw std::invalid_argument("negative bottleneck assignment size");
    if (rows==std::numeric_limits<int>::max() ||
        edges.size()>std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("bottleneck assignment is too large");
    std::vector<std::int64_t> costs;
    for (auto e:edges) {
        if (e.row<0 || e.row>=rows || e.column<0 || e.column>=cols)
            throw std::out_of_range("bottleneck assignment endpoint");
        costs.push_back(e.cost);
    }
    if (!rows) return BottleneckAssignmentResult{};
    if (rows>cols || costs.empty()) return std::nullopt;
    std::sort(costs.begin(),costs.end());
    costs.erase(std::unique(costs.begin(),costs.end()),costs.end());
    const auto try_cost=[&](std::int64_t cost, bool want_witness) -> std::optional<BottleneckAssignmentResult> {
        std::vector<std::pair<int,int>> allowed;
        std::vector<std::size_t> from;
        for (std::size_t i=0;i<edges.size();++i) if (edges[i].cost<=cost) {
            allowed.emplace_back(edges[i].row,edges[i].column);
            if (want_witness) from.push_back(i);
        }
        auto match=bipartite_matching(rows,cols,allowed);
        if (match.edge_ids.size()!=std::size_t(rows)) return std::nullopt;
        BottleneckAssignmentResult result{cost,{}};
        if (want_witness) for (auto i:match.left_edge) result.edge.push_back(from[i]);
        return result;
    };
    std::size_t lo=0,hi=costs.size();
    while (lo<hi) {
        const auto m=lo+(hi-lo)/2;
        if (try_cost(costs[m],false)) hi=m;
        else lo=m+1;
    }
    return lo==costs.size()?std::nullopt:try_cost(costs[lo],true);
}

} // namespace eez::daily

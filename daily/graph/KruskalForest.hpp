#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/KruskalForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/KruskalForest.hpp.html
#include <algorithm>
#include <cstdint>
#include <functional>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <vector>
#include "../data-structure/UnionFind.hpp"

namespace eez::daily {

struct KruskalEdge { int u, v; std::int64_t weight; };
struct KruskalForest { int components; std::vector<int> edge_ids; };

// Equal-weight edges are considered in input order. Sum only if needed, in
// a type appropriate for the caller's constraints.
template<class Compare = std::less<>>
KruskalForest kruskal_forest(int n, std::span<const KruskalEdge> edges, Compare before = {}) {
    if (n < 0) throw std::invalid_argument("negative graph size");
    if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many graph edges");
    for (const auto& e : edges)
        if (e.u < 0 || e.v < 0 || e.u >= n || e.v >= n) throw std::out_of_range("graph endpoint");
    std::vector<int> ids(edges.size());
    std::iota(ids.begin(), ids.end(), 0);
    std::sort(ids.begin(), ids.end(), [&](int a, int b) {
        if (before(edges[a].weight, edges[b].weight)) return true;
        if (before(edges[b].weight, edges[a].weight)) return false;
        return a < b;
    });
    ::UnionFind uf(n);
    KruskalForest ans{n, {}};
    for (int i : ids) if (uf.merge(edges[i].u, edges[i].v)) {
        ans.edge_ids.push_back(i); --ans.components;
    }
    return ans;
}

} // namespace eez::daily

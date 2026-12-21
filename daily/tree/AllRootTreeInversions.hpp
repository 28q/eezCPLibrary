#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/AllRootTreeInversions.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/AllRootTreeInversions.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "../data-structure/FenwickTree.hpp"
#include <algorithm>
#include <cstddef>
#include <functional>
#include <limits>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Count distinct ancestor-descendant pairs, strict by default.
template<class T,class Less = std::less<T>>
std::vector<long long> all_root_tree_inversions(
    const std::vector<T>& keys,std::span<const std::pair<int,int>> edges,
    bool weak = false,Less less = {}) {
    using Id = std::size_t;
    if (keys.size() > static_cast<Id>(std::numeric_limits<int>::max()))
        throw std::length_error("tree inversion size");
    const int n = static_cast<int>(keys.size());
    const HeavyLightDecomposition tree(n,edges);
    if (!n) return {};
    std::vector<int> vertices(n);
    std::iota(vertices.begin(),vertices.end(),0);
    auto before = [&](int u,int v) { return less(keys[u],keys[v]); };
    std::sort(vertices.begin(),vertices.end(),before);

    struct Query { int at,threshold; bool lost; };
    std::vector<Query> queries;
    if (keys.size() > queries.max_size()/2) throw std::length_error("tree inversion requests");
    queries.reserve(2*keys.size());
    for (int v = 0; v < n; ++v) {
        queries.push_back({v,v,false});
        if (tree.parent(v) >= 0) queries.push_back({v,tree.parent(v),true});
    }
    std::sort(queries.begin(),queries.end(),[&](Query a,Query b) { return before(a.threshold,b.threshold); });
    FenwickTree<int> bit(keys.size());
    std::vector<int> lose(n),gain(n);
    int inserted = 0;
    long long first = 0;
    for (auto [v,threshold,lost] : queries) {
        while (inserted < n && (weak ? !before(threshold,vertices[inserted]) : before(vertices[inserted],threshold))) {
            bit.add(tree.position(vertices[inserted++]),1);
        }
        const auto [l,r] = tree.subtree(v);
        const int sub = bit.sum(l,r);
        if (lost) lose[v] = sub;
        else {
            first += sub-static_cast<int>(weak); // The root itself is not a descendant pair.
            gain[v] = inserted-sub;
        }
    }
    std::vector<long long> result(n);
    result[0] = first;
    for (int i = 1; i < n; ++i) {
        const int v = tree.vertex_at(i);
        // Rerooting across its incident edge only changes pairs whose
        // ancestor is the old root (lost) or the new root (gained).
        result[v] = result[tree.parent(v)]-lose[v]+gain[v];
    }
    return result;
}

} // namespace eez::daily

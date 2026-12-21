#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/SplitGraphEditing.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/SplitGraphEditing.hpp.html
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct SplitGraphEditing {
    std::vector<int> clique;
    std::vector<int> independent;
    long long add = 0, remove = 0;
    long long edit_count() const { return add + remove; }
    bool is_split() const { return edit_count() == 0; }
};

// Loops are ignored and repeated edges are treated as a single simple edge.
inline SplitGraphEditing minimum_split_graph_editing(
    int n, std::span<const std::pair<int,int>> edges) {
    if (n < 0) throw std::invalid_argument("negative split graph size");
    std::vector<std::vector<int>> rows(n);
    for (auto [u,v] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("split graph endpoint");
        if (u > v) std::swap(u,v);
        if (u != v) rows[u].push_back(v);
    }
    std::vector<int> seen(n,-1), degree(n);
    for (int u = 0; u < n; ++u) {
        std::size_t unique = 0;
        for (int v : rows[u]) if (seen[v] != u) {
            seen[v] = u;
            rows[u][unique++] = v;
            ++degree[u]; ++degree[v];
        }
        rows[u].resize(unique);
    }

    std::vector<int> head(n,-1), next(n);
    for (int u = n; u > 0;) {
        --u;
        next[u] = head[degree[u]];
        head[degree[u]] = u;
    }
    SplitGraphEditing result;
    std::vector<bool> in_clique(n);
    int k = 0;
    for (int d = n; d > 0;) {
        --d;
        for (int u = head[d]; u != -1; u = next[u]) {
            if (d >= k) {
                ++k;
                result.clique.push_back(u);
                in_clique[u] = true;
            } else {
                result.independent.push_back(u);
            }
        }
    }
    // By the degree-order splittance identity, this split minimizes the edits.
    result.add = 1LL*k*(k-1)/2;
    for (int u = 0; u < n; ++u) for (int v : rows[u]) {
        if (in_clique[u] && in_clique[v]) --result.add;
        if (!in_clique[u] && !in_clique[v]) ++result.remove;
    }
    return result;
}

} // namespace eez::daily

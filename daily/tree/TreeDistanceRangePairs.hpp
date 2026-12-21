#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeDistanceRangePairs.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeDistanceRangePairs.hpp.html
#include <algorithm>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Count unordered distinct vertex pairs at an unweighted distance in [lo, hi].
inline long long tree_distance_range_pairs(
    int n,std::span<const std::pair<int,int>> edges,int lo,int hi) {
    if (n < 0) throw std::invalid_argument("negative forest size");
    std::vector<std::vector<int>> graph(n);
    for (auto [u,v] : edges) {
        if (u < 0 || u >= n || v < 0 || v >= n)
            throw std::out_of_range("forest endpoint");
        graph[u].push_back(v); graph[v].push_back(u);
    }
    std::vector<int> parent(n,-2), order;
    order.reserve(n);
    for (int root = 0; root < n; ++root) if (parent[root] == -2) {
        std::size_t i = order.size();
        parent[root] = -1; order.push_back(root);
        while (i < order.size()) {
            const int u = order[i++];
            for (int v : graph[u]) if (v != parent[u]) {
                if (parent[v] != -2) throw std::invalid_argument("expected a forest");
                parent[v] = u; order.push_back(v);
            }
        }
    }
    lo = std::max(lo,1);
    hi = std::min(hi,n-1);
    if (lo > hi) return 0;
    // Reverse suffix sizes: back() is the entire subtree, and the first
    // entry counts vertices at maximum depth. Shift by appending a new total.
    std::vector<std::vector<int>> subtree(n);
    auto suffix = [](const std::vector<int>& a,int d) {
        if (d <= 0) return a.back();
        if (static_cast<std::size_t>(d) >= a.size()) return 0;
        return a[a.size()-1-d];
    };
    auto in_range = [&](const std::vector<int>& a,int d) {
        return suffix(a,lo-d)-suffix(a,hi-d+1);
    };
    long long result = 0;
    for (auto p = order.rbegin(); p != order.rend(); ++p) {
        const int u = *p;
        int heavy = -1;
        for (int v : graph[u]) if (parent[v] == u &&
                (heavy < 0 || subtree[v].size() > subtree[heavy].size())) heavy = v;
        auto& a = subtree[u];
        if (heavy < 0) { a.push_back(1); continue; }
        a = std::move(subtree[heavy]);
        a.push_back(a.back()+1);
        result += in_range(a,0); // u with its already merged heavy descendants.
        for (int v : graph[u]) if (parent[v] == u && v != heavy) {
            auto b = std::move(subtree[v]);
            for (std::size_t i = 0; i < b.size(); ++i) {
                const int d = static_cast<int>(b.size()-i); // depth from u
                const int exact = b[i]-(i ? b[i-1] : 0);
                result += 1LL*exact*in_range(a,d);
            }
            for (std::size_t i = 0; i < b.size(); ++i)
                a[a.size()-b.size()-1+i] += b[i];
            a.back() += b.back();
        }
        if (parent[u] == -1) std::vector<int>().swap(a);
    }
    return result;
}

} // namespace eez::daily

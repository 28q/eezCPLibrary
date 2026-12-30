#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/tree/LinearVertexDecomposition.hpp
// https://28q.github.io/eezCPLibrary/fast/tree/LinearVertexDecomposition.hpp.html
#include <algorithm>
#include <bit>
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

namespace vertex_decomposition_detail {
// A preorder with contiguous subtrees, shared with the constant-time LCA index.
struct Forest {
    std::vector<int> parent, order;
    Forest(int n, std::span<const std::pair<int,int>> edges) {
        if (n < 0 || edges.size() > std::size_t(n ? n-1 : 0))
            throw std::invalid_argument("expected a forest");
        std::vector<std::vector<int>> g(n);
        for (auto [u,v] : edges) {
            if (u < 0 || v < 0 || u >= n || v >= n)
                throw std::out_of_range("forest endpoint");
            g[u].push_back(v);
            g[v].push_back(u);
        }
        parent.assign(n,-2);
        order.reserve(n);
        std::vector<int> stack;
        for (int r=0; r<n; ++r) if (parent[r] == -2) {
            stack.push_back(r);
            parent[r] = -1;
            while (!stack.empty()) {
                int u = stack.back();
                stack.pop_back();
                order.push_back(u);
                for (int v : g[u]) if (v != parent[u]) {
                    if (parent[v] != -2) throw std::invalid_argument("cycle in forest");
                    parent[v] = u;
                    stack.push_back(v);
                }
            }
        }
    }
};

// https://www.luogu.com.cn/article/2mnmg3kj
struct Ranking {
    std::vector<int> up, key;

private:

    // Merge the two upward paths, leaving the untouched tail in place.
    void link(int x, int y) {
        int first;
        int* tail = &first;
        while (x != -1 && y != -1) {
            if (key[x] > key[y]) std::swap(x,y);
            *tail = x;
            tail = &up[x];
            x = *tail;
        }
        *tail = (x == -1 ? y : x);
    }

public:
    explicit Ranking(const Forest& f) : up(f.order.size(),-1), key(f.order.size()) {
        std::vector<int> size(f.order.size(),1);
        for (auto it=f.order.rbegin(); it!=f.order.rend(); ++it) {
            int u=*it, p=f.parent[u];
            key[u] ^= size[u];
            if (p != -1) {
                size[p] += size[u];
                key[p] ^= size[u];
            }
        }
        // Priorities are fixed before any edge is added.
        for (int v : f.order) if (f.parent[v] != -1) link(v,f.parent[v]);
    }
};
} // namespace vertex_decomposition_detail

// Vertex ranking by subtree-size carries. The separators need not be centroids.
class LinearVertexDecomposition {
    vertex_decomposition_detail::Ranking rank_;
    std::vector<int> roots_;
    std::vector<std::vector<int>> children_;

public:
    LinearVertexDecomposition(int n, std::span<const std::pair<int,int>> edges)
        : rank_(vertex_decomposition_detail::Forest(n,edges)), children_(n) {
        for (int v=0; v<n; ++v) {
            if (parent(v) == -1) roots_.push_back(v);
            else children_[parent(v)].push_back(v);
        }
    }

    int size() const { return int(rank_.up.size()); }
    int parent(int v) const { return rank_.up.at(v); }
    int priority(int v) const { return rank_.key.at(v); }
    int level(int v) const { return std::bit_width(unsigned(priority(v)))-1; }
    int get_root() const { return roots_.empty() ? -1 : roots_.front(); }
    const std::vector<int>& roots() const { return roots_; }
    const std::vector<std::vector<int>>& get() const { return children_; }
};

} // namespace eez::fast

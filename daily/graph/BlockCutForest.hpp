#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/BlockCutForest.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/BlockCutForest.hpp.html
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class BlockCutForest {
    std::vector<std::vector<int>> blocks_, cuts_;
    std::vector<std::size_t> edge_block_;
    std::vector<int> tin_, tout_, component_;
    int components_ = 0;

    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= tin_.size())
            throw std::out_of_range("block-cut forest vertex outside graph");
    }

    int part(int v, int x) const {
        const auto& children = cuts_[x];
        auto it = std::upper_bound(children.begin(), children.end(), tin_[v],
                                   [&](int time, int child) { return time < tin_[child]; });
        if (it != children.begin() && tin_[v] < tout_[*--it]) return *it;
        return -1;
    }

    int local_parts(int x) const {
        return static_cast<int>(cuts_[x].size()) + (component_[x] != x);
    }

public:
    BlockCutForest(int n, std::span<const std::pair<int, int>> edges) {
        if (n < 0) throw std::invalid_argument("negative block-cut forest size");
        if (edges.size() > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("too many block-cut forest edges");
        tin_.assign(n, -1);
        tout_.resize(n);
        component_.resize(n);
        cuts_.resize(n);
        edge_block_.resize(edges.size());

        std::vector<std::vector<int>> adjacency(n);
        for (int i = 0; i < static_cast<int>(edges.size()); ++i) {
            const auto [u, v] = edges[i];
            check(u); check(v);
            if (u == v) throw std::invalid_argument("block-cut forest does not accept self-loops");
            adjacency[u].push_back(i);
            adjacency[v].push_back(i);
        }
        // An edge stack stores exactly the discovered edges not yet assigned to a block.
        struct Frame { int v, parent_edge; std::size_t next = 0; };
        std::vector<Frame> dfs;
        std::vector<int> pending, low(n), stamp(n, -1);
        int timer = 0;
        for (int root = 0; root < n; ++root) {
            if (tin_[root] != -1) continue;
            ++components_;
            tin_[root] = low[root] = timer++;
            component_[root] = root;
            if (adjacency[root].empty()) {
                blocks_.push_back({root});
                tout_[root] = timer;
                continue;
            }
            dfs.push_back({root, -1});
            while (!dfs.empty()) {
                const int v = dfs.back().v, parent_edge = dfs.back().parent_edge;
                if (dfs.back().next < adjacency[v].size()) {
                    const int e = adjacency[v][dfs.back().next++];
                    if (e == parent_edge) continue;
                    const auto [a, b] = edges[e];
                    const int w = a == v ? b : a;
                    if (tin_[w] == -1) {
                        pending.push_back(e);
                        tin_[w] = low[w] = timer++;
                        component_[w] = root;
                        dfs.push_back({w, e});
                    } else if (tin_[w] < tin_[v]) {
                        pending.push_back(e);
                        low[v] = std::min(low[v], tin_[w]);
                    }
                    continue;
                }

                tout_[v] = timer;
                dfs.pop_back();
                if (parent_edge == -1) continue;
                const int parent = dfs.back().v;
                low[parent] = std::min(low[parent], low[v]);
                if (low[v] < tin_[parent]) continue;
                cuts_[parent].push_back(v);
                // Use the triggering edge ID as a unique stamp, even with singleton blocks.
                const auto id = blocks_.size();
                blocks_.emplace_back();
                auto& block = blocks_.back();
                for (int e = -1; e != parent_edge;) {
                    e = pending.back();
                    pending.pop_back();
                    edge_block_[e] = id;
                    const auto [a, b] = edges[e];
                    for (int x : {a, b})
                        if (stamp[x] != parent_edge) {
                            stamp[x] = parent_edge;
                            block.push_back(x);
                        }
                }
            }
        }
    }

    const std::vector<std::vector<int>>& blocks() const { return blocks_; }
    const std::vector<std::size_t>& edge_blocks() const { return edge_block_; }
    int components() const { return components_; }

    bool is_articulation(int v) const { check(v); return local_parts(v) > 1; }

    int components_without(int v) const { check(v); return components_ - 1 + local_parts(v); }

    bool connected_without(int u, int v, int removed) const {
        check(u); check(v); check(removed);
        if (u == removed || v == removed || component_[u] != component_[v]) return false;
        return component_[u] != component_[removed] || part(u, removed) == part(v, removed);
    }

    std::vector<std::pair<std::size_t, std::size_t>> incidence_edges() const {
        std::vector<std::pair<std::size_t, std::size_t>> out;
        for (std::size_t i = 0; i < blocks_.size(); ++i)
            for (int v : blocks_[i]) out.emplace_back(v, tin_.size() + i);
        return out;
    }
};

} // namespace eez::daily

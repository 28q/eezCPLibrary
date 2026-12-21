#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/CactusPathFold.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/CactusPathFold.hpp.html
// Sum of ordered path products in a static cactus multigraph.

#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>
#include "../tree/HeavyLightDecomposition.hpp"
#include "BlockCutForest.hpp"

namespace eez::daily {

template<class T, class Add, class Multiply>
class CactusPathFold {
public:
    struct Edge { int u, v; T uv, vu; };

    CactusPathFold(int n, std::span<const Edge> edges, T one, Add add, Multiply multiply)
        : one_(std::move(one)), add_(std::move(add)), mul_(std::move(multiply)) {
        if (n < 0 || n == std::numeric_limits<int>::max())
            throw std::invalid_argument("invalid cactus vertex count");
        if (edges.size() > std::size_t(std::numeric_limits<int>::max()))
            throw std::length_error("too many cactus edges");
        std::vector<std::pair<int, int>> ends;
        ends.reserve(edges.size());
        for (const auto& e : edges) ends.emplace_back(e.u, e.v);
        const BlockCutForest cut(n, ends);
        const auto& blocks = cut.blocks();
        const auto& ids = cut.edge_blocks();
        std::vector<std::vector<int>> block_edges(blocks.size());
        std::vector<std::vector<std::size_t>> incident(n);
        for (std::size_t i = 0; i < edges.size(); ++i) block_edges[ids[i]].push_back(int(i));
        for (std::size_t b = 0; b < blocks.size(); ++b)
            for (int v : blocks[b]) incident[v].push_back(b);
        cycle_bounds_.resize(blocks.size());
        component_.assign(n, -1);
        parent_block_.assign(n, blocks.size());
        cycle_position_.resize(n);
        std::vector<bool> done(blocks.size(), false);
        std::vector<std::pair<int, int>> tree;
        std::vector<Both> spoke(n + 1, identity()), cycle_weights;
        std::vector<std::pair<int, int>> local(n);
        std::vector<int> order, vertices;
        std::vector<Both> suffix;
        tree.reserve(n);
        order.reserve(n);

        for (int root = 0; root < n; ++root) {
            if (component_[root] != -1) continue;
            component_[root] = root;
            tree.emplace_back(n, root);
            std::size_t next = order.size();
            order.push_back(root);
            while (next < order.size()) {
                const int anchor = order[next++];
                const auto link = [&](int v, std::size_t id, Both weight) {
                    component_[v] = root;
                    parent_block_[v] = id;
                    order.push_back(v);
                    tree.emplace_back(anchor, v);
                    spoke[v] = std::move(weight);
                };
                for (const auto b : incident[anchor]) {
                    if (done[b]) continue;
                    done[b] = true;
                    const auto& es = block_edges[b];
                    if (es.empty()) continue; // Isolated singleton.
                    if (es.size() == 1) {
                        const auto& e = edges[es.front()];
                        const int v = e.u == anchor ? e.v : e.u;
                        link(v, b, oriented(e, anchor));
                        continue;
                    }
                    if (es.size() != blocks[b].size()) bad();
                    for (int v : blocks[b]) local[v] = {-1, -1};
                    const auto add_edge = [&](int v, int id) {
                        auto& [first, second] = local[v];
                        if (first == -1) first = id;
                        else if (second == -1) second = id;
                        else bad();
                    };
                    for (int id : es) {
                        add_edge(edges[id].u, id);
                        add_edge(edges[id].v, id);
                    }

                    const auto start = cycle_weights.size();
                    vertices.clear();
                    int v = anchor, prev = -1;
                    do {
                        if (vertices.size() == es.size() || local[v].second == -1) bad();
                        const auto [a, z] = local[v];
                        const int id = a != prev ? a : z;
                        vertices.push_back(v);
                        const auto& e = edges[id];
                        cycle_weights.push_back(oriented(e, v));
                        v = e.u == v ? e.v : e.u;
                        prev = id;
                    } while (v != anchor);
                    if (vertices.size() != es.size()) bad();

                    const auto end = cycle_weights.size();
                    cycle_bounds_[b] = {start, end};
                    const auto k = vertices.size();
                    suffix.assign(k + 1, identity());
                    for (auto i = k; i-- > 0;)
                        suffix[i] = join(cycle_weights[start + i], suffix[i + 1]);
                    Both prefix = identity();
                    for (std::size_t i = 1; i < k; ++i) {
                        prefix = join(prefix, cycle_weights[start + i - 1]);
                        const int u = vertices[i];
                        cycle_position_[u] = start + i;
                        link(u, b, Both{add_(prefix.f, suffix[i].r),
                                        add_(prefix.r, suffix[i].f)});
                    }
                }
            }
        }
        hld_.emplace(n + 1, tree, n);
        std::vector<Both> flat;
        flat.reserve(spoke.size());
        for (int i = 0; i <= n; ++i) flat.push_back(std::move(spoke[hld_->vertex_at(i)]));
        tree_fold_ = build(flat);
        cycle_fold_ = build(cycle_weights);
    }

    [[nodiscard]] std::optional<T> fold(int u, int v) const {
        check(u);
        check(v);
        if (component_[u] != component_[v]) return std::nullopt;
        const int w = hld_->lca(u, v);
        if (w != u && w != v) {
            const int a = hld_->ancestor(u, hld_->depth(u) - hld_->depth(w) - 1);
            const int b = hld_->ancestor(v, hld_->depth(v) - hld_->depth(w) - 1);
            if (parent_block_[a] == parent_block_[b]) {
                const T center = around(a, b);
                return mul_(mul_(tree_path(u, a), center), tree_path(b, v));
            }
        }
        return tree_path(u, v);
    }

private:
    struct Both { T f, r; };
    T one_;
    Add add_;
    Multiply mul_;
    std::optional<HeavyLightDecomposition> hld_;
    std::vector<int> component_;
    std::vector<std::size_t> parent_block_, cycle_position_;
    std::vector<std::pair<std::size_t, std::size_t>> cycle_bounds_;
    std::vector<Both> tree_fold_, cycle_fold_;

    [[noreturn]] static void bad() { throw std::invalid_argument("graph is not a cactus"); }

    void check(int v) const {
        if (v < 0 || std::size_t(v) >= component_.size())
            throw std::out_of_range("cactus vertex");
    }

    Both identity() const { return {one_, one_}; }
    static Both oriented(const Edge& e, int from) {
        return from == e.u ? Both{e.uv, e.vu} : Both{e.vu, e.uv};
    }
    Both join(const Both& a, const Both& b) const {
        return {mul_(a.f, b.f), mul_(b.r, a.r)};
    }

    std::vector<Both> build(const std::vector<Both>& values) const {
        std::size_t base = 1;
        const auto limit = std::vector<Both>().max_size() / 2;
        while (base < values.size() && base <= limit) base *= 2;
        if (base > limit) throw std::length_error("cactus fold table too large");
        std::vector<Both> t(base * 2, identity());
        for (std::size_t i = 0; i < values.size(); ++i) t[base + i] = values[i];
        for (auto i = base; --i != 0;) t[i] = join(t[i * 2], t[i * 2 + 1]);
        return t;
    }

    Both range(const std::vector<Both>& t, std::size_t l, std::size_t r) const {
        Both a = identity(), b = identity();
        for (l += t.size() / 2, r += t.size() / 2; l < r; l /= 2, r /= 2) {
            if (l % 2) a = join(a, t[l++]);
            if (r % 2) b = join(t[--r], b);
        }
        return join(a, b);
    }

    T tree_path(int u, int v) const {
        T answer = one_;
        hld_->for_each_path(u, v, [&](auto s) {
            const Both x = range(tree_fold_, s.l, s.r);
            answer = mul_(answer, s.reversed ? x.r : x.f);
        }, true);
        return answer;
    }

    T around(int a, int b) const {
        const auto [start, end] = cycle_bounds_[parent_block_[a]];
        const auto x = cycle_position_[a], y = cycle_position_[b];
        if (x < y) {
            const auto middle = range(cycle_fold_, x, y);
            const auto before = range(cycle_fold_, start, x);
            const auto after = range(cycle_fold_, y, end);
            return add_(middle.f, mul_(before.r, after.r));
        }
        const auto middle = range(cycle_fold_, y, x);
        const auto before = range(cycle_fold_, start, y);
        const auto after = range(cycle_fold_, x, end);
        return add_(middle.r, mul_(after.f, before.f));
    }
};

}  // namespace eez::daily

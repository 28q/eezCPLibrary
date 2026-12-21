#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/DynamicTreeTransport.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/DynamicTreeTransport.hpp.html
#include "HeavyLightDecomposition.hpp"
#include "TreeDiameter.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Positive balances are outbound supply. Each edge carries the unique net flow.
class DynamicTreeTransport {
    using I = long long;
    using U = unsigned long long;
    struct Block {
        I lazy = 0, value = 0;
        std::vector<I> sorted, mass, moment;
    };
    HeavyLightDecomposition tree;
    std::vector<I> balance, flow, length;
    std::vector<int> edge_position;
    std::vector<bool> edge_up;
    std::vector<Block> blocks;
    std::size_t stride;
    I score = 0;
    U bound = 0, used = 0;

    static U magnitude(I a) { return a >= 0 ? static_cast<U>(a) : U{0}-static_cast<U>(a); }
    static int checked_size(std::size_t n) {
        if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
            throw std::length_error("dynamic tree transport size");
        return static_cast<int>(n);
    }
    static std::vector<std::pair<int,int>> endpoints(std::span<const TreeLengthEdge> edges) {
        std::vector<std::pair<int,int>> ans;
        ans.reserve(edges.size());
        for (auto [u,v,w] : edges) ans.emplace_back(u,v);
        return ans;
    }
    I evaluate(const Block& b) const {
        const auto i = std::lower_bound(b.sorted.begin(),b.sorted.end(),-b.lazy)-b.sorted.begin();
        const I left = b.moment[i]+b.lazy*b.mass[i];
        const I all = b.moment.back()+b.lazy*b.mass.back();
        return all-2*left;
    }
    void rebuild(std::size_t id) {
        auto& b = blocks[id];
        const std::size_t l = id*stride,r = std::min(flow.size(),l+stride);
        std::vector<std::pair<I,I>> entries;
        entries.reserve(r-l);
        for (auto p = l; p < r; ++p) entries.emplace_back(flow[p],length[p]);
        std::sort(entries.begin(),entries.end());
        b.sorted.clear(); b.mass.assign(1,0); b.moment.assign(1,0);
        for (auto [x,w] : entries) {
            b.sorted.push_back(x);
            b.mass.push_back(b.mass.back()+w);
            b.moment.push_back(b.moment.back()+w*x);
        }
        b.value = evaluate(b);
    }
    void range_add(std::size_t l,std::size_t r,I x) {
        for (auto p = l; p < r;) {
            const auto id = p/stride, start = id*stride, end = std::min(flow.size(),start+stride);
            auto& b = blocks[id];
            score -= b.value;
            if (p == start && r >= end) {
                b.lazy += x;
                b.value = evaluate(b);
            } else {
                for (auto i = start; i < end; ++i) flow[i] += b.lazy;
                b.lazy = 0;
                for (auto i = p; i < std::min(r,end); ++i) flow[i] += x;
                rebuild(id);
            }
            score += b.value;
            p = end;
        }
    }

public:
    DynamicTreeTransport(std::span<const I> supply,std::span<const TreeLengthEdge> edges,
                         int root = 0,int block_size = 0)
        : tree(checked_size(supply.size()),endpoints(edges),root),balance(supply.begin(),supply.end()),
          flow(supply.size()),length(supply.size()),edge_position(edges.size()),
          edge_up(edges.size()),stride(1) {
        if (block_size < 0) throw std::invalid_argument("negative transport block size");
        if (block_size) stride = static_cast<std::size_t>(block_size);
        else while (stride*stride < flow.size()) ++stride;
        constexpr I limit = std::numeric_limits<I>::max()/8;
        I edge_length = 0;
        for (std::size_t i = 0; i < edges.size(); ++i) {
            auto [u,v,w] = edges[i];
            if (w < 0) throw std::invalid_argument("negative transport edge length");
            if (w > limit-edge_length) throw std::overflow_error("sum of transport edge lengths");
            edge_length += w;
            const bool up = tree.parent(u) == v;
            edge_up[i] = up;
            const int p = tree.position(up ? u : v);
            edge_position[i] = p; length[p] = w;
        }
        bound = static_cast<U>(limit/std::max<I>(1,edge_length));
        for (int v = 0; v < tree.size(); ++v) {
            if (magnitude(balance[v]) > bound-used) throw std::overflow_error("total absolute transport supply");
            used += magnitude(balance[v]);
            flow[tree.position(v)] = balance[v];
        }
        for (int p = tree.size(); p-- > 1;) {
            const int v = tree.vertex_at(p);
            flow[tree.position(tree.parent(v))] += flow[p];
        }
        if (!flow.empty() && flow[0] != 0) throw std::invalid_argument("unbalanced transport supply");
        blocks.resize(flow.size()/stride+(flow.size()%stride != 0));
        for (std::size_t b = 0; b < blocks.size(); ++b) {
            rebuild(b);
            score += blocks[b].value;
        }
    }

    U supply_budget() const { return bound; }
    I cost() const { return score; }
    I edge_flow(std::size_t id) const {
        const auto p = static_cast<std::size_t>(edge_position.at(id));
        const I x = flow[p]+blocks[p/stride].lazy;
        return edge_up[id] ? x : -x;
    }
    void transfer(int u,int v,I delta) {
        const int a = tree.lca(u,v);
        if (!delta || u == v) return;
        if (magnitude(delta) > 2*bound) throw std::overflow_error("transport transfer too large");
        const I nu = balance[u]+delta, nv = balance[v]-delta;
        const U rest = used-magnitude(balance[u])-magnitude(balance[v]);
        if (magnitude(nu) > bound-rest || magnitude(nv) > bound-rest-magnitude(nu))
            throw std::overflow_error("total absolute transport supply");
        used = rest+magnitude(nu)+magnitude(nv);
        balance[u] = nu; balance[v] = nv;
        tree.for_each_path(u,a,[&](auto s) { range_add(s.l,s.r,delta); },true);
        tree.for_each_path(v,a,[&](auto s) { range_add(s.l,s.r,-delta); },true);
    }
};

} // namespace eez::daily

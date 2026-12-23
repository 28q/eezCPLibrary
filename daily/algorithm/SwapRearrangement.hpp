#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/SwapRearrangement.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/SwapRearrangement.hpp.html
#include "../data-structure/UnionFind.hpp"
#include "../tree/OfflineLCA.hpp"
#include <algorithm>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <map>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct ArbitrarySwapPlan {
    std::vector<std::pair<int,int>> swaps;
    int lower_bound = 0;
    bool minimum() const { return swaps.size() == static_cast<std::size_t>(lower_bound); }
};

namespace swap_rearrangement_detail {
inline int size(std::size_t n) {
    if (n > static_cast<std::size_t>(std::numeric_limits<int>::max()))
        throw std::length_error("too many positions");
    return static_cast<int>(n);
}

// Vertices of the mismatch multigraph are (component,value). Its directed
// edges are positions, from the initial to the requested value.
template<class Seq, class Component>
std::optional<ArbitrarySwapPlan> plan(int n, const Seq& from, const Seq& to, Component component) {
    using Key = std::pair<int,typename Seq::value_type>;
    std::map<Key,int> ids;
    std::map<std::pair<int,int>,std::vector<int>> buckets;
    std::vector<int> incoming, outgoing, dest(n,-1);
    auto id = [&](Key x) {
        auto [it,fresh] = ids.try_emplace(std::move(x),0);
        if (fresh) {
            it->second = size(incoming.size());
            incoming.push_back(0); outgoing.push_back(0);
        }
        return it->second;
    };
    int wrong = 0;
    for (int i=0; i<n; ++i) if (from[i] != to[i]) {
        const int c = component(i);
        int x = id({c,from[i]}), y = id({c,to[i]});
        ++outgoing[x]; ++incoming[y]; ++wrong;
        dest[i] = y; buckets[{x,y}].push_back(i);
    }
    if (incoming != outgoing) return std::nullopt;
    ArbitrarySwapPlan ans;
    if (!wrong) return ans;
    const bool unique = *std::max_element(outgoing.begin(),outgoing.end()) == 1;
    for (auto& [xy, positions] : buckets) if (xy.first < xy.second) {
        auto it = buckets.find({xy.second,xy.first});
        if (it == buckets.end()) continue;
        auto& reverse = it->second;
        while (!positions.empty() && !reverse.empty()) {
            ans.swaps.emplace_back(positions.back(),reverse.back());
            positions.pop_back(); reverse.pop_back();
        }
    }
    // At most 'pairs' disjoint 2-cycles; all other cycles have length >= 3.
    const int pairs = static_cast<int>(ans.swaps.size());
    ans.lower_bound = wrong - pairs - (wrong - 2*pairs)/3;
    std::vector<std::vector<int>> adj(outgoing.size());
    for (auto& [xy, positions] : buckets) {
        auto& a = adj[xy.first];
        a.insert(a.end(),positions.begin(),positions.end());
    }
    // Split each closed walk into simple cycles as soon as a vertex repeats.
    std::vector<int> where(adj.size(),-1), stack, edge;
    for (std::size_t s=0; s<adj.size(); ++s) if (!adj[s].empty()) {
        stack = {static_cast<int>(s)}; where[s] = 0;
        while (!adj[stack.back()].empty()) {
            auto& a = adj[stack.back()];
            int e = a.back(); a.pop_back(); edge.push_back(e);
            const int y = dest[e], start = where[y];
            if (start < 0) {
                where[y] = static_cast<int>(stack.size()); stack.push_back(y);
            } else {
                for (std::size_t j = static_cast<std::size_t>(start)+1; j<edge.size(); ++j) {
                    ans.swaps.emplace_back(edge[j-1],edge[j]); where[stack[j]] = -1;
                }
                stack.resize(static_cast<std::size_t>(start)+1); edge.resize(start);
            }
        }
        where[s] = -1;
    }
    if (unique) ans.lower_bound = static_cast<int>(ans.swaps.size());
    return ans;
}
} // namespace swap_rearrangement_detail

// Arbitrary pairs of positions. A returned schedule is always executable;
// shortest if minimum() is true, including <= 3 distinct mismatching values.
template<class Seq>
std::optional<ArbitrarySwapPlan> arbitrary_swap_plan(const Seq& from, const Seq& to) {
    if (from.size() != to.size()) return std::nullopt;
    return swap_rearrangement_detail::plan(swap_rearrangement_detail::size(from.size()),
                                           from,to,[](int) { return 0; });
}

// Each operation swaps the endpoints of a supplied undirected edge.
// Keep only O(N) tree-path transpositions; expand them on demand.
class EdgeSwapPlan {
    struct Move { int u,v,ancestor; };
    std::vector<int> parent_;
    std::vector<Move> moves_;
    std::uint64_t count_ = 0, lower_ = 0;
    EdgeSwapPlan() = default;
public:
    std::uint64_t count() const { return count_; }
    std::uint64_t lower_bound() const { return lower_; }
    bool minimum() const { return count_ == lower_; }

    template<class Seq>
    static std::optional<EdgeSwapPlan> build(const Seq& from, const Seq& to,
                                              std::span<const std::pair<int,int>> edges) {
        if (from.size() != to.size()) return std::nullopt;
        const int n = swap_rearrangement_detail::size(from.size());
        UnionFind uf(static_cast<std::uint32_t>(n));
        std::vector<std::vector<int>> tree(n);
        for (auto [u,v] : edges) {
            if (u<0 || u>=n || v<0 || v>=n) throw std::out_of_range("edge swap vertex");
            if (uf.merge(u,v)) { tree[u].push_back(v); tree[v].push_back(u); }
        }
        auto a = swap_rearrangement_detail::plan(n,from,to,[&](int i){ return uf.leader(i); });
        if (!a) return std::nullopt;
        EdgeSwapPlan out;
        out.lower_ = static_cast<std::uint64_t>(a->lower_bound);
        if (a->swaps.empty()) return out;
        out.parent_.assign(n,-2);
        std::vector<int> depth(n), queue;
        for (int s=0; s<n; ++s) if (out.parent_[s] == -2) {
            queue = {s}; out.parent_[s] = -1;
            for (std::size_t i=0; i<queue.size(); ++i) {
                const int u = queue[i];
                for (int v : tree[u]) if (v != out.parent_[u]) {
                    out.parent_[v] = u; depth[v] = depth[u]+1; queue.push_back(v);
                }
            }
        }
        const auto lca = offline_lca(out.parent_,a->swaps);
        for (std::size_t i=0; i<a->swaps.size(); ++i) {
            auto [u,v] = a->swaps[i];
            const int w = lca[i];
            auto d = std::uint64_t(depth[u]-depth[w]) + std::uint64_t(depth[v]-depth[w]);
            out.count_ += 2*d-1;
            out.moves_.push_back({u,v,w});
        }
        return out;
    }

    template<class Emit>
    void for_each_swap(Emit emit) const {
        std::vector<int> path, tail;
        for (auto [u,v,w] : moves_) {
            path.clear(); tail.clear();
            for (; u != w; u = parent_[u]) path.push_back(u);
            path.push_back(w);
            for (; v != w; v = parent_[v]) tail.push_back(v);
            path.insert(path.end(),tail.rbegin(),tail.rend());
            for (std::size_t i=1; i<path.size(); ++i) emit(path[i-1],path[i]);
            for (std::size_t i=path.size()-2; i>0; --i) emit(path[i-1],path[i]);
        }
    }
};

} // namespace eez::daily

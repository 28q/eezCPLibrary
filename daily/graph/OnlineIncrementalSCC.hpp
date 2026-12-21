#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/OnlineIncrementalSCC.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/OnlineIncrementalSCC.hpp.html
#include "TopologicalSort.hpp"
#include <algorithm>
#include <cstddef>
#include <numeric>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Insertion-only SCC maintenance. An SCC's representative is an original
// vertex, and can change on a merge.
class OnlineIncrementalSCC {
    std::vector<int> rep,topo,rank;
    std::vector<std::vector<int>> members_,out,in;
    std::vector<std::pair<int,int>> arcs; // Current condensation arcs, with duplicates.
    std::vector<bool> seen_f,seen_b;
    std::vector<int> f,b,positions;
    int count;

    static std::size_t checked(int n) {
        if (n < 0) throw std::invalid_argument("negative incremental SCC size");
        return n;
    }
    void check(int v) const {
        if (v < 0 || static_cast<std::size_t>(v) >= rep.size())
            throw std::out_of_range("incremental SCC vertex");
    }
    void add(int u,int v) {
        out[u].push_back(v); in[v].push_back(u);
        arcs.emplace_back(u,v);
    }
    void rebuild() {
        out = std::vector<std::vector<int>>(rep.size());
        in = std::vector<std::vector<int>>(rep.size());
        std::vector<std::pair<int,int>> kept;
        for (auto [u,v] : arcs) {
            u = rep[u]; v = rep[v];
            if (u != v) {
                kept.emplace_back(u,v);
                out[u].push_back(v); in[v].push_back(u);
            }
        }
        arcs = std::move(kept);
        auto order = topological_sort(out);
        if (!order.acyclic()) throw std::logic_error("cyclic SCC condensation");
        topo = std::move(order.order);
        for (std::size_t i = 0; i < topo.size(); ++i) rank[topo[i]] = static_cast<int>(i);
    }

public:
    explicit OnlineIncrementalSCC(int n)
        : rep(checked(n)),topo(n),rank(n),members_(n),out(n),in(n),seen_f(n),seen_b(n),count(n) {
        std::iota(rep.begin(),rep.end(),0);
        std::iota(topo.begin(),topo.end(),0);
        std::iota(rank.begin(),rank.end(),0);
        for (int v = 0; v < n; ++v) members_[v].push_back(v);
    }
    int representative(int v) const { check(v); return rep[v]; }
    int component_count() const { return count; }
    int component_size(int v) const { return static_cast<int>(members_[representative(v)].size()); }
    bool same(int u,int v) const { return representative(u) == representative(v); }
    std::span<const int> members(int v) const { return members_[representative(v)]; }

    // Return the number of old components merged, or 0 if none.
    int insert(int u,int v) {
        u = representative(u); v = representative(v);
        if (u == v) return 0;
        const int lo = rank[v],hi = rank[u];
        if (hi < lo) { add(u,v); return 0; }

        f.assign(1,v); seen_f[v] = true;
        for (std::size_t i = 0; i < f.size(); ++i)
            for (int w : out[f[i]]) if (rank[w] <= hi && !seen_f[w]) {
                seen_f[w] = true; f.push_back(w);
            }
        b.assign(1,u); seen_b[u] = true;
        for (std::size_t i = 0; i < b.size(); ++i)
            for (int w : in[b[i]]) if (rank[w] >= lo && !seen_b[w]) {
                seen_b[w] = true; b.push_back(w);
            }

        if (seen_f[u]) {
            int start = u,merged = 0;
            for (int x : b) if (seen_f[x] && members_[x].size() > members_[start].size()) start = x;
            for (int x : b) if (seen_f[x]) {
                ++merged;
                if (x == start) continue;
                for (int w : members_[x]) { rep[w] = start; members_[start].push_back(w); }
                std::vector<int>().swap(members_[x]);
            }
            count -= merged-1;
            for (int x : f) seen_f[x] = false;
            for (int x : b) seen_b[x] = false;
            // The new edge connects two members of the merged SCC, so it
            // does not need to be stored in the new condensation.
            rebuild();
            return merged;
        }
        auto before = [&](int x,int y) { return rank[x] < rank[y]; };
        std::sort(b.begin(),b.end(),before);
        std::sort(f.begin(),f.end(),before);
        positions.clear();
        std::size_t i = 0,j = 0;
        while (i < b.size() || j < f.size()) {
            if (j == f.size() || (i < b.size() && before(b[i],f[j]))) positions.push_back(rank[b[i++]]);
            else positions.push_back(rank[f[j++]]);
        }
        i = 0;
        for (int x : b) { seen_b[x] = false; rank[x] = positions[i++]; topo[rank[x]] = x; }
        for (int x : f) { seen_f[x] = false; rank[x] = positions[i++]; topo[rank[x]] = x; }
        add(u,v);
        return 0;
    }

    std::vector<int> component_order() const {
        std::vector<int> answer;
        answer.reserve(count);
        for (int x : topo) if (rep[x] == x) answer.push_back(x);
        return answer;
    }
    std::vector<std::pair<int,int>> condensation_edges() const {
        std::vector<int> stamp(rep.size(),-1);
        std::vector<std::pair<int,int>> answer;
        for (int u : topo) for (int v : out[u]) if (stamp[v] != u) {
            stamp[v] = u; answer.emplace_back(u,v);
        }
        return answer;
    }
};

} // namespace eez::daily

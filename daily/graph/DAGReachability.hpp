#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/DAGReachability.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/DAGReachability.hpp.html
#include "TopologicalSort.hpp"
#include <algorithm>
#include <bit>
#include <cstddef>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

class DAGReachability {
    using Word=std::uint64_t;
    std::vector<std::vector<Word>> reach_;
    std::vector<std::pair<int,int>> reduction_;
    void check(int u) const {
        if (u<0 || std::size_t(u)>=reach_.size()) throw std::out_of_range("DAG reachability vertex");
    }
    bool test(int u,int v) const { return (reach_[u][v/64]>>(v%64)&Word(1))!=0; }

public:
    DAGReachability(int n,std::span<const std::pair<int,int>> edges) {
        if (n<0) throw std::invalid_argument("negative DAG size");
        const std::size_t blocks=(std::size_t(n)+63)/64;
        reach_.resize(n);
        std::vector<std::vector<int>> g(n);
        for (auto [u,v]:edges) { check(u); check(v); g[u].push_back(v); }
        auto t=topological_sort(g);
        if (!t.acyclic()) throw std::invalid_argument("reachability input is not a DAG");
        std::vector<int> rank(n);
        for (int i=0;i<n;++i) rank[t.order[i]]=i;
        for (auto i=t.order.rbegin();i!=t.order.rend();++i) {
            int u=*i;
            auto& row=reach_[u];
            row.assign(blocks,0);
            row[u/64] |= Word(1)<<(u%64);
            // Earlier outgoing neighbors are the only ones that can reach a
            // later neighbor. Skip an edge when an alternate path is known.
            std::sort(g[u].begin(),g[u].end(),[&](int a,int b) { return rank[a]<rank[b]; });
            for (int v:g[u]) if (!test(u,v)) {
                reduction_.emplace_back(u,v);
                for (std::size_t j=0;j<blocks;++j) row[j]|=reach_[v][j];
            }
        }
    }

    bool reachable(int u,int v) const { check(u); check(v); return test(u,v); }
    int reachable_count(int u) const {
        check(u);
        int count=0;
        for (Word w:reach_[u]) count+=std::popcount(w);
        return count;
    }
    const std::vector<std::pair<int,int>>& reduction_edges() const { return reduction_; }
};

} // namespace eez::daily

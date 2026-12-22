#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/fast/graph/PathCoverReachability.hpp
// https://28q.github.io/eezCPLibrary/fast/graph/PathCoverReachability.hpp.html
#include "../../daily/graph/TopologicalSort.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::fast {

// Reflexive reachability in a DAG partitioned into supplied directed paths.
// For each (source,path) store the first reachable position on that path.
class PathCoverReachability {
    int k_=0;
    std::vector<int> path_, pos_, start_, vertices_, first_, count_;
    std::vector<std::pair<int,int>> reduction_;
    static constexpr int none=std::numeric_limits<int>::max();
    void vertex(int u) const {
        if (u<0 || static_cast<std::size_t>(u)>=path_.size())
            throw std::out_of_range("path reachability vertex");
    }
    std::size_t row(int u) const { return static_cast<std::size_t>(u)*k_; }

public:
    PathCoverReachability(int n,std::span<const std::pair<int,int>> edges,
                          std::span<const std::vector<int>> paths,
                          std::size_t max_table_bytes=std::numeric_limits<std::size_t>::max()) {
        if (n<0 || paths.size()>static_cast<std::size_t>(n))
            throw std::invalid_argument("invalid DAG size or path count");
        k_=static_cast<int>(paths.size()); path_.assign(n,-1); pos_.resize(n);
        std::vector<int> successor(n,-1);
        start_.push_back(0);
        for (int c=0;c<k_;++c) {
            if (paths[c].empty()) throw std::invalid_argument("empty cover path");
            int previous=-1;
            for (int v:paths[c]) {
                vertex(v);
                if (path_[v]!=-1) throw std::invalid_argument("duplicate cover vertex");
                path_[v]=c; pos_[v]=static_cast<int>(vertices_.size())-start_.back();
                if (previous!=-1) successor[previous]=v;
                vertices_.push_back(v); previous=v;
            }
            start_.push_back(static_cast<int>(vertices_.size()));
        }
        if (vertices_.size()!=static_cast<std::size_t>(n))
            throw std::invalid_argument("incomplete path partition");

        std::vector<std::vector<int>> out(n);
        std::vector<int> backwards;
        {
            std::vector<std::vector<int>> incoming(n);
            for (auto [u,v]:edges) {
                vertex(u); vertex(v); incoming[v].push_back(u);
                if (successor[u]==v) successor[u]=-1;
            }
            if (std::any_of(successor.begin(),successor.end(),[](int x){return x!=-1;}))
                throw std::invalid_argument("missing cover path arc");
            auto topo=eez::daily::topological_sort(incoming);
            if (!topo.acyclic()) throw std::invalid_argument("cyclic path reachability input");
            backwards=std::move(topo.order);
            // Append destinations in topological order, deduplicating equal arcs.
            for (auto i=backwards.rbegin();i!=backwards.rend();++i) for(int u:incoming[*i])
                if (out[u].empty() || out[u].back()!=*i) out[u].push_back(*i);
        }
        const std::size_t limit=std::min(first_.max_size(),max_table_bytes/sizeof(int));
        if (k_ && static_cast<std::size_t>(n)>limit/static_cast<std::size_t>(k_))
            throw std::length_error("path reachability table exceeds budget");
        first_.assign(static_cast<std::size_t>(n)*k_,none);
        count_.resize(n);
        for (int u:backwards) {
            int* dest=first_.data()+row(u);
            for (int v:out[u]) {
                if (dest[path_[v]]<=pos_[v]) continue; // reached via earlier neighbor
                reduction_.emplace_back(u,v);
                const int* source=first_.data()+row(v);
                for(int c=0;c<k_;++c) dest[c]=std::min(dest[c],source[c]);
            }
            // Adding the self-position too early would skip an essential own-path arc.
            dest[path_[u]]=pos_[u];
            for (int c=0;c<k_;++c) if (dest[c]!=none)
                count_[u]+=start_[c+1]-start_[c]-dest[c];
        }
    }

    int path_count() const noexcept { return k_; }
    bool reachable(int u,int v) const {
        vertex(u); vertex(v);
        return first_[row(u)+path_[v]]<=pos_[v];
    }
    int reachable_count(int u) const { vertex(u); return count_[u]; }
    std::span<const int> reachable_suffix(int u,int c) const {
        vertex(u);
        if (c<0 || c>=k_) throw std::out_of_range("cover path");
        const int p=first_[row(u)+c];
        if (p==none) return {};
        return std::span<const int>(vertices_).subspan(
            static_cast<std::size_t>(start_[c]+p),static_cast<std::size_t>(start_[c+1]-start_[c]-p));
    }
    const std::vector<std::pair<int,int>>& reduction_edges() const noexcept { return reduction_; }
};

} // namespace eez::fast

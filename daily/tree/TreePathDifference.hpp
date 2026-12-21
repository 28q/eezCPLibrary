#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreePathDifference.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreePathDifference.hpp.html
#include "HeavyLightDecomposition.hpp"
#include <span>
#include <utility>
#include <vector>

namespace eez::daily {

// Offline additive updates on fixed tree paths; snapshots do not consume them.
template<class T>
class TreePathDifference {
    HeavyLightDecomposition hld_;
    std::vector<T> dv_,de_;
    std::vector<int> edge_child_;

    std::vector<T> collect(std::vector<T> d) const {
        for (int i=hld_.size();i-->0;) {
            int u=hld_.vertex_at(i), p=hld_.parent(u);
            if (p!=-1) d[p]+=d[u];
        }
        return d;
    }

public:
    TreePathDifference(int n,std::span<const std::pair<int,int>> edges,int root=0,T zero=T{})
      :hld_(n,edges,root),dv_(n,zero),de_(n,zero) {
        edge_child_.reserve(edges.size());
        for (auto [u,v]:edges) edge_child_.push_back(hld_.parent(u)==v ? u:v);
    }

    void add_vertices(int u,int v,const T& delta) {
        int a=hld_.lca(u,v),p=hld_.parent(a);
        if (u!=a) dv_[u]+=delta;
        if (v!=a) dv_[v]+=delta;
        if (u==v) dv_[a]+=delta;
        else if (u!=a && v!=a) dv_[a]-=delta;
        if (p!=-1) dv_[p]-=delta;
    }
    void add_edges(int u,int v,const T& delta) {
        int a=hld_.lca(u,v);
        if (u==v) return;
        if (u!=a) de_[u]+=delta;
        if (v!=a) de_[v]+=delta;
        de_[a]-=delta;
        if (u!=a && v!=a) de_[a]-=delta;
    }
    std::vector<T> vertex_values() const { return collect(dv_); }
    std::vector<T> edge_values() const {
        auto d=collect(de_);
        std::vector<T> answer;
        answer.reserve(edge_child_.size());
        for (int u:edge_child_) answer.push_back(std::move(d[u]));
        return answer;
    }
};

} // namespace eez::daily

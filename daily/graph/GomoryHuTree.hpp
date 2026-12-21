#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GomoryHuTree.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GomoryHuTree.hpp.html
#include "MaxFlow.hpp"
#include "../tree/TreePathLift.hpp"
#include <algorithm>
#include <cstddef>
#include <limits>
#include <optional>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {
struct UndirectedCutEdge { int u,v; long long capacity; };

class GomoryHuTree {
    using Label=std::pair<long long,int>;
    struct Min { Label operator()(Label a,Label b) const { return std::min(a,b); } };
    using Lift=TreePathLift<Label,Min>;
    static constexpr Label identity{std::numeric_limits<long long>::max(),std::numeric_limits<int>::max()};
    int n_;
    std::vector<UndirectedCutEdge> tree_;
    Lift index_;

    static std::vector<UndirectedCutEdge> build(int n,std::span<const UndirectedCutEdge> edges) {
        if (n<0) throw std::invalid_argument("negative cut tree size");
        long long total=0;
        for (auto [a,b,c]:edges) {
            if (a<0 || a>=n || b<0 || b>=n) throw std::out_of_range("cut tree edge");
            if (c<0) throw std::invalid_argument("negative cut capacity");
            if (a==b) continue;
            if (c>std::numeric_limits<long long>::max()-total) throw std::overflow_error("cut capacity sum");
            total+=c;
        }
        std::vector<int> parent(n,0);
        std::vector<long long> cut(n);
        for (int s=1;s<n;++s) {
            int t=parent[s];
            MaxFlow flow(n);
            for (auto [a,b,c]:edges) if (a!=b && c) { flow.add_edge(a,b,c); flow.add_edge(b,a,c); }
            const auto value=flow.flow(s,t);
            const auto side=flow.min_cut(s);
            for (int i=1;i<n;++i) if (i!=s && parent[i]==t && side[i]) parent[i]=s;
            if (t!=0 && side[parent[t]]) {
                parent[s]=parent[t]; parent[t]=s; cut[s]=cut[t]; cut[t]=value;
            } else cut[s]=value;
        }
        std::vector<UndirectedCutEdge> out;
        for (int v=1;v<n;++v) out.push_back({v,parent[v],cut[v]});
        return out;
    }
    static std::vector<Lift::Edge> labels(const std::vector<UndirectedCutEdge>& edges) {
        std::vector<Lift::Edge> v;
        for (int i=0;i<static_cast<int>(edges.size());++i) {
            const auto [a,b,w]=edges[i];
            const Label x{w,i};
            v.push_back({a,b,x,x});
        }
        return v;
    }
    std::optional<Label> witness(int a,int b) const {
        const auto x=index_.fold(a,b);
        if (a==b) return std::nullopt;
        return x;
    }

public:
    GomoryHuTree(int n,std::span<const UndirectedCutEdge> edges)
        :n_(n),tree_(build(n,edges)),index_(n,labels(tree_),identity,Min{}) {}
    const std::vector<UndirectedCutEdge>& tree_edges() const { return tree_; }
    std::optional<long long> cut_value(int a,int b) const {
        const auto w=witness(a,b);
        if (!w) return std::nullopt;
        return w->first;
    }
    std::optional<std::vector<bool>> source_side(int a,int b) const {
        const auto w=witness(a,b);
        if (!w) return std::nullopt;
        std::vector<std::vector<int>> g(n_);
        for (int i=0;i<static_cast<int>(tree_.size());++i) if (i!=w->second) {
            auto [u,v,c]=tree_[i]; (void)c;
            g[u].push_back(v); g[v].push_back(u);
        }
        std::vector<bool> side(n_);
        std::vector<int> todo{a}; side[a]=true;
        for (std::size_t i=0;i<todo.size();++i)
            for (int v:g[todo[i]]) if (!side[v]) { side[v]=true; todo.push_back(v); }
        return side;
    }
};
}  // namespace eez::daily

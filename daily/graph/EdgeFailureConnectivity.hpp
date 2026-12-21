#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/EdgeFailureConnectivity.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/EdgeFailureConnectivity.hpp.html
#include "Lowlink.hpp"
#include <cstddef>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Preprocess a static undirected multigraph for connectivity after one edge removal.
class EdgeFailureConnectivity {
    std::vector<int> block_, root_, in_, out_, child_;
    int components_=0;

    void check(int v) const {
        if (v<0 || static_cast<std::size_t>(v)>=block_.size())
            throw std::out_of_range("edge failure vertex");
    }
public:
    EdgeFailureConnectivity(int n,std::span<const std::pair<int,int>> edges) {
        auto cut=Lowlink(n,edges);
        block_=std::move(cut.component);
        const int k=static_cast<int>(cut.groups.size());
        root_.assign(k,-1); in_.resize(k); out_.resize(k); child_.assign(edges.size(),-1);
        std::vector<std::vector<std::pair<int,std::size_t>>> adj(k);
        for (auto [u,v,i]:cut.bridge_forest) { adj[u].emplace_back(v,i); adj[v].emplace_back(u,i); }
        int timer=0;
        std::vector<std::pair<int,std::size_t>> stack;
        for (int r=0;r<k;++r) if (root_[r]==-1) {
            ++components_;
            root_[r]=r; in_[r]=timer++; stack.emplace_back(r,0);
            while (!stack.empty()) {
                auto &[u,i]=stack.back();
                if (i==adj[u].size()) { out_[u]=timer; stack.pop_back(); continue; }
                const auto [v,e]=adj[u][i++];
                if (root_[v]!=-1) continue;
                root_[v]=r; in_[v]=timer++; child_[e]=v; stack.emplace_back(v,0);
            }
        }
    }
    int components() const { return components_; }
    bool is_bridge(std::size_t edge) const { return child_.at(edge)!=-1; }
    int components_without(std::size_t edge) const { return components_+int(is_bridge(edge)); }
    bool connected_without(int a,int b,std::size_t edge) const {
        check(a); check(b);
        const int c=child_.at(edge),u=block_[a],v=block_[b];
        if (root_[u]!=root_[v]) return false;
        if (c==-1) return true;
        const auto within=[&](int x) { return in_[c]<=in_[x] && in_[x]<out_[c]; };
        return within(u)==within(v);
    }
};
}  // namespace eez::daily

#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/NearestActiveTreeVertex.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/NearestActiveTreeVertex.hpp.html
#include "CentroidDecomposition.hpp"
#include <cstddef>
#include <cstdint>
#include <optional>
#include <set>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct NearestActiveTreeHit { int vertex; std::int64_t distance; };

class NearestActiveTreeVertex {
    CentroidDecomposition tree_;
    std::vector<std::set<std::pair<int,int>>> available_;
    std::vector<bool> active_;

    void check(int v) const {
        if (v<0 || static_cast<std::size_t>(v)>=active_.size()) throw std::out_of_range("active tree vertex");
    }

public:
    NearestActiveTreeVertex(int n,std::span<const std::pair<int,int>> edges)
        :tree_(n,edges,true),available_(n),active_(n) {}
    bool active(int v) const { check(v); return active_[v]; }
    bool set_active(int v,bool value=true) {
        check(v);
        if (active_[v]==value) return false;
        active_[v]=value;
        for (int c=v;c!=-1;c=tree_.parent[c]) {
            const std::pair key{tree_.dist[v][tree_.level[c]],v};
            if (value) available_[c].insert(key);
            else available_[c].erase(key);
        }
        return true;
    }
    std::optional<NearestActiveTreeHit> nearest(int v) const {
        check(v);
        std::optional<std::pair<std::int64_t,int>> best;
        for (int c=v;c!=-1;c=tree_.parent[c]) if (!available_[c].empty()) {
            const auto [d,w]=*available_[c].begin();
            const std::pair candidate{std::int64_t(d)+tree_.dist[v][tree_.level[c]],w};
            if (!best || candidate<*best) best=candidate;
        }
        if (!best) return std::nullopt;
        return NearestActiveTreeHit{best->second,best->first};
    }
};
}  // namespace eez::daily

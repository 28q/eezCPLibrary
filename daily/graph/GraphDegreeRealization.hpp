#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/graph/GraphDegreeRealization.hpp
// https://28q.github.io/eezCPLibrary/daily/graph/GraphDegreeRealization.hpp.html
#include <cstddef>
#include <limits>
#include <optional>
#include <queue>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

// Havel-Hakimi: construct a simple graph with the prescribed labelled degrees.
inline std::optional<std::vector<std::pair<int,int>>> realize_graph_degrees(std::span<const int> degrees) {
    if (degrees.size()>std::size_t(std::numeric_limits<int>::max()))
        throw std::length_error("too many vertices for degree realization");
    const int n=int(degrees.size());
    using Entry=std::pair<int,int>;
    std::priority_queue<Entry> todo;
    bool odd=false;
    for (int u=0;u<n;++u) {
        int d=degrees[u];
        if (d<0 || d>=n) return std::nullopt;
        if (d>0) todo.emplace(d,u);
        odd^=(d%2)!=0;
    }
    if (odd) return std::nullopt;
    std::vector<Entry> edges,changed;
    while (!todo.empty()) {
        auto [d,u]=todo.top(); todo.pop();
        if (std::size_t(d)>todo.size()) return std::nullopt;
        changed.clear();
        for (int i=0;i<d;++i) {
            auto [other,v]=todo.top(); todo.pop();
            edges.emplace_back(u,v);
            if (other>1) changed.emplace_back(other-1,v);
        }
        for (auto ent:changed) todo.push(ent);
    }
    return edges;
}

} // namespace eez::daily

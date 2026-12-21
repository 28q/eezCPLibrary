#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/tree/TreeRadiusCover.hpp
// https://28q.github.io/eezCPLibrary/daily/tree/TreeRadiusCover.hpp.html
#include "NearestActiveTreeVertex.hpp"
#include "TreePathLift.hpp"
#include <algorithm>
#include <cstdint>
#include <span>
#include <stdexcept>
#include <utility>
#include <vector>

namespace eez::daily {

struct TreeRadiusCoverResult { std::vector<int> centers,separated; };

inline TreeRadiusCoverResult cover_tree_terminals(
    int n,std::span<const std::pair<int,int>> edges,
    std::span<const int> terminals,std::int64_t radius) {
    if (radius<0) throw std::invalid_argument("negative tree cover radius");
    auto unit=[](char,char){return char(0);};
    using Lift=TreePathLift<char,decltype(unit)>;
    std::vector<Lift::Edge> lift_edges;
    for (auto [a,b]:edges) lift_edges.push_back({a,b,0,0});
    const Lift tree(n,lift_edges,0,unit);
    NearestActiveTreeVertex nearest(n,edges);
    std::vector<std::pair<int,int>> sorted;
    for (int v:terminals) sorted.emplace_back(-tree.depth(v),v);
    std::sort(sorted.begin(),sorted.end());
    TreeRadiusCoverResult out;
    for (auto [d,v]:sorted) {
        const auto c=nearest.nearest(v);
        if (c && c->distance<=radius) continue;
        const int a=tree.ancestor(v,static_cast<int>(std::min<std::int64_t>(-d,radius)));
        nearest.set_active(a);
        out.centers.push_back(a); out.separated.push_back(v);
    }
    return out;
}
}  // namespace eez::daily

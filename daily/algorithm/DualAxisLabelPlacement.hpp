// https://28q.github.io/eezCPLibrary/daily/algorithm/DualAxisLabelPlacement.hpp.html
// https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DualAxisLabelPlacement.hpp
#pragma once
#include "detail/grid_operation_base.inc"
#include "../graph/TopologicalSort.hpp"
namespace eez::daily::board {
inline std::optional<std::vector<Cell>> dual_axis_label_placement(int n,const std::vector<std::pair<int,int>>& above,const std::vector<std::pair<int,int>>& left){
    if(n<0)throw std::invalid_argument("negative size");
    auto axis=[&](const auto& edges){
        std::vector<std::vector<int>> adj(n);
        for(auto [u,v]:edges){if(u<0||v<0||u>=n||v>=n)throw std::invalid_argument("label");adj[u].push_back(v);}
        return eez::daily::topological_sort(adj);
    };
    auto r=axis(above),c=axis(left);
    if(!r.acyclic()||!c.acyclic())return std::nullopt;
    std::vector<Cell> out(n);for(int i=0;i<n;++i){out[r.order[i]].r=i;out[c.order[i]].c=i;}
    return out;
}
} // namespace eez::daily::board

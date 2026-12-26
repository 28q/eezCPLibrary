#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/DegreeCappedLongestRoadTree.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/DegreeCappedLongestRoadTree.hpp.html
#include "detail/TransportTree.hpp"
#include <optional>
#include <utility>

namespace eez::daily {
struct DegreeCappedRoadPlan{int diameter;std::vector<std::pair<int,int>>edges;};
inline std::optional<DegreeCappedRoadPlan> degree_capped_longest_road_tree(std::vector<int>cap){
    using namespace transport_detail;int n=size(cap.size());for(int x:cap)check(x>=0);DegreeCappedRoadPlan r{0,{}};if(n<2)return r;
    std::vector<int>core,leaf;for(int v=0;v<n;++v){if(!cap[v])return std::nullopt;(cap[v]>1?core:leaf).push_back(v);}
    if(core.empty()){if(n!=2)return std::nullopt;r.edges.emplace_back(0,1);r.diameter=1;return r;}
    auto link=[&](int a,int b){--cap[a];--cap[b];r.edges.emplace_back(a,b);};
    for(std::size_t i=1;i<core.size();++i)link(core[i-1],core[i]);
    r.diameter=size(core.size())-1;std::size_t idx=0;
    if(idx<leaf.size()){link(core.front(),leaf[idx++]);++r.diameter;}
    if(idx<leaf.size()){link(core.back(),leaf[idx++]);++r.diameter;}
    for(int v:core)while(cap[v]>0&&idx<leaf.size())link(v,leaf[idx++]);
    if(idx!=leaf.size())return std::nullopt;
    return r;
}
} // namespace eez::daily

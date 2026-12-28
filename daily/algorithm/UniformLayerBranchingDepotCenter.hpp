#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/UniformLayerBranchingDepotCenter.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/UniformLayerBranchingDepotCenter.hpp.html
#include "detail/TransportTreeHops.hpp"
#include <optional>

namespace eez::daily {
struct UniformLayerBranchingDepotCenter {
    static std::optional<int> find(const std::vector<int>& parent,int layers,int minimum_children=3) {
        using namespace transport_detail;Tree t(parent);check(layers>=1&&minimum_children>=2);
        auto far=[](const auto&d){return int(std::max_element(d.begin(),d.end())-d.begin());};int a=far(t.depth);auto x=tree_hops(t,parent,a).distance;
        int b=far(x);if(x[b]!=2LL*layers)return std::nullopt;auto y=tree_hops(t,parent,b).distance;int c=-1;
        for(int v=0;v<t.n;++v)if(x[v]==layers&&y[v]==layers){c=v;break;}
        auto z=tree_hops(t,parent,c).distance;for(int v=0;v<t.n;++v){int children=size(t.child[v].size())+(parent[v]>=0)-(c!=v);
            if(children?(z[v]>=layers||children<minimum_children):z[v]!=layers)return std::nullopt;}
        return c;
    }
};
} // namespace eez::daily

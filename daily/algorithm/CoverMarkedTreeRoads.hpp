#pragma once  // eez CP Library: https://github.com/28q/eezCPLibrary/blob/main/daily/algorithm/CoverMarkedTreeRoads.hpp
// https://28q.github.io/eezCPLibrary/daily/algorithm/CoverMarkedTreeRoads.hpp.html
#include "detail/TransportTree.hpp"

namespace eez::daily {
inline std::vector<int> cover_marked_tree_roads(const std::vector<int>&parent,const std::vector<int>&marked_parent_edge){
    using namespace transport_detail;check(parent.size()==marked_parent_edge.size());bits(marked_parent_edge);if(parent.empty())return {};Tree t(parent);check(!marked_parent_edge[t.root]);
    std::vector<bool>hit(t.n);std::vector<int>out;for(auto it=t.order.rbegin();it!=t.order.rend();++it){int v=*it;
        if(marked_parent_edge[v]&&!hit[v]){hit[v]=true;out.push_back(v);}if(parent[v]>=0&&hit[v])hit[parent[v]]=true;}
    return out;
}
} // namespace eez::daily
